<div align="center">

# EyeQ
### Crowdsourced Road Condition Intelligence

![IoT](https://img.shields.io/badge/IoT-ESP32-009688?style=for-the-badge)
![JavaScript](https://img.shields.io/badge/JavaScript-F7DF1E?style=for-the-badge&logo=javascript&logoColor=black)
![Data](https://img.shields.io/badge/Data-Visualisation-8B5CF6?style=for-the-badge)

[![Live Demo](https://img.shields.io/badge/Live_Demo-Click_Here-22C55E?style=for-the-badge)](https://vibhuttiisharma.github.io/eyeq/dashboard.html)

[Live Map](https://vibhuttiisharma.github.io/eyeq/live_map.html) |
[Road Map Viewer](https://vibhuttiisharma.github.io/eyeq/road_map_viewer.html)

</div>

---

## Project Overview

EyeQ is an IoT-based road condition monitoring prototype
that collects sensor readings, identifies recurring road
irregularities and visualises road conditions through
interactive dashboards.

The project explores how sensor data can support
road maintenance planning and infrastructure monitoring.

## Dashboard Preview

![EyeQ Dashboard](./eyeq-dashboard.jpg)

## Key Features

- Real-time sensor data monitoring
- Potential pothole detection
- Repeat-pass defect confirmation
- Interactive geospatial visualisation
- Noise filtering
- Road condition scoring
- Maintenance prioritisation
- Hardware-free simulation mode

## Data Analytics Workflow

| Stage | Function |
|-------|----------|
| Data Collection | Capture acceleration and location readings |
| Data Processing | Identify jolts and filter isolated events |
| Data Validation | Confirm recurring events across three passes |
| Data Analysis | Evaluate road segment conditions |
| Visualisation | Display interactive maps and dashboard metrics |
| Decision Support | Rank potential maintenance priorities |

## Try the Demo

1. Open the live dashboard.
2. Click Simulate potholes.
3. Observe the virtual vehicle completing multiple laps.
4. Monitor coverage, recurring defects and filtered noise.
5. Explore maintenance priority rankings.

The browser simulation uses simulated data and requires
no physical hardware.

## Technology Stack

| Category | Technologies |
|----------|--------------|
| Hardware | ESP32, MPU6050, NEO-6M |
| Frontend | HTML, CSS, JavaScript |
| Mapping | Leaflet, Esri |
| Routing | OSRM |
| Firmware | Arduino C++ |

---

## Technical Documentation
