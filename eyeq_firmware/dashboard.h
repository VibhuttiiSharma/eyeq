// AUTO-GENERATED from dashboard.html by build_dashboard_header.py — do not edit by hand.
#pragma once
#include <pgmspace.h>

const char DASHBOARD_HTML[] PROGMEM = R"EYEQHTML(
<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>EyeQ — Live Road Health</title>
<style>
  :root{
    --bg:#0b0f14; --panel:#121820; --panel2:#171f2a; --line:#243040;
    --ink:#e8eef6; --muted:#8fa1b8; --dim:#5f7085;
    --good:#2ec27e; --fair:#f0b429; --poor:#f2543d; --cand:#c98a2b;
    --accent:#4ea1ff; --unknown:#2b3440;
  }
  *{box-sizing:border-box}
  html,body{margin:0;height:100%}
  body{
    background:var(--bg); color:var(--ink);
    font:14px/1.45 ui-sans-serif,system-ui,-apple-system,"Segoe UI",Roboto,sans-serif;
    -webkit-font-smoothing:antialiased;
  }
  header{
    display:flex;align-items:center;gap:16px;flex-wrap:wrap;
    padding:12px 18px;border-bottom:1px solid var(--line);background:var(--panel);
  }
  .brand{display:flex;align-items:baseline;gap:10px}
  .brand b{font-size:19px;letter-spacing:.5px}
  .brand span{color:var(--muted);font-size:12px}
  .pill{
    display:inline-flex;align-items:center;gap:7px;padding:5px 11px;border-radius:999px;
    font-size:12px;font-weight:600;border:1px solid var(--line);background:var(--panel2);
  }
  .dot{width:8px;height:8px;border-radius:50%;background:var(--muted)}
  .pill.live{border-color:#1d6b4a;background:#0f2a1f;color:#8ff0bd}
  .pill.live .dot{background:var(--good);box-shadow:0 0 8px var(--good)}
  .pill.sim{border-color:#6b561d;background:#2a230f;color:#f5d89a}
  .pill.sim .dot{background:var(--fair)}
  .spacer{flex:1}
  header input[type=text]{
    background:var(--bg);border:1px solid var(--line);color:var(--ink);
    padding:6px 9px;border-radius:7px;width:130px;font:inherit;font-size:12px;
  }
  button{
    background:var(--panel2);color:var(--ink);border:1px solid var(--line);
    padding:6px 11px;border-radius:7px;font:inherit;font-size:12px;cursor:pointer;
  }
  button:hover{border-color:var(--accent);color:#fff}
  button.on{background:#123253;border-color:var(--accent);color:#cfe6ff}

  main{display:grid;grid-template-columns:1fr 320px;gap:0;height:calc(100% - 58px)}
  @media(max-width:980px){main{grid-template-columns:1fr;height:auto}}

  .mapwrap{position:relative;padding:16px;min-width:0}
  canvas#map{width:100%;display:block;border-radius:12px;background:#0d131b;border:1px solid var(--line)}
  .hud{
    position:absolute;left:28px;top:28px;display:flex;gap:8px;flex-wrap:wrap;
    pointer-events:none;
  }
  .chip{
    background:rgba(13,19,27,.88);border:1px solid var(--line);border-radius:8px;
    padding:6px 10px;font-size:11px;color:var(--muted);backdrop-filter:blur(4px);
  }
  .chip b{color:var(--ink);font-size:14px;display:block;font-variant-numeric:tabular-nums}
  .legend{
    position:absolute;right:28px;bottom:28px;background:rgba(13,19,27,.9);
    border:1px solid var(--line);border-radius:8px;padding:9px 11px;font-size:11px;
  }
  .legend div{display:flex;align-items:center;gap:7px;margin:3px 0;color:var(--muted)}
  .sw{width:16px;height:4px;border-radius:2px;display:inline-block}

  aside{
    border-left:1px solid var(--line);background:var(--panel);overflow-y:auto;
    padding:14px;display:flex;flex-direction:column;gap:14px;
  }
  @media(max-width:980px){aside{border-left:0;border-top:1px solid var(--line)}}
  .card{background:var(--panel2);border:1px solid var(--line);border-radius:10px;padding:11px}
  .card h3{
    margin:0 0 9px;font-size:11px;letter-spacing:.9px;text-transform:uppercase;color:var(--muted);
    font-weight:700;
  }
  .kv{display:flex;justify-content:space-between;font-size:12px;padding:3px 0;color:var(--muted)}
  .kv b{color:var(--ink);font-variant-numeric:tabular-nums}
  canvas#spark{width:100%;height:52px;display:block;border-radius:6px;background:#0d131b}
  .meter{height:6px;border-radius:3px;background:#0d131b;overflow:hidden;margin-top:7px}
  .meter i{display:block;height:100%;background:var(--accent);width:0%}
  table{width:100%;border-collapse:collapse;font-size:12px}
  th{
    text-align:left;color:var(--muted);font-weight:600;font-size:10px;
    letter-spacing:.6px;text-transform:uppercase;padding:0 0 5px;
  }
  td{padding:4px 0;border-top:1px solid #1d2734;font-variant-numeric:tabular-nums}
  .band{
    display:inline-block;padding:1px 6px;border-radius:4px;font-size:10px;font-weight:700;
  }
  .band.poor{background:#3a140f;color:#ff9b8a}
  .band.fair{background:#3a2c0b;color:#ffd479}
  .band.good{background:#0f2a1f;color:#8ff0bd}
  .empty{color:var(--muted);font-size:12px;font-style:italic}
  .row{display:flex;gap:7px;flex-wrap:wrap}
  .row button{flex:1;min-width:84px}
  input[type=range]{width:100%;accent-color:var(--accent)}
  .hint{font-size:11px;color:var(--muted);margin-top:6px}
  .hint code{background:#0d131b;padding:1px 4px;border-radius:3px;color:#cfe6ff}
</style>
</head>
<body>

<header>
  <div class="brand"><b>EyeQ</b><span>Crowdsourced Road Condition Intelligence</span></div>
  <div class="pill sim" id="statusPill"><span class="dot"></span><span id="statusText">SIMULATION</span></div>
  <div class="spacer"></div>
  <input type="text" id="host" placeholder="ESP32 IP" title="IP address shown on the ESP32 serial monitor">
  <button id="btnConnect">Connect rig</button>
  <button id="btnPause">Pause</button>
  <button id="btnReset">Reset map</button>
</header>

<main>
  <section class="mapwrap">
    <canvas id="map"></canvas>
    <div class="hud">
      <div class="chip">Pass<b id="hPass">0</b></div>
      <div class="chip">Coverage<b id="hCov">0%</b></div>
      <div class="chip">Confirmed defects<b id="hConf">0</b></div>
      <div class="chip">Awaiting repeat<b id="hCand">0</b></div>
      <div class="chip">Noise filtered<b id="hNoise">0</b></div>
    </div>
    <div class="legend">
      <div><span class="sw" style="background:var(--unknown)"></span>Not yet surveyed</div>
      <div><span class="sw" style="background:var(--good)"></span>Good — smooth</div>
      <div><span class="sw" style="background:var(--fair)"></span>Fair — monitor</div>
      <div><span class="sw" style="background:var(--poor)"></span>Poor — maintenance priority</div>
      <div><span class="sw" style="background:var(--cand);opacity:.6"></span>Unconfirmed jolt — clears on a clean pass</div>
    </div>
  </section>

  <aside>
    <div class="card">
      <h3>Sensor rig</h3>
      <div class="kv"><span>Link</span><b id="sLink">simulated</b></div>
      <div class="kv"><span>Sample rate</span><b id="sHz">—</b></div>
      <div class="kv"><span>Live |a| dynamic</span><b id="sMag">—</b></div>
      <div class="kv"><span>Jolt threshold</span><b id="sThr">1.80 g</b></div>
      <div class="kv"><span>GPS</span><b id="sGps">—</b></div>
      <canvas id="spark"></canvas>
      <div class="meter"><i id="meterFill"></i></div>
      <div style="margin-top:9px">
        <label style="font-size:11px;color:var(--muted)">Threshold <span id="thrVal">1.80</span> g</label>
        <input type="range" id="thr" min="0.4" max="4" step="0.05" value="1.8">
      </div>
      <div class="row" style="margin-top:9px">
        <button id="btnJolt">Inject jolt</button>
        <button id="btnTare">Tare</button>
      </div>
      <div class="hint">Shake the rig to fire a real jolt, or press <code>Space</code>.</div>
    </div>

    <div class="card">
      <h3>Virtual route</h3>
      <div class="kv"><span>Segments</span><b id="sSeg">—</b></div>
      <div class="kv"><span>Surveyed</span><b id="sSurv">0</b></div>
      <div class="kv"><span>Lap time</span><b id="sLap">—</b></div>
      <div style="margin-top:7px">
        <label style="font-size:11px;color:var(--muted)">Truck speed <span id="spdVal">1.0</span>×</label>
        <input type="range" id="spd" min="0.25" max="4" step="0.05" value="1">
      </div>
      <div class="row" style="margin-top:9px">
        <button id="btnPot" class="on">Simulate potholes</button>
      </div>
      <div class="hint">Fixed defects repeat every lap; stray jolts do not — that is what the filter proves.</div>
    </div>

    <div class="card">
      <h3>Maintenance priority</h3>
      <table>
        <thead><tr><th>Segment</th><th>Score</th><th>Passes</th><th>Band</th></tr></thead>
        <tbody id="rank"></tbody>
      </table>
      <div id="rankEmpty" class="empty">No confirmed defects yet — a jolt needs 3 independent passes.</div>
    </div>
  </aside>
</main>

<script>
"use strict";
/* ───────────────────────── road network geometry ───────────────────────── */
const W = 1000, H = 680;
const VERTS = [100, 260, 420, 580, 740, 900];
const HORZ  = [80, 184, 288, 392, 496, 600];
const ROUTE = [
  [100,80],[900,80],[900,184],[100,184],[100,288],[900,288],
  [900,392],[100,392],[100,496],[900,496],[900,600],[100,600],[100,80]
];

const cum = [0];
for (let i = 1; i < ROUTE.length; i++) {
  const dx = ROUTE[i][0]-ROUTE[i-1][0], dy = ROUTE[i][1]-ROUTE[i-1][1];
  cum.push(cum[i-1] + Math.hypot(dx,dy));
}
const TOTAL = cum[cum.length-1];
const NSEG = Math.round(TOTAL/120);
const SEGLEN = TOTAL/NSEG;

function pointAt(s){
  s = ((s % TOTAL) + TOTAL) % TOTAL;
  let i = 1;
  while (i < cum.length-1 && cum[i] < s) i++;
  const t = (s - cum[i-1]) / (cum[i] - cum[i-1]);
  const a = ROUTE[i-1], b = ROUTE[i];
  return {
    x: a[0] + (b[0]-a[0])*t,
    y: a[1] + (b[1]-a[1])*t,
    ang: Math.atan2(b[1]-a[1], b[0]-a[0])
  };
}
// polyline of route between two arc-lengths (no wrap)
function polyBetween(s0, s1){
  const pts = [pointAt(s0)];
  for (let i = 1; i < cum.length-1; i++){
    if (cum[i] > s0 && cum[i] < s1) pts.push({x:ROUTE[i][0], y:ROUTE[i][1]});
  }
  pts.push(pointAt(s1));
  return pts;
}
function segIndexAt(s){
  s = ((s % TOTAL) + TOTAL) % TOTAL;
  return Math.min(NSEG-1, Math.floor(s / SEGLEN));
}
const SEGGEOM = [];
for (let i = 0; i < NSEG; i++) SEGGEOM.push(polyBetween(i*SEGLEN, (i+1)*SEGLEN));

/* ───────────────────────── model state ───────────────────────── */
let segs, pass, truckS, running = true, lastFrame = 0;
let noiseFiltered = 0, totalJolts = 0;
const BASE_SPEED = 300;           // world units / second at 1×
let speedMul = 1;
let simPotholes = true;
let live = false;

const POTHOLES = [0.09, 0.27, 0.42, 0.63, 0.81].map(f => f*TOTAL);
const POTHOLE_SEV = [2.9, 1.9, 3.4, 2.2, 2.6];

function resetModel(){
  segs = [];
  for (let i = 0; i < NSEG; i++)
    segs.push({ surveyed:new Set(), joltPasses:new Set(), events:[] });
  pass = 0; truckS = 0; noiseFiltered = 0; totalJolts = 0;
  markSeen(0);
  render(); renderSide();
}

function markSeen(s){ segs[segIndexAt(s)].surveyed.add(pass); }

function addJolt(peak){
  const i = segIndexAt(truckS);
  segs[i].events.push({ pass, peak });
  segs[i].joltPasses.add(pass);
  totalJolts++;
  flashes.push({ x:pointAt(truckS).x, y:pointAt(truckS).y, t:performance.now(), peak });
  renderSide();
}

/* Most recent completed pass over a segment (the pass in progress doesn't count until a jolt lands). */
function lastPass(g, i){
  const inSeg = (i === segIndexAt(truckS));
  let m = -1;
  for (const l of g.surveyed) if (l > m && !(inSeg && l === pass && !g.joltPasses.has(pass))) m = l;
  return m;
}

/* IRI-inspired score: intensity of the jolt, damped by how well repeat passes agree. */
function scoreSeg(g, i){
  if (!g.events.length)
    return { score:0, state: g.surveyed.size ? 'good' : 'unknown', conf:0, band:'good' };
  const peaks = g.events.map(e => e.peak);
  const mean = peaks.reduce((a,b)=>a+b,0)/peaks.length;
  const max  = Math.max(...peaks);
  const intensity = Math.min(1, (0.6*mean + 0.4*max) / 3.0);   // 3 g ≈ saturated
  const conf = Math.min(1, g.joltPasses.size / 3);
  const score = Math.round(100 * intensity * (0.35 + 0.65*conf));
  const band = score >= 55 ? 'poor' : score >= 25 ? 'fair' : 'good';
  let state;
  if (g.joltPasses.size >= 3) state = 'confirmed';
  else {
    // amber while the latest completed pass had a jolt; a clean pass clears it back to green
    const lp = lastPass(g, i);
    state = (lp >= 0 && g.joltPasses.has(lp)) ? 'candidate' : 'filtered';
  }
  return { score, state, conf, band };
}

function stats(){
  let surveyed=0, confirmed=0, candidate=0, rejected=0;
  for (const g of segs){
    if (g.surveyed.size) surveyed++;
    const s = scoreSeg(g, segs.indexOf(g));
    if (s.state === 'confirmed') confirmed++;
    else if (s.state === 'filtered') rejected++;
    else if (s.state === 'candidate') candidate++;
  }
  return { surveyed, confirmed, candidate, rejected };
}

/* ───────────────────────── rendering ───────────────────────── */
const cv = document.getElementById('map'), ctx = cv.getContext('2d');
const sp = document.getElementById('spark'), sctx = sp.getContext('2d');
let scale = 1, flashes = [];

function fit(){
  const dpr = Math.min(2, window.devicePixelRatio || 1);
  const cw = cv.clientWidth || 900;
  const ch = cw * H / W;
  cv.style.height = ch + 'px';
  cv.width = cw*dpr; cv.height = ch*dpr;
  scale = cw / W;
  ctx.setTransform(dpr*scale, 0, 0, dpr*scale, 0, 0);

  const sw = sp.clientWidth || 280;
  sp.width = sw*dpr; sp.height = 52*dpr;
  sctx.setTransform(dpr,0,0,dpr,0,0);
  render();
}
window.addEventListener('resize', fit);

const COL = { good:'#2ec27e', fair:'#f0b429', poor:'#f2543d', cand:'#c98a2b', unknown:'#2b3440' };

function strokePoly(pts, w, col, dash){
  ctx.save();
  ctx.lineWidth = w; ctx.strokeStyle = col;
  ctx.lineCap = 'round'; ctx.lineJoin = 'round';
  ctx.setLineDash(dash || []);
  ctx.beginPath();
  ctx.moveTo(pts[0].x, pts[0].y);
  for (let i=1;i<pts.length;i++) ctx.lineTo(pts[i].x, pts[i].y);
  ctx.stroke();
  ctx.restore();
}

function render(){
  ctx.clearRect(0,0,W,H);

  // city blocks
  ctx.fillStyle = '#0f1620';
  for (let i=0;i<VERTS.length-1;i++)
    for (let j=0;j<HORZ.length-1;j++)
      ctx.fillRect(VERTS[i]+9, HORZ[j]+9, VERTS[i+1]-VERTS[i]-18, HORZ[j+1]-HORZ[j]-18);

  // background street grid
  ctx.strokeStyle = '#1b2430'; ctx.lineWidth = 7; ctx.lineCap = 'round';
  for (const x of VERTS){ ctx.beginPath(); ctx.moveTo(x,HORZ[0]); ctx.lineTo(x,HORZ[HORZ.length-1]); ctx.stroke(); }
  for (const y of HORZ){ ctx.beginPath(); ctx.moveTo(VERTS[0],y); ctx.lineTo(VERTS[VERTS.length-1],y); ctx.stroke(); }

  // route segments, coloured by health
  for (let i=0;i<NSEG;i++){
    const g = segs[i], s = scoreSeg(g, i), pts = SEGGEOM[i];
    if (s.state === 'unknown')        strokePoly(pts, 7, COL.unknown);
    else if (s.state === 'candidate') strokePoly(pts, 7, COL.cand, [9,7]);
    else if (s.state === 'confirmed') strokePoly(pts, 9, COL[s.band]);
    else                              strokePoly(pts, 7, COL.good);   // good or noise-filtered
  }

  // confirmed defect markers
  for (let i=0;i<NSEG;i++){
    const g = segs[i], s = scoreSeg(g, i);
    if (s.state !== 'confirmed' || s.band === 'good') continue;
    const p = pointAt((i+0.5)*SEGLEN);
    ctx.fillStyle = COL[s.band];
    ctx.beginPath(); ctx.arc(p.x, p.y, 6, 0, 7); ctx.fill();
    ctx.strokeStyle = 'rgba(255,255,255,.75)'; ctx.lineWidth = 1.5; ctx.stroke();
  }

  // jolt flashes
  const now = performance.now();
  flashes = flashes.filter(f => now - f.t < 1100);
  for (const f of flashes){
    const k = (now - f.t)/1100;
    ctx.strokeStyle = `rgba(255,213,120,${(1-k).toFixed(3)})`;
    ctx.lineWidth = 2.5;
    ctx.beginPath(); ctx.arc(f.x, f.y, 5 + k*26, 0, 7); ctx.stroke();
  }

  // truck
  const t = pointAt(truckS);
  ctx.save();
  ctx.translate(t.x, t.y); ctx.rotate(t.ang);
  ctx.fillStyle = '#4ea1ff';
  ctx.strokeStyle = '#0b0f14'; ctx.lineWidth = 2;
  ctx.beginPath(); ctx.roundRect(-13,-7,26,14,3); ctx.fill(); ctx.stroke();
  ctx.fillStyle = '#cfe6ff'; ctx.fillRect(4,-5,6,10);
  ctx.restore();
  ctx.strokeStyle = 'rgba(78,161,255,.35)'; ctx.lineWidth = 1.5;
  ctx.beginPath(); ctx.arc(t.x, t.y, 17 + 3*Math.sin(now/220), 0, 7); ctx.stroke();

  // labels
  ctx.fillStyle = '#4a5a6e'; ctx.font = '600 11px ui-sans-serif,system-ui';
  ctx.fillText('COLLECTION ROUTE — WARD 7', 100, 640);
}

let sparkBuf = new Array(180).fill(0);
function renderSpark(thr){
  const w = sp.clientWidth || 280, h = 52;
  sctx.clearRect(0,0,w,h);
  sctx.strokeStyle = '#2a3542'; sctx.lineWidth = 1;
  sctx.setLineDash([3,4]);
  const ty = h - Math.min(1, thr/4)*h;
  sctx.beginPath(); sctx.moveTo(0,ty); sctx.lineTo(w,ty); sctx.stroke();
  sctx.setLineDash([]);
  sctx.strokeStyle = '#4ea1ff'; sctx.lineWidth = 1.5;
  sctx.beginPath();
  for (let i=0;i<sparkBuf.length;i++){
    const x = i/(sparkBuf.length-1)*w;
    const y = h - Math.min(1, sparkBuf[i]/4)*h;
    i ? sctx.lineTo(x,y) : sctx.moveTo(x,y);
  }
  sctx.stroke();
}

const $ = id => document.getElementById(id);
function renderSide(){
  const st = stats();
  $('hPass').textContent = pass;
  $('hCov').textContent  = Math.round(st.surveyed/NSEG*100) + '%';
  $('hConf').textContent = st.confirmed;
  $('hCand').textContent = st.candidate;
  $('hNoise').textContent = st.rejected;
  $('sSeg').textContent  = NSEG;
  $('sSurv').textContent = st.surveyed + ' / ' + NSEG;
  $('sLap').textContent  = (TOTAL/(BASE_SPEED*speedMul)).toFixed(1) + ' s';

  const rows = [];
  for (let i=0;i<NSEG;i++){
    const s = scoreSeg(segs[i], i);
    if (s.state === 'confirmed') rows.push({ i, ...s, p: segs[i].joltPasses.size });
  }
  rows.sort((a,b)=>b.score-a.score);
  const tb = $('rank');
  tb.innerHTML = rows.slice(0,12).map(r =>
    `<tr><td>SEG-${String(r.i+1).padStart(2,'0')}</td><td>${r.score}</td>`
    + `<td>${r.p}</td><td><span class="band ${r.band}">${r.band.toUpperCase()}</span></td></tr>`
  ).join('');
  $('rankEmpty').style.display = rows.length ? 'none' : 'block';
}

/* ───────────────────────── animation loop ───────────────────────── */
let prevS = 0;
function frame(ts){
  const dt = lastFrame ? Math.min(0.05, (ts-lastFrame)/1000) : 0;
  lastFrame = ts;
  if (running){
    prevS = truckS;
    truckS += BASE_SPEED*speedMul*dt;
    if (truckS >= TOTAL){ truckS -= TOTAL; pass++; renderSide(); }
    markSeen(truckS);

    if (simPotholes && !live) simulateSensor(prevS, truckS, dt);
    if (!live) simulateTelemetry(dt);
  }
  render();
  requestAnimationFrame(frame);
}

/* ─────────────── simulation mode (no rig attached) ─────────────── */
let simNoise = 0.06;
function crossed(a, b, p){
  if (b >= a) return p > a && p <= b;
  return p > a || p <= b;              // lap wrap
}
function simulateSensor(a, b, dt){
  POTHOLES.forEach((p, k) => {
    if (crossed(a, b, p) && Math.random() < 0.88){
      const peak = POTHOLE_SEV[k] * (0.82 + Math.random()*0.36);
      if (peak > threshold) { addJolt(peak); spike = peak; }
    }
  });
  // stray one-off jolts: a loose stone, a sharp turn — never repeat, so they get filtered
  const ds = ((b - a) + TOTAL) % TOTAL;
  if (Math.random() < (ds/TOTAL)*2.2){
    const peak = threshold + Math.random()*1.1;
    addJolt(peak); spike = peak;
  }
}
let spike = 0;
function simulateTelemetry(dt){
  spike *= 0.72;
  const mag = Math.abs(simNoise*(Math.random()*2-1)*3) + spike;
  pushTele(mag, 198, 0, 0);
}

/* ─────────────── live rig link (Server-Sent Events) ─────────────── */
let es = null, threshold = 1.8, lastTele = 0;
function pushTele(mag, hz, fix, sats){
  sparkBuf.push(mag); sparkBuf.shift();
  $('sMag').textContent = mag.toFixed(2) + ' g';
  $('sHz').textContent = hz ? hz + ' Hz' : '—';
  $('sGps').textContent = fix ? (sats + ' sats, fix') : 'no fix (indoor)';
  $('meterFill').style.width = Math.min(100, mag/4*100) + '%';
  renderSpark(threshold);
}
function setLive(on, label){
  live = on;
  const pill = $('statusPill');
  pill.className = 'pill ' + (on ? 'live' : 'sim');
  $('statusText').textContent = on ? 'LIVE RIG' : 'SIMULATION';
  $('sLink').textContent = label;
  const bp = $('btnPot');                      // synthetic potholes only make sense offline
  bp.disabled = on;
  bp.classList.toggle('on', simPotholes && !on);
  bp.textContent = on ? 'Potholes from rig' : 'Simulate potholes';
}
function connect(host){
  if (es) { es.close(); es = null; }
  const base = host ? 'http://' + host : '';
  setLive(false, 'connecting…');
  try { es = new EventSource(base + '/events'); }
  catch(e){ setLive(false, 'simulated'); return; }

  es.addEventListener('open', () => setLive(true, host || 'same network'));
  es.addEventListener('hello', e => {
    const d = JSON.parse(e.data);
    threshold = d.thr; $('thr').value = d.thr;
    $('thrVal').textContent = d.thr.toFixed(2);
    $('sThr').textContent = d.thr.toFixed(2) + ' g';
    setLive(true, (host || 'same network') + ' · ' + d.fw);
  });
  es.addEventListener('tele', e => {
    const d = JSON.parse(e.data);
    lastTele = performance.now();
    pushTele(d.mag, d.hz, d.fix, d.sats);
  });
  es.addEventListener('jolt', e => {
    const d = JSON.parse(e.data);
    if (running) addJolt(d.peak);
  });
  es.addEventListener('error', () => { setLive(false, 'simulated (rig offline)'); });
}

/* ───────────────────────── controls ───────────────────────── */
$('btnConnect').onclick = () => connect($('host').value.trim());
$('btnPause').onclick = e => { running = !running; e.target.textContent = running ? 'Pause' : 'Resume'; };
$('btnReset').onclick = () => resetModel();
$('btnJolt').onclick = () => { const p = threshold + 0.9; addJolt(p); spike = p; };
$('btnTare').onclick = () => { if (live) fetch('/api/tare').catch(()=>{}); };
$('btnPot').onclick = e => { simPotholes = !simPotholes; e.target.classList.toggle('on', simPotholes); };
$('thr').oninput = e => {
  threshold = +e.target.value;
  $('thrVal').textContent = threshold.toFixed(2);
  $('sThr').textContent = threshold.toFixed(2) + ' g';
  if (live) fetch('/api/config?thresh=' + threshold).catch(()=>{});
  renderSpark(threshold);
};
$('spd').oninput = e => { speedMul = +e.target.value; $('spdVal').textContent = speedMul.toFixed(2); renderSide(); };
window.addEventListener('keydown', e => {
  if (e.code === 'Space'){ e.preventDefault(); $('btnJolt').click(); }
});

/* ───────────────────────── boot ───────────────────────── */
resetModel();
fit();
// same-origin link: works automatically when the ESP32 itself serves this page
if (location.protocol.startsWith('http')) connect('');
else setLive(false, 'simulated (opened as a local file)');
requestAnimationFrame(frame);
window.__eyeq = { addJolt, stats, scoreSeg, segs:()=>segs, pass:()=>pass, NSEG, setSpeed:v=>speedMul=v };
</script>
</body>
</html>
)EYEQHTML";
