<div align="center">

# 🌊 AquaSentinel-Fixed V1
### Pole-Anchored Buoyant Water-Quality Monitoring Station

[![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)](LICENSE)
[![Platform: ESP32-S3](https://img.shields.io/badge/Platform-ESP32--S3-orange.svg)](https://www.espressif.com/)
[![Hardware: 316L SS + HDPE](https://img.shields.io/badge/Hardware-316L_SS_%2B_HDPE-brightgreen.svg)]()
[![Status: earlier design](https://img.shields.io/badge/Status-earlier_design-lightgrey.svg)](https://github.com/soham0777/AquaSentinel)

> **One-Line Concept**: *“A pole-anchored, buoyant water-quality monitoring station that floats at the water surface without propulsion.”*

[**Explore Digital Twin Dashboard**](05_Dashboard/index.html) • [**Build & Assembly Guide**](BUILD_GUIDE.md) • [**Presentation Kit**](Presentation_Assets/)

</div>

> **This is an earlier design (August 2026).** The project continued as [AquaSentinel](https://github.com/soham0777/AquaSentinel), which replaced the ESP32 node with a Raspberry Pi and an Arduino Nano sensor hub and went to the AAKRUTI 2026 India Finale. This repository is kept for the design history.

---

## 📌 Executive Summary

**AquaSentinel-Fixed** is an open-source, stationary, buoyant surface water-quality monitoring station engineered for long-term deployment in rivers, lakes, and estuaries. 

Unlike conventional floating boats, active water drones, or underwater submarines, AquaSentinel remains physically anchored at a selected location using a **vertical 316L stainless steel guide pole** and a **low-friction Delrin anti-rotation carriage**. As water levels fluctuate during tides, seasonal rain, or flood surges (up to $\pm 1.75\text{ m}$ travel limit), the station floats vertically on twin UV-resistant HDPE pontoons while remaining locked in X/Y coordinates and rotation without needing motors, propellers, or GPS navigation.

All processing microcontrollers, solar MPPT controllers, and LiFePO4 batteries are housed safely inside an **IP68 waterproof enclosure** above the waterline, while a central submerged slotted stilling tube protects 6 core water-quality probes.

---

## 🏗️ System Architecture & Structural Schematic

```
===================================================================================
                             AQUASENTINEL-FIXED V1
             Pole-Anchored Buoyant Surface Sensing Infrastructure
===================================================================================

       SOLAR PANEL
    ┌───────────────┐
    │  15W PV Panel │ (Mounted at 25° Tilt)
    └───────┬───────┘
            │
  ┌───────────────────┐
  │ Waterproof Box    │ (IP68 Enclosure - 1.0m 24h Immersion Rated)
  │ ESP32 + 12.8V Bat │
  └─────────┬─────────┘
            │
===== TOP MECHANICAL HARD STOP =======================================
            │
┌───────────┴───────────┐  <--- Anti-Rotation Sliding Carriage (Delrin/Brass Rollers)
│    FLOATING FRAME     │======[ 316L STAINLESS STEEL GUIDE POLE (50mm Dia) ]
└───────┬───────┬───────┘======[ Anchored to Riverbed / Pier / Bank ]
        │       │               (Sacrificial Delrin Shear Pins Fitted)
      ┌─┴─┐   ┌─┴─┐
      │   │   │   │  (Twin 110mm HDPE Pontoons - Catamaran Floatation)
      └───┘   └───┘  <--- Waterline at 49.2mm (44.7% Submergence)
        │       │
    ┌───┴───────┴───┐
    │ Submerged     │
    │ Stilling Tube │ (Houses Probes + Vented Gauge Transducer)
    └───────┬───────┘
            │
   ┌─────────────────┐
   │ Non-Metallic    │ (Removable Washable Polypropylene Mesh)
   │ Debris Guard    │
   └─────────────────┘
            │
===== BOTTOM MECHANICAL HARD STOP ====================================
~~~~~~~~~~~~~~~~~~~~ WATER SURFACE ~~~~~~~~~~~~~~~~~~~~
```

---

## 🖼️ Visual Overview

```mermaid
flowchart LR
    P["☀️ Solar panel<br/>12 V LiFePO4 battery"] --> E["ESP32 edge node<br/>reads and checks"]
    S["Submerged sensors<br/>pH · turbidity · EC · temp · level"] --> E
    E --> L["microSD log<br/>(SPI, failover)"]
    E --> G["LTE-M / NB-IoT<br/>gateway"]
    G --> D["Web telemetry<br/>dashboard"]
```

<div align="center">

*End-to-end workflow: solar power → ESP32 edge node → submerged sensors → SD failover log / LTE gateway → real-time dashboard.*

<img src="Presentation_Assets/01_CAD_Concept_Sketch.png" width="95%" alt="2D CAD schematic of the stationary buoyant monitoring station"/>

*2D CAD schematic (WQMS-001-C): guide pole, Delrin collar, twin HDPE pontoons, IP68 electronics box and slotted sensor sonde tube.*

</div>

---

## ⭐ Core Innovations & Engineering Breakthroughs

| Innovation Layer | Engineering Feature & Technical Spec | Impact & Advantage |
|---|---|---|
| ⚓ **Passive Flotation** | Dual $110\text{ mm}$ OD $\times 1.2\text{ m}$ HDPE pontoons; **Draft = $49.2\text{ mm}$ (44.7% submergence)** for $9.88\text{ kg}$ loaded mass; **130.9% reserve buoyancy margin**. | Eliminates thrusters, propellers, GPS navigation, and motor battery drain. |
| 🛡️ **Hydrodynamic Safety** | Drag force $F_D = 170.0\text{ N}$ @ 2.0m/s flow; Cantilever bending stress $\sigma_{max} = \mathbf{60.7\text{ MPa}}$ on 50mm 316L SS pole (**Safety Factor $SF = 4.78\times$** against 290 MPa yield). Sacrificial 6mm Delrin shear pins ($>1.2\text{ kN}$ breakaway). | Protects riverbed foundation during extreme flood log impacts. |
| ⚡ **Signal Isolation** | $12.8\text{V Bat} \xrightarrow{\text{TPS5430 Buck}} 5\text{V System} \xrightarrow{\text{B0505S-1W (1500VDC Iso)}} \text{VCC\_RAW} \xrightarrow{\text{TPS7A20 LDO}} \text{VCC\_ISO\_3V3} \xrightarrow{\text{ISO1540}} \text{ADS1115 ADC}$. | Completely eliminates ground loop probe crosstalk in conductive water. |
| 🔋 **46.8-Day Autonomy** | 12.8V 6.0Ah LiFePO4 battery ($76.8\text{ Wh}$) + dedicated 4S MPPT solar charger + 15W PV panel. Derated usable energy ($51.05\text{ Wh}$) supports **46.8 Days of zero-sunlight battery operation** (1.09 Wh/day draw). | Ensures long-term continuous field operation without battery depletion. |
| 💾 **Data Resilience** | SPI MicroSD card logger (`telemetry_log.csv`) + ESP32-S3 RTC 15-minute deep-sleep duty cycle. | Guarantees zero data loss during cellular/LoRa connection outages. |
| 🦠 **Biofouling Engine** | Multi-factor $S_{bio}$ inference scoring algorithm tracking optical voltage attenuation, 7-day variance drift, and cumulative underwater hours ($>500\text{ h}$). | Flags biofouling suspicion before probe data is corrupted. |

---

## 📊 Core Sensor Suite Overview

| Parameter | Sensor Model / Technology | Operating Voltage | Interface Type | Isolation Topology |
|---|---|---|---|---|
| **Water Temperature** | DS18B20 Sealed Probe | 3.3V System | 1-Wire Digital (GPIO4) | Direct MCU Pin |
| **pH Level** | Sealed Glass Combination Electrode | 3.3V Iso | Analog $\rightarrow$ ADS1115 Ch 0 | B0505S + TPS7A20 + ISO1540 |
| **Optical Turbidity** | TS-300B Nephelometric IR | 5.0V System | Analog $\rightarrow$ ESP32 GPIO5 | MOSFET Rail Power-Gated |
| **Conductivity (EC/TDS)** | Graphite 2-Electrode ($K=1.0$) | 3.3V Iso | Analog $\rightarrow$ ADS1115 Ch 1 | AC Excitation Bridge + ISO1540 |
| **Dissolved Oxygen (DO)** | Galvanic DO Probe | 3.3V Iso | Analog $\rightarrow$ ADS1115 Ch 2 | Micro-amp AFE + ISO1540 |
| **Water Level (Depth)** | Submerged Vented Gauge Transducer | 3.3V System | Analog $\rightarrow$ ADS1115 Ch 3 | 316L SS Vented Sensor (0.5-4.5V) |

---

## 📂 Repository Directory Layout

```text
AquaSentinel/
├── README.md                                    # GitHub Master Overview & Project Summary
├── BUILD_GUIDE.md                               # Step-by-Step 5-Phase Master Assembly Manual
│
├── 01_Engineering/                              # Systems Engineering Specifications
│   ├── system_architecture.md                   # System Baseline & Subsystem Spec Overview
│   ├── mechanical_anchor_design.md              # Buoyancy Math (49.2mm), Pole Bending Stress & Hard Stops
│   ├── power_architecture.md                    # 4S LiFePO4 Solar MPPT Charger & Autonomy Math (46.8 Days)
│   ├── isolation_architecture.md                # B0505S-1W + TPS7A20 LDO + ISO1540 Topology Specs
│   └── sensor_interface_matrix.md              # ESP32-S3 Pin Mapping & Hydrostatic Level Calibration
│
├── 02_Hardware/                                 # Hardware Production Specs & BOM
│   └── bom/
│       └── stationary_station_bom.csv           # Itemized Production BOM CSV ($373.60 Total Frozen Cost)
│
├── 03_Firmware/                                 # Production Embedded Firmware
│   └── stationary_node_firmware.cpp             # ESP32-S3 C++ Source (RTC Sleep + SD + Biofouling)
│
├── 04_Testing/                                  # Test Protocols & Acceptance Checklists
│   ├── verification_plan.md                     # Bench, Tank & Field Verification Test Protocol
│   └── acceptance_checklist.md                  # Phase Sign-Off Acceptance Checklist
│
├── 05_Dashboard/                                # Real-time Web Telemetry Dashboard & Simulator
│   ├── README.md                                # Dashboard User & Quickstart Guide
│   ├── index.html                               # Glassmorphism HTML5 Single-Page UI
│   ├── style.css                                # Glassmorphism Dark Mode Stylesheet
│   └── app.js                                   # Digital Twin SVG Inspector & Chart.js Simulator Logic
│
└── Presentation_Assets/                         # Presentation Diagrams & High-Res CAD Sketches
    ├── 01_CAD_Concept_Sketch.png                # Technical 2D CAD Blueprint Diagram
    ├── 02_System_Workflow_Diagram.jpg           # 5-Step System Architecture Flowchart
    ├── 03_Buoy_Reference_Diagram.jpg            # Sonde Buoy Structural Vector Diagram
    ├── 04_Slide2_Prior_Art_and_Problem.jpg      # Problem & Prior Art Limitations Diagram
    ├── 05_Minimal_Horizontal_Workflow.jpg       # Minimal 5-Node Line Flowchart
    └── 06_Micro_3Step_Workflow.jpg              # Micro 3-Node Line Diagram
```

---

## 🛠️ Step-by-Step Build Order

Follow the 5 phased milestones in **[BUILD_GUIDE.md](BUILD_GUIDE.md)**:

1. **Phase 1 — Electronics Bench Prototype**: Wire ESP32-S3 to all 6 sensors + SPI MicroSD card logger on breadboard. Validate median filtering and local data logging.
2. **Phase 2 — Power System & Oscilloscope Test**: Connect 12.8V 4S LiFePO4 battery + 4S MPPT solar charger + TPS5430 buck + B0505S-1W + TPS7A20 LDO. Perform oscilloscope transient voltage dip test during cellular transmission bursts.
3. **Phase 3 — Mechanical Fabrication**: Build 2x 110mm × 1.2m HDPE pontoons, 2040 aluminium cross-frame, anti-rotation Delrin carriage, 316L SS hard stop clamps, sacrificial Delrin shear pins, submerged stilling tube, non-metallic polypropylene mesh guard, and IP68 enclosure.
4. **Phase 4 — Laboratory Tank Integration**: Assemble platform, test static draft (**49.2mm / 44.7% submergence**), freeboard ($212\text{ mm}$), trim, carriage sliding clearance, and 24-hour continuous power draw.
5. **Phase 5 — Field Deployment**: Anchor 50mm OD 316L guide pole to riverbed/pier, install carriage and hard stops, perform 3-point sensor calibration, and verify cloud telemetry streaming to the web dashboard.

---

## 📜 License & Open-Source Citation

This project is licensed under the **MIT License** — feel free to use, modify, and deploy for research, environmental monitoring, or academic competitions.

*Created for the AAKRUTI Innovation Competition (Entry ID: AG26-1500$41) | Sanjivani Hero's Journey.*
