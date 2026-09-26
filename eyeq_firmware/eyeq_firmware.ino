/* ============================================================================
   EyeQ — Road Condition Sensing Rig
   ESP32 DevKit V1  +  MPU6050 (I2C)  +  u-blox NEO-6M (UART)

   What this does
   --------------
   - Samples the MPU6050 accelerometer at 200 Hz
   - Removes the slow gravity baseline, so only dynamic motion remains
   - Detects "jolts" with a peak-hold detector + refractory period
   - Reads GPS (position is logged, but the demo map uses a virtual vehicle)
   - Serves the EyeQ dashboard over WiFi and streams events to it live
     via Server-Sent Events (no WebSocket library needed)

   Libraries required: NONE beyond the ESP32 Arduino core.
   Board: "ESP32 Dev Module"

   Open the Serial Monitor at 115200 baud after flashing — it prints the IP
   address to type into your browser.
   ============================================================================ */

#include <WiFi.h>
#include <ESPmDNS.h>
#include <Wire.h>
#include "dashboard.h"

/* ------------------------- USER CONFIG ------------------------------------ */
// The rig ALWAYS broadcasts its own "EyeQ-Rig" network (http://192.168.4.1).
// Fill these in and it will ALSO join your phone hotspot, so a laptop on the
// hotspot has internet for map tiles and can still reach the rig at
// http://eyeq.local  (or the IP shown on /api/state as "sta_ip").
const char* WIFI_SSID = "realmedivyansh";
const char* WIFI_PASS = "12345678";

const char* AP_SSID   = "EyeQ-Rig";    // always on — browse to http://192.168.4.1
const char* AP_PASS   = "eyeq1234";    // min 8 chars
const char* MDNS_NAME = "eyeq";        // -> http://eyeq.local on the hotspot

#define PIN_SDA   21                   // MPU6050 SDA
#define PIN_SCL   22                   // MPU6050 SCL
#define PIN_LED    2                   // onboard LED, blinks on each jolt

#define GPS_RX    16                   // ESP32 RX2  <-- GPS TX
#define GPS_TX    17                   // ESP32 TX2  --> GPS RX
#define GPS_BAUD  9600

/* ------------------------- TUNING ----------------------------------------- */
float    THRESH_G      = 1.80f;        // jolt threshold, in g of dynamic accel
const uint32_t SAMPLE_US     = 5000;   // 5000 us = 200 Hz
const uint32_t EVENT_WIN_MS  = 120;    // peak-hold window once a jolt starts
const uint32_t REFRACT_MS    = 220;    // ignore new jolts for this long after one
const float    BASE_ALPHA    = 0.002f; // gravity-baseline tracker (slow)

/* ------------------------- MPU6050 ---------------------------------------- */
#define MPU_ADDR      0x68
#define REG_PWR_MGMT1 0x6B
#define REG_CONFIG    0x1A
#define REG_GYRO_CFG  0x1B
#define REG_ACCEL_CFG 0x1C
#define REG_ACCEL_OUT 0x3B
#define REG_WHOAMI    0x75

const float ACC_LSB_PER_G = 8192.0f;   // +/- 4 g range

uint8_t mpuAddr   = 0x68;              // resolved at boot: 0x68 (AD0 low) or 0x69 (AD0 high)
uint8_t mpuWhoAmI = 0;                 // clones report 0x68, 0x70, 0x72, 0x73, 0x98...
bool  mpuOk = false;
float baseline = 1.0f;                 // tracks |a| at rest (gravity)
float dynMag   = 0.0f;                 // |a| - baseline, absolute value
float teleMax  = 0.0f;                 // peak of dynMag since the last telemetry frame
float rmsAccum = 0.0f; uint32_t rmsN = 0; float rmsVal = 0.0f;

bool     inEvent = false;
bool     armed   = true;               // must see a quiet spell before the next jolt
uint16_t quietN  = 0;                  // consecutive quiet samples seen while re-arming
const uint16_t REARM_SAMPLES = 30;     // 30 samples @200 Hz = 150 ms of quiet
float    evPeak  = 0.0f;
uint32_t evStart = 0, lastEvent = 0;
uint32_t joltCount = 0;

uint32_t lastSampleUs = 0;
uint32_t sampleCounter = 0, hzWindowMs = 0, sampleHz = 0;

/* ------------------------- GPS -------------------------------------------- */
HardwareSerial GPS(2);
char  nmea[120]; uint8_t nmeaLen = 0;
uint32_t gpsBytes = 0, gpsSentences = 0;   // proof-of-life counters
char  gpsLast[120] = "(none yet)";         // most recent complete NMEA sentence
bool  gpsFix = false; uint8_t gpsSats = 0;
double gpsLat = 0, gpsLon = 0; float gpsKph = 0;

/* ------------------------- In-memory jolt log ------------------------------ */
// Ring buffer of every jolt, so a drive can be done with no laptop attached and
// the data pulled afterwards from http://192.168.4.1/api/log
struct JoltRec { uint32_t t; float peak, rms, kph; double lat, lon; uint8_t fix; };
const uint16_t LOG_MAX = 600;
JoltRec  logBuf[LOG_MAX];
uint16_t logCount = 0, logHead = 0;

void logPush(float peak) {
  JoltRec &r = logBuf[logHead];
  r.t = millis(); r.peak = peak; r.rms = rmsVal; r.kph = gpsKph;
  r.lat = gpsLat; r.lon = gpsLon; r.fix = gpsFix ? 1 : 0;
  logHead = (logHead + 1) % LOG_MAX;
  if (logCount < LOG_MAX) logCount++;
}

/* ------------------------- HTTP / SSE ------------------------------------- */
WiFiServer server(80);
const uint8_t SSE_MAX = 4;             // several dashboards/phones can watch at once
WiFiClient sse[SSE_MAX];
uint32_t   lastTele = 0, lastPing = 0;

/* ==========================================================================
   MPU6050 helpers
   ========================================================================== */
void mpuWrite(uint8_t reg, uint8_t val) {
  Wire.beginTransmission(mpuAddr);
  Wire.write(reg); Wire.write(val);
  Wire.endTransmission();
}

uint8_t mpuRead8(uint8_t reg) {
  Wire.beginTransmission(mpuAddr);
  Wire.write(reg);
  Wire.endTransmission(false);
  Wire.requestFrom(mpuAddr, (uint8_t)1);
  return Wire.available() ? Wire.read() : 0xFF;
}

// Walks the whole bus and reports every device that answers.
String i2cScan() {
  String out = "";
  uint8_t found = 0;
  for (uint8_t a = 1; a < 127; a++) {
    Wire.beginTransmission(a);
    if (Wire.endTransmission() == 0) {
      out += "0x"; if (a < 16) out += "0";
      out += String(a, HEX); out += " ";
      found++;
    }
  }
  return found ? out : String("(nothing responded)");
}

// Candidate SDA/SCL pairs, tried in order. 21/22 is the standard pair; the rest
// are safe general-purpose pins, so a damaged GPIO no longer blocks the build.
const uint8_t PIN_PAIRS[][2] = {
  {21, 22}, {33, 32}, {19, 18}, {5, 4}, {26, 25}, {14, 27}, {13, 12}
};
const uint8_t N_PAIRS = sizeof(PIN_PAIRS) / 2;

uint8_t pinSda = 21, pinScl = 22;      // whichever pair actually worked

bool probeBus(uint8_t sda, uint8_t scl) {
  Wire.end();
  Wire.begin(sda, scl);
  Wire.setClock(100000);               // 100 kHz — tolerant of long/loose jumpers
  delay(20);
  for (uint8_t a = 0x68; a <= 0x69; a++) {
    Wire.beginTransmission(a);
    if (Wire.endTransmission() == 0) { mpuAddr = a; return true; }
  }
  return false;
}

bool mpuInit() {
  bool present = false;
  for (uint8_t i = 0; i < N_PAIRS && !present; i++) {
    if (probeBus(PIN_PAIRS[i][0], PIN_PAIRS[i][1])) {
      pinSda = PIN_PAIRS[i][0]; pinScl = PIN_PAIRS[i][1]; present = true;
    }
  }
  if (!present) { Wire.end(); Wire.begin(21, 22); Wire.setClock(100000); return false; }

  mpuWhoAmI = mpuRead8(REG_WHOAMI);   // logged, but not used to reject the part

  mpuWrite(REG_PWR_MGMT1, 0x80);      // device reset
  delay(100);
  mpuWrite(REG_PWR_MGMT1, 0x01);      // wake, clock = X gyro PLL
  delay(20);
  mpuWrite(REG_CONFIG,    0x03);      // DLPF 44 Hz — kills engine hash, keeps jolts
  mpuWrite(REG_GYRO_CFG,  0x08);      // +/- 500 dps
  mpuWrite(REG_ACCEL_CFG, 0x08);      // +/- 4 g
  delay(20);
  return true;
}

bool mpuReadAccel(float &ax, float &ay, float &az) {
  Wire.beginTransmission(mpuAddr);
  Wire.write(REG_ACCEL_OUT);
  if (Wire.endTransmission(false) != 0) return false;
  if (Wire.requestFrom(mpuAddr, (uint8_t)6) != 6) return false;

  int16_t rx = (Wire.read() << 8) | Wire.read();
  int16_t ry = (Wire.read() << 8) | Wire.read();
  int16_t rz = (Wire.read() << 8) | Wire.read();
  ax = rx / ACC_LSB_PER_G;
  ay = ry / ACC_LSB_PER_G;
  az = rz / ACC_LSB_PER_G;
  return true;
}

/* ==========================================================================
   SSE transport
   ========================================================================== */
void sseSendTo(WiFiClient &c, const char* event, const String &data) {
  c.print("event: "); c.print(event);
  c.print("\ndata: ");  c.print(data);
  c.print("\n\n");
}
void sseSend(const char* event, const String &data) {
  for (uint8_t i = 0; i < SSE_MAX; i++)
    if (sse[i] && sse[i].connected()) sseSendTo(sse[i], event, data);
}

void emitJolt(float peak) {
  joltCount++;
  logPush(peak);
  String j = "{\"peak\":" + String(peak, 2) +
             ",\"rms\":"  + String(rmsVal, 3) +
             ",\"n\":"    + String(joltCount) +
             ",\"fix\":"  + String(gpsFix ? 1 : 0) +
             ",\"lat\":"  + String(gpsLat, 6) +
             ",\"lon\":"  + String(gpsLon, 6) +
             ",\"t\":"    + String(millis()) + "}";
  sseSend("jolt", j);

  // CSV line for your write-up: timestamp, peak g, rms g, lat, lon, kph
  Serial.printf("JOLT,%lu,%.2f,%.3f,%.6f,%.6f,%.1f\n",
                (unsigned long)millis(), peak, rmsVal, gpsLat, gpsLon, gpsKph);

  digitalWrite(PIN_LED, HIGH);
}

/* ==========================================================================
   Sensing — called as often as possible from loop()
   ========================================================================== */
void sampleIMU() {
  uint32_t now = micros();
  if ((uint32_t)(now - lastSampleUs) < SAMPLE_US) return;
  lastSampleUs = now;
  if (!mpuOk) return;

  float ax, ay, az;
  if (!mpuReadAccel(ax, ay, az)) return;

  float mag = sqrtf(ax*ax + ay*ay + az*az);
  float dyn = fabsf(mag - baseline);
  if (dyn < 0.25f) baseline += BASE_ALPHA * (mag - baseline);   // track gravity only while still
  dynMag = dyn;
  if (dyn > teleMax) teleMax = dyn;

  rmsAccum += dyn * dyn; rmsN++;

  uint32_t ms = millis();
  sampleCounter++;
  if (ms - hzWindowMs >= 1000) {
    sampleHz = sampleCounter; sampleCounter = 0; hzWindowMs = ms;
  }
  if (rmsN >= 200) { rmsVal = sqrtf(rmsAccum / rmsN); rmsAccum = 0; rmsN = 0; }

  /* peak-hold jolt detector with re-arm: one impulse = one jolt, a shake = one jolt */
  if (!inEvent) {
    if (!armed) {
      if (dyn < THRESH_G * 0.5f) { if (++quietN >= REARM_SAMPLES) armed = true; }
      else quietN = 0;
    } else if (dyn > THRESH_G && (ms - lastEvent) > REFRACT_MS) {
      inEvent = true; evPeak = dyn; evStart = ms;
    }
  } else {
    if (dyn > evPeak) evPeak = dyn;
    if (ms - evStart >= EVENT_WIN_MS) {
      inEvent = false; lastEvent = ms; armed = false; quietN = 0;
      emitJolt(evPeak);
    }
  }
}

/* ==========================================================================
   Minimal NMEA parser (no TinyGPS dependency)
   ========================================================================== */
double nmeaToDeg(const char* v, char hemi) {
  if (!v || !*v) return 0;
  double raw = atof(v);
  int deg = (int)(raw / 100);
  double min = raw - deg * 100.0;
  double d = deg + min / 60.0;
  if (hemi == 'S' || hemi == 'W') d = -d;
  return d;
}

void parseNMEA(char* line) {
  char* f[20]; uint8_t n = 0;
  f[n++] = line;
  for (char* p = line; *p && n < 20; p++) {
    if (*p == ',') { *p = 0; f[n++] = p + 1; }
  }
  if (n < 7) return;

  if (strstr(f[0], "GGA")) {
    gpsFix  = (f[6][0] != 0 && f[6][0] != '0');
    gpsSats = (uint8_t)atoi(f[7]);
    if (gpsFix) { gpsLat = nmeaToDeg(f[2], f[3][0]); gpsLon = nmeaToDeg(f[4], f[5][0]); }
  } else if (strstr(f[0], "RMC")) {
    bool valid = (f[2][0] == 'A');
    gpsFix = valid;
    if (valid) {
      gpsLat = nmeaToDeg(f[3], f[4][0]);
      gpsLon = nmeaToDeg(f[5], f[6][0]);
      if (n > 7) gpsKph = atof(f[7]) * 1.852f;
    }
  }
}

void pumpGPS() {
  while (GPS.available()) {
    char c = GPS.read();
    gpsBytes++;
    if (c == '\n' || c == '\r') {
      if (nmeaLen > 6) {
        nmea[nmeaLen] = 0;
        strncpy(gpsLast, nmea, sizeof(gpsLast) - 1);
        gpsLast[sizeof(gpsLast) - 1] = 0;
        gpsSentences++;
        parseNMEA(nmea);
      }
      nmeaLen = 0;
    } else if (nmeaLen < sizeof(nmea) - 1) {
      nmea[nmeaLen++] = c;
    }
  }
}

/* ==========================================================================
   HTTP server
   ========================================================================== */
String paramValue(const String &path, const String &key) {
  int i = path.indexOf(key + "=");
  if (i < 0) return "";
  int s = i + key.length() + 1;
  int e = path.indexOf('&', s);
  return (e < 0) ? path.substring(s) : path.substring(s, e);
}

void sendJson(WiFiClient &c, const String &body) {
  c.print("HTTP/1.1 200 OK\r\nContent-Type: application/json\r\n"
          "Access-Control-Allow-Origin: *\r\nConnection: close\r\n\r\n");
  c.print(body);
  c.stop();
}

String stateJson() {
  String sta = (WiFi.status() == WL_CONNECTED) ? WiFi.localIP().toString() : "";
  float m = teleMax; teleMax = 0.0f;   // report the peak seen since last frame, not a random sample
  return "{\"fw\":\"eyeq-1.7\",\"sta_ip\":\"" + sta + "\"" +
         ",\"mag\":" + String(m, 3) +
         ",\"rms\":" + String(rmsVal, 3) +
         ",\"thr\":" + String(THRESH_G, 2) +
         ",\"hz\":"  + String(sampleHz) +
         ",\"n\":"   + String(joltCount) +
         ",\"fix\":" + String(gpsFix ? 1 : 0) +
         ",\"sats\":" + String(gpsSats) + "}";
}

void serveDashboard(WiFiClient &c) {
  c.print("HTTP/1.1 200 OK\r\nContent-Type: text/html; charset=utf-8\r\n"
          "Cache-Control: no-store\r\nConnection: close\r\n\r\n");
  size_t len = strlen_P(DASHBOARD_HTML), sent = 0;
  char buf[513];
  while (sent < len && c.connected()) {
    size_t n = (len - sent > 512) ? 512 : (len - sent);
    memcpy_P(buf, DASHBOARD_HTML + sent, n);
    c.write((const uint8_t*)buf, n);
    sent += n;
    sampleIMU();
  }
  c.stop();
}

void startSSE(WiFiClient &c) {
  c.print("HTTP/1.1 200 OK\r\nContent-Type: text/event-stream\r\n"
          "Cache-Control: no-cache\r\nAccess-Control-Allow-Origin: *\r\n"
          "Connection: keep-alive\r\n\r\n");
  int slot = -1;
  for (uint8_t i = 0; i < SSE_MAX; i++) if (!sse[i] || !sse[i].connected()) { slot = i; break; }
  if (slot < 0) { sse[0].stop(); slot = 0; }          // all busy: replace the oldest
  sse[slot] = c;
  sse[slot].print("retry: 1500\n\n");   // browser reconnect delay if the stream ever drops
  sseSendTo(sse[slot], "hello", "{\"fw\":\"eyeq-1.7\",\"thr\":" + String(THRESH_G, 2) + "}");
  Serial.printf("[sse] viewer connected (slot %d)\n", slot);
}

void handleHttp() {
  WiFiClient c = server.available();
  if (!c) return;

  uint32_t t0 = millis();
  while (!c.available() && millis() - t0 < 600) { sampleIMU(); pumpGPS(); }
  if (!c.available()) { c.stop(); return; }

  c.setTimeout(300);
  String reqLine = c.readStringUntil('\n');
  while (c.available()) {                       // drain headers
    String h = c.readStringUntil('\n');
    if (h.length() <= 1) break;
  }

  int a = reqLine.indexOf(' ');
  int b = reqLine.indexOf(' ', a + 1);
  if (a < 0 || b < 0) { c.stop(); return; }
  String path = reqLine.substring(a + 1, b);

  if (path == "/" || path.startsWith("/index")) {
    serveDashboard(c);
  } else if (path.startsWith("/events")) {
    startSSE(c);                                 // intentionally not closed
  } else if (path.startsWith("/api/scan")) {
    // Browser-visible I2C diagnostic — no serial monitor needed.
    String r = "EyeQ I2C bus scan — every candidate pin pair\n\n";
    for (uint8_t i = 0; i < N_PAIRS; i++) {
      uint8_t sda = PIN_PAIRS[i][0], scl = PIN_PAIRS[i][1];
      Wire.end(); Wire.begin(sda, scl); Wire.setClock(100000); delay(20);
      r += "SDA " + String(sda) + " / SCL " + String(scl) + "  ->  " + i2cScan() + "\n";
    }
    Wire.end(); Wire.begin(pinSda, pinScl); Wire.setClock(100000);
    r += "\nIMU status   : " + String(mpuOk ? "OK" : "NOT DETECTED") + "\n";
    r += "Active pins  : SDA " + String(pinSda) + " / SCL " + String(pinScl) + "\n";
    r += "IMU address  : 0x" + String(mpuAddr, HEX) + "\n";
    r += "WHO_AM_I     : 0x" + String(mpuWhoAmI, HEX) + "\n\n";
    r += "A device on ANY row = move your two data wires to that pair.\n";
    r += "Nothing on every row = no power to the module, or a dead module.\n";
    c.print("HTTP/1.1 200 OK\r\nContent-Type: text/plain\r\nConnection: close\r\n\r\n");
    c.print(r);
    c.stop();
  } else if (path.startsWith("/api/log")) {
    if (path.indexOf("clear") >= 0) { logCount = 0; logHead = 0; }
    bool view = path.indexOf("view") >= 0;
    c.print("HTTP/1.1 200 OK\r\nAccess-Control-Allow-Origin: *\r\nConnection: close\r\n");
    if (view) c.print("Content-Type: text/plain\r\n\r\n");
    else      c.print("Content-Type: text/csv\r\n"
                      "Content-Disposition: attachment; filename=\"eyeq_log.csv\"\r\n\r\n");
    c.print("millis,peak_g,rms_g,lat,lon,kph,fix\n");
    uint16_t start = (logCount < LOG_MAX) ? 0 : logHead;
    for (uint16_t i = 0; i < logCount; i++) {
      JoltRec &r = logBuf[(start + i) % LOG_MAX];
      c.printf("%lu,%.2f,%.3f,%.6f,%.6f,%.1f,%u\n",
               (unsigned long)r.t, r.peak, r.rms, r.lat, r.lon, r.kph, r.fix);
      if ((i & 15) == 0) sampleIMU();
    }
    c.stop();
  } else if (path.startsWith("/api/gps")) {
    String r = "EyeQ GPS check\n\n";
    r += "RX pin        : GPIO " + String(GPS_RX) + "  (connect to GPS TX)\n";
    r += "Baud          : " + String(GPS_BAUD) + "\n";
    r += "Bytes received: " + String(gpsBytes) + "\n";
    r += "NMEA sentences: " + String(gpsSentences) + "\n";
    r += "Last sentence : " + String(gpsLast) + "\n";
    r += "Fix           : " + String(gpsFix ? "YES" : "no") + "\n";
    r += "Satellites    : " + String(gpsSats) + "\n";
    r += "Latitude      : " + String(gpsLat, 6) + "\n";
    r += "Longitude     : " + String(gpsLon, 6) + "\n\n";
    r += "Bytes climbing = module alive and wired correctly.\n";
    r += "Bytes stuck at 0 = power, or GPS TX not on GPIO " + String(GPS_RX) + ".\n";
    r += "Sentences but no fix = normal indoors; needs sky view.\n";
    c.print("HTTP/1.1 200 OK\r\nContent-Type: text/plain\r\nConnection: close\r\n\r\n");
    c.print(r);
    c.stop();
  } else if (path.startsWith("/api/state")) {
    sendJson(c, stateJson());
  } else if (path.startsWith("/api/config")) {
    String v = paramValue(path, "thresh");
    if (v.length()) THRESH_G = constrain(v.toFloat(), 0.2f, 6.0f);
    Serial.printf("[cfg] threshold = %.2f g\n", THRESH_G);
    sendJson(c, stateJson());
  } else if (path.startsWith("/api/tare")) {
    float ax, ay, az;
    if (mpuReadAccel(ax, ay, az)) baseline = sqrtf(ax*ax + ay*ay + az*az);
    Serial.printf("[cfg] tared, baseline = %.3f g\n", baseline);
    sendJson(c, stateJson());
  } else if (path.startsWith("/api/jolt")) {     // manual test injection
    String v = paramValue(path, "peak");
    emitJolt(v.length() ? v.toFloat() : THRESH_G + 1.0f);
    sendJson(c, stateJson());
  } else {
    c.print("HTTP/1.1 404 Not Found\r\nConnection: close\r\n\r\n");
    c.stop();
  }
}

void pumpSSE() {
  bool any = false;
  for (uint8_t i = 0; i < SSE_MAX; i++) {
    if (!sse[i]) continue;
    if (!sse[i].connected()) { sse[i].stop(); continue; }
    any = true;
  }
  if (!any) return;
  uint32_t ms = millis();
  if (ms - lastTele >= 100) {
    lastTele = ms;
    sseSend("tele", stateJson());
  }
}

/* ==========================================================================
   setup / loop
   ========================================================================== */
void setup() {
  Serial.begin(115200);
  delay(300);
  pinMode(PIN_LED, OUTPUT);
  Serial.println("\n=== EyeQ sensing rig  fw eyeq-1.7 ===");

  mpuOk = mpuInit();
  if (mpuOk) Serial.printf("[imu] MPU6050 online at 0x%02X (WHO_AM_I 0x%02X)\n", mpuAddr, mpuWhoAmI);
  else       Serial.println("[imu] MPU6050 NOT FOUND — check SDA=21 SCL=22 and 3V3");
  Serial.print("[i2c] devices on bus: "); Serial.println(i2cScan());

  GPS.begin(GPS_BAUD, SERIAL_8N1, GPS_RX, GPS_TX);
  Serial.println("[gps] NEO-6M serial started on RX=16 TX=17 @9600");

  // Own access point is always up; hotspot join is additional.
  WiFi.mode(strlen(WIFI_SSID) ? WIFI_AP_STA : WIFI_AP);
  WiFi.softAP(AP_SSID, AP_PASS);
  Serial.printf("[wifi] AP \"%s\" (pass %s) -> http://", AP_SSID, AP_PASS);
  Serial.println(WiFi.softAPIP());

  WiFi.setSleep(false);                 // no modem power-save: steadier link, lower latency
  if (strlen(WIFI_SSID)) {
    WiFi.setAutoReconnect(true);
    WiFi.begin(WIFI_SSID, WIFI_PASS);
    Serial.print("[wifi] joining "); Serial.print(WIFI_SSID);
    for (int i = 0; i < 40 && WiFi.status() != WL_CONNECTED; i++) { delay(300); Serial.print("."); }
    Serial.println();
    if (WiFi.status() == WL_CONNECTED) {
      Serial.print("[wifi] hotspot IP -> http://"); Serial.println(WiFi.localIP());
      if (MDNS.begin(MDNS_NAME)) {
        MDNS.addService("http", "tcp", 80);
        Serial.printf("[wifi] also reachable at http://%s.local\n", MDNS_NAME);
      }
    } else {
      Serial.println("[wifi] hotspot not found — AP only");
    }
  }

  server.begin();
  Serial.println("[http] dashboard server started");
  Serial.println("CSV columns: JOLT,millis,peak_g,rms_g,lat,lon,kph");
}

uint32_t lastWifiCheck = 0, lastImuRetry = 0;
void loop() {
  sampleIMU();
  pumpGPS();
  handleHttp();
  pumpSSE();
  if (!mpuOk && millis() - lastImuRetry > 3000) {              // sensor watchdog: keep looking for the IMU
    lastImuRetry = millis();
    mpuOk = mpuInit();
    if (mpuOk) Serial.printf("[imu] MPU6050 found at 0x%02X (late)\n", mpuAddr);
  }
  if (strlen(WIFI_SSID) && millis() - lastWifiCheck > 5000) {   // hotspot watchdog
    lastWifiCheck = millis();
    if (WiFi.status() != WL_CONNECTED) WiFi.reconnect();
  }
  if (digitalRead(PIN_LED) && millis() - lastEvent > 80) digitalWrite(PIN_LED, LOW);
}
