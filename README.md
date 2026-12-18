<div align="center">

# 🛣️ EyeQ

### Smart Road Intelligence & Predictive Maintenance Insights

*Transforming road vibrations into actionable infrastructure data.*

<br>

[![Live Dashboard](https://img.shields.io/badge/▶_LIVE_DASHBOARD-2563EB?style=for-the-badge)](https://vibhuttiisharma.github.io/eyeq/dashboard.html)
[![Interactive Map](https://img.shields.io/badge/INTERACTIVE_MAP-0D9488?style=for-the-badge)](https://vibhuttiisharma.github.io/eyeq/live_map.html)
[![Data Viewer](https://img.shields.io/badge/DATA_VIEWER-7C3AED?style=for-the-badge)](https://vibhuttiisharma.github.io/eyeq/road_map_viewer.html)

<br>

![ESP32](https://img.shields.io/badge/ESP32-181717?style=flat-square&logo=espressif&logoColor=white)
![JavaScript](https://img.shields.io/badge/JavaScript-181717?style=flat-square&logo=javascript)
![Python](https://img.shields.io/badge/Python-181717?style=flat-square&logo=python)
![Leaflet](https://img.shields.io/badge/Leaflet-181717?style=flat-square&logo=leaflet)
![IoT](https://img.shields.io/badge/IoT-181717?style=flat-square)
![Analytics](https://img.shields.io/badge/Data_Analytics-181717?style=flat-square)

</div>

---

## 01 · About the Project

EyeQ is an IoT-based road condition monitoring prototype that
combines sensor data, geospatial visualisation and analytical
techniques to identify potential road defects and support
data-driven maintenance planning.

The system distinguishes recurring road irregularities from
isolated vibrations through repeat-pass confirmation.

> **Project Focus**
>
> IoT · Data Analytics · Smart Cities · Geospatial Intelligence

---

## 02 · Dashboard Preview

<div align="center">

[![EyeQ Dashboard](./eyeq-dashboard.jpg)](https://vibhuttiisharma.github.io/eyeq/dashboard.html)

*Interactive road condition monitoring dashboard*

</div>

---

## 03 · Key Features

| Feature | Description |
|:---|:---|
| 📡 Sensor Monitoring | Captures acceleration and jolt readings |
| 📍 Geospatial Mapping | Visualises road conditions geographically |
| 📊 Data Analytics | Evaluates road segment conditions |
| 🔍 Noise Filtering | Separates isolated and recurring events |
| 🚦 Defect Classification | Categorises road condition severity |
| 📈 Maintenance Ranking | Identifies priority road segments |
| 🖥️ Simulation Mode | Demonstrates functionality without hardware |

---

## 04 · Data Processing Pipeline

​```mermaid
flowchart LR
    A[Sensor Data] --> B[Data Filtering]
    B --> C[Defect Detection]
    C --> D[Road Scoring]
    D --> E[Visualisation]

    style A fill:#2563EB,color:#fff
    style B fill:#0891B2,color:#fff
    style C fill:#0D9488,color:#fff
    style D fill:#7C3AED,color:#fff
    style E fill:#9333EA,color:#fff
​```

---

## 05 · Analytics & Performance Metrics

| Metric | Purpose |
|:---|:---|
| Road Coverage | Percentage of surveyed road segments |
| Confirmed Defects | Recurring irregularities detected |
| Awaiting Repeat | Events pending further validation |
| Noise Filtered | Isolated events removed |
| Maintenance Priority | Ranking based on road condition |

---

## 06 · Technology Stack

| Layer | Technologies |
|:---|:---|
| Hardware | ESP32, MPU6050, NEO-6M GPS |
| Programming | C++, JavaScript, Python |
| Frontend | HTML5, CSS3 |
| Visualisation | Leaflet.js, Interactive Maps |
| Routing | OSRM |
| Development | Arduino IDE, Git, GitHub |

---

## 07 · Experience the Simulation

No hardware or installation required.

1. Launch the **Live Dashboard**.
2. Select **Simulate potholes**.
3. Observe the virtual vehicle completing multiple laps.
4. Monitor changes in road coverage and defect confirmation.
5. Explore the maintenance priority rankings.

<div align="center">

[![Launch](https://img.shields.io/badge/LAUNCH_SIMULATION_→-2563EB?style=for-the-badge)](https://vibhuttiisharma.github.io/eyeq/dashboard.html)

</div>

---

## 08 · Future Enhancements

- Machine learning-based pothole classification
- Historical road deterioration analysis
- Automated maintenance reports
- Cloud-based data storage
- Advanced geospatial analytics

---

## 09 · Technical Documentation
