# EyeQ — crowd-sensed road condition mapping

ESP32 + MPU6050 + NEO-6M rig that detects road jolts, confirms defects across repeat passes,
publishes a live condition map, and recommends routes that avoid bad roads.

**Stack:** Arduino (ESP32, no external libraries) · vanilla HTML/JS · Leaflet · OSRM · Esri tiles

A working build of the EyeQ pitch: an ESP32 rig detects real jolts from the MPU6050, and a
virtual garbage truck drives a virtual ward on screen. Every time you shake the rig, the jolt
is pinned to the road segment the truck is passing. Jolts that repeat across three independent
laps become **confirmed defects**; one-off jolts get filtered out. That is the
cross-vehicle repeat-pass confirmation from slide 5, demonstrated live on a desk.

```
eyeq/
├── eyeq_firmware/
│   ├── eyeq_firmware.ino     ← flash this (no libraries to install)
│   └── dashboard.h           ← the grid dashboard, embedded in flash (auto-generated)
├── live_map.html             ← the on-stage demo: virtual truck on real streets, rig connected live
├── dashboard.html            ← grid dashboard, openable in a browser for testing
├── road_map_viewer.html      ← plots a jolt CSV from a real outdoor drive on a street map
├── build_dashboard_header.py ← regenerates dashboard.h after you edit dashboard.html
├── data/                     ← exported loops (eyeq_loop_*.json) for the public map
├── docs/DEMO_DAY.md          ← checklist, 90-second script, fixes, delete list
└── README.md
```

Public map (anyone with the link): https://claude.ai/artifact/J51BaXBKfH9K9tMk4a27MS

---

## 1. Wiring

Everything runs off the ESP32's **3V3** rail. Do not feed the MPU6050 5 V.

| ESP32 DevKit | Module | Pin |
|---|---|---|
| 3V3 | MPU6050 | VCC |
| GND | MPU6050 | GND |
| GPIO 21 | MPU6050 | SDA |
| GPIO 22 | MPU6050 | SCL |
| — | MPU6050 | AD0 → GND (sets address 0x68) |
| 3V3 (or VIN/5V) | NEO-6M | VCC |
| GND | NEO-6M | GND |
| GPIO 16 (RX2) | NEO-6M | **TX** |
| GPIO 17 (TX2) | NEO-6M | **RX** |

GPS TX goes to ESP32 RX — crossed over. If you see no NMEA at all, that swap is the first
thing to check. Most NEO-6M breakouts have an onboard regulator and are happier on 5 V; check
your board's silkscreen.

For mounting during a real test drive, the IMU wants to be **rigidly bolted to the chassis or
an axle-side mount**, not resting on a seat. A loose sensor measures its own bouncing, not the
road's.

---

## 2. Flash it

1. Arduino IDE → Boards Manager → install **esp32 by Espressif Systems**
2. Tools → Board → **ESP32 Dev Module**
3. Open `eyeq_firmware/eyeq_firmware.ino` (keep `dashboard.h` in the same folder)
4. Optional: put your phone hotspot credentials at the top —
   ```cpp
   const char* WIFI_SSID = "MyHotspot";
   const char* WIFI_PASS = "password123";
   ```
   Leave them blank and the ESP32 creates its own network instead.
5. Upload, then open Serial Monitor at **115200 baud**.

**No libraries are required.** The IMU is driven over raw `Wire`, the GPS through a ~40-line
NMEA parser, and the dashboard link uses Server-Sent Events over a hand-rolled HTTP server —
so there is no library-version breakage the night before the demo.

The serial monitor prints where to browse:

```
[imu] MPU6050 online (+/-4 g, DLPF 44 Hz)
[gps] NEO-6M serial started on RX=16 TX=17 @9600
[wifi] AP mode. Join "EyeQ-Rig" (pass eyeq1234) then open  http://192.168.4.1
[http] dashboard server started
```

- **AP mode** — join the `EyeQ-Rig` WiFi from your laptop, open `http://192.168.4.1`.
  Nothing else needed, works with no internet at the venue. This is the safest demo path.
- **Station mode** — laptop and ESP32 on the same hotspot, open the printed IP.

The page connects to the rig automatically because the rig serves the page. The status pill
in the header turns green and reads **LIVE RIG**.

---

## 3. Demo without the hardware

Open `dashboard.html` directly in a browser. It runs in **SIMULATION** mode: five fixed
potholes on the route fire every lap, plus random one-off jolts that never repeat. Within
three laps the five real defects go red and the strays are counted under "Noise filtered".

This is your backup if the rig misbehaves in front of judges — same page, same logic, and it
also lets you rehearse the pitch on a plane.

You can also point the page at a rig on another machine: type the ESP32's IP into the header
box and hit **Connect rig**.

---

## 4. How the detection works

**Sampling.** 200 Hz, ±4 g range, on-chip low-pass at 44 Hz. That cutoff is deliberate — it
removes engine and drivetrain hash while keeping suspension events, which live around 5–30 Hz.

**Gravity removal.** A very slow exponential average tracks the magnitude of acceleration at
rest, so the detector works no matter which way the board is mounted and drifts with it if the
mount shifts. What is left, `|a| − baseline`, is dynamic motion only.

**Peak hold.** When dynamic acceleration crosses the threshold, the firmware holds the window
open for 120 ms and reports the *maximum* in that window, then ignores new events for 220 ms.
Without this, one pothole would register as five or six events as the suspension rings.

**Threshold.** Default 1.80 g, adjustable live from the slider (the page pushes it to the rig
over `/api/config`). On a real truck you would set this from a calibration drive; on a desk,
tune it so a firm tap registers and a table bump does not. **Tare** re-zeros the baseline
instantly if you remount the sensor.

**RMS.** A rolling 1-second RMS of dynamic acceleration streams alongside. This is the
continuous roughness proxy that a real IRI-style score would integrate, as distinct from
discrete pothole events — worth mentioning if a judge asks how you would score a road that is
uniformly bad rather than spot-damaged.

---

## 5. How scoring works

Each of the 49 route segments (~120 m equivalent each) accumulates jolt events tagged with the
lap number they happened on.

```
intensity = (0.6 × mean_peak + 0.4 × max_peak) / 3 g        clipped to 1
confidence = distinct_laps_with_a_jolt / 3                  clipped to 1
score = 100 × intensity × (0.35 + 0.65 × confidence)
```

| Segment state | Meaning | On the map |
|---|---|---|
| Not surveyed | truck has not passed yet | grey |
| Good | surveyed, no jolts | green |
| Unconfirmed | jolt seen on 1–2 laps | dashed amber |
| **Confirmed** | jolt on **3+ separate laps** | solid, banded green/amber/red |
| Filtered | seen 3+ times, jolt never repeated | back to green, counted as noise |

Bands: score ≥ 55 **Poor**, ≥ 25 **Fair**, otherwise **Good** — matching the deck's
green/amber/red triage. Confirmed segments are ranked by score in the sidebar, which is the
"where do crews go first" output.

The important property: confidence *scales* the score rather than gating it, so a segment does
not jump from invisible to red. It climbs as evidence accumulates, which is honest about what
the system actually knows after one pass.

---

## 6. Suggested 90-second demo

1. Open the dashboard. Truck starts its round; segments turn green behind it. **"One lap, and
   the whole ward is surveyed — no crew, no survey van."**
2. Shake the rig hard as the truck reaches a particular street. An amber dashed segment
   appears. **"One jolt. Could be a pothole, could be a stray brick. We don't trust it yet."**
3. Let the truck lap. Shake at roughly the same spot again — still amber.
4. Third lap, shake again — segment snaps to red and jumps to the top of the priority table.
   **"Three independent passes. Now it's a defect, and no one had to go look."**
5. Point at the "Noise filtered" counter. **"Everything we shook off-pattern got discarded
   automatically."**

Practising step 2–4 matters: hit the shake within about a second of the truck reaching the
target segment. Drop the truck speed slider to 0.5× if you want more room, or pause the truck
between shakes.

---

## 7. Serial CSV log

Every jolt also prints a CSV line, so you have real collected data for the write-up:

```
JOLT,millis,peak_g,rms_g,lat,lon,kph
JOLT,48213,2.41,0.183,12.971599,77.594566,0.0
```

Copy it out of the Serial Monitor, or capture it with any serial terminal, and you have a
dataset from an actual test drive rather than a mock-up.

---

## 8. Honest gaps to name before a judge does

Saying these yourself is stronger than being asked.

- **GPS will not fix indoors.** The map uses a virtual vehicle on purpose; the GPS reading is
  live in the sidebar and goes to the CSV, but the demo does not depend on a fix. On a real
  drive the segment would come from map-matching the GPS trace to a road network (OSM), which
  is the piece this build stands in for.
- **One rig, not a fleet.** "Cross-vehicle" confirmation is demonstrated here as repeat passes
  by one vehicle. The logic is identical — distinct passes are distinct passes — but a real
  deployment would key on `(vehicle_id, pass_time)` and aggregate server-side.
- **Speed bumps look like potholes.** Both repeat every pass, so repetition alone will not
  separate them. The real discriminator is signature shape (a bump is a symmetric rise-fall,
  a pothole is a sharp drop-then-recover) plus the fact that speed bumps are municipally known
  and can be masked from a registry. Worth having an answer ready.
- **Segments are fixed length here.** A production version would snap to actual road-network
  segments so the score maps onto something a maintenance crew can be dispatched to.
- **Threshold is speed-dependent.** The same pothole at 40 km/h reads much harder than at
  10 km/h, so a real scorer normalises the peak by vehicle speed from GPS. The firmware
  already logs speed for exactly this reason.

---

## 9. Editing the dashboard

`dashboard.html` is the source of truth. Edit it, test it in a browser, then:

```bash
python3 build_dashboard_header.py
```

That regenerates `eyeq_firmware/dashboard.h`. Re-flash and the rig serves the new page.

### Rig HTTP endpoints

| Endpoint | Purpose |
|---|---|
| `GET /` | the dashboard |
| `GET /events` | SSE stream — `hello`, `tele` (10 Hz), `jolt` |
| `GET /api/state` | JSON snapshot of the sensor |
| `GET /api/config?thresh=2.0` | set jolt threshold |
| `GET /api/tare` | re-zero the gravity baseline |
| `GET /api/jolt?peak=2.5` | inject a test jolt (useful for checking the link) |

---

## 10. Troubleshooting

| Symptom | Cause |
|---|---|
| `MPU6050 NOT FOUND` | SDA/SCL swapped, AD0 floating, or module on 5 V |
| Page loads, pill stays amber | the page was opened from a file instead of from the rig — type the IP in the header box and Connect |
| Jolts fire constantly | threshold too low, or the sensor is loose — tighten the mount and press Tare |
| No jolts at all | threshold too high, or the sensor is resting on foam that absorbs the tap |
| No GPS data | TX/RX not crossed, or wrong baud (some modules ship at 38400) |
| Page loads very slowly in AP mode | normal — 22 KB over a bare ESP32 HTTP server, one or two seconds |


---

## 11. Round 2 additions

**Live map (`live_map.html`).** Draw a loop or an A → B route on real streets (routing by OSRM);
a virtual truck drives it and the rig's jolts land at real coordinates with speed. Same
confirmation rules as the grid. Needs the laptop on the phone hotspot and the rig joined to it
(hotspot name/password are set in the firmware; the rig answers at `http://eyeq.local`).

- **Export for public map** — saves the loop's scored segments plus a snapshot of the street map.
- **Route planner** — asks OSRM for alternative routes A → B and re-ranks them by mapped condition.
  Time and turn penalties come from OSRM; live traffic is Google's data and is not available.

**Public map.** A page anyone with the link can open. Shows every exported loop on a street map,
tap-for-details, and **Plan a route** across the mapped network (fastest vs recommended).
Updated by importing an export through the Operator panel at the bottom of the page (owner only).

**Firmware eyeq-1.7.** Joins the hotspot while keeping its own AP; `/api/scan` (I2C bus check),
`/api/gps` (GPS liveness), `/api/log` (jolt log as CSV); re-arm rule so one shake is one jolt;
telemetry reports the peak per frame; multi-client SSE, WiFi power-save off with a reconnect
watchdog, and an IMU retry watchdog.
"# eyeq" 
