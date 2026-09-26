# EyeQ — demo day checklist

## Folder map

```
Hackathon/
  eyeq/
    eyeq_firmware/
      eyeq_firmware.ino     ← flash this (fw eyeq-1.7). Hotspot name/password are inside.
      dashboard.h           ← the grid dashboard, embedded in the firmware (auto-generated)
    live_map.html           ← the on-stage demo: virtual truck on real streets, rig connected
    dashboard.html          ← grid version (same as what the rig serves at 192.168.4.1)
    road_map_viewer.html    ← plots a jolt CSV from a real outdoor drive
    build_dashboard_header.py
    data/                   ← exported loops (eyeq_loop_*.json)
    docs/                   ← this file
    README.md
  drivers/                  ← CP210x USB driver (already installed; keep for a new laptop)
```

Public map (anyone with the link): https://claude.ai/artifact/J51BaXBKfH9K9tMk4a27MS

## Before the pitch (20 min)

- [ ] Hotspot `realmedivyansh` ON, 2.4 GHz. Phone screen awake.
- [ ] Rig on a power bank, taped down. Boot it AFTER the hotspot is on.
- [ ] Phone hotspot screen shows 1 device connected.
- [ ] Laptop on the hotspot. Open `Desktop\Hackathon\eyeq\live_map.html` (NOT the copy in Downloads).
- [ ] Connect rig → pill green, "LIVE RIG · eyeq-1.7". Sample rate ~200 Hz.
- [ ] Tare, tap once, set threshold to ~2/3 of the tap peak. Tap 3× → 3 jolts.
- [ ] Public map: Share → link on. Open the link in an incognito window to confirm it loads.
- [ ] QR of the public link on the last slide / printed on the table.
- [ ] Backup tabs open: `dashboard.html` (simulation mode), phone video of a working run.

## The 90 seconds

1. Truck laps the loop → streets turn green. "One lap, the whole ward is surveyed."
2. Tap the rig as it passes a street → amber. "One jolt. We don't trust it yet."
3. Let it lap clean → green. "Didn't repeat — dismissed as noise."
4. Tap on three laps at the same spot → red, top of the priority list. "Three passes agree."
5. Show the public map on a judge's phone: "This is live for anyone with the link."
6. Plan a route between two mapped points: "Recommended avoids the defect for +36 s."

## After each mapping session

Export for public map → import the JSON through the Operator panel at the bottom of the public map page.

## If something breaks

| Symptom | Do |
|---|---|
| Pill stays amber on the hotspot | join EyeQ-Rig, open 192.168.4.1/api/state, copy `sta_ip`, back to hotspot, paste IP, Connect |
| No jolts | Tare; check Live \|a\| peaks when tapped; lower threshold |
| Sample rate "—" | sensor not seen: 192.168.4.1/api/scan; check the ESP32 is pushed INTO the breadboard |
| Map tiles blank | laptop has no internet — check it's on the hotspot, not EyeQ-Rig |
| Rig dead | switch to dashboard.html tab in simulation mode and keep talking |

## Delete list (stray copies)

- `Desktop\Hackathon\dashboard.html` — old copy; the current one is inside `eyeq\`
- `Downloads\live_map.html`, `Downloads\live_map_1.html` — old versions
- `Downloads\EyeQ_build.zip` — superseded by the `eyeq\` folder
- `Downloads\eyeq_virtual_drive.csv` — empty test export

Move `CP210x_Universal_Windows_Driver` (folder + zip) into `Hackathon\drivers\`.
