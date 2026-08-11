# System Architecture: AquaSentinel-Fixed V1

## 1. Executive Concept Summary
AquaSentinel-Fixed is a stationary, buoyant water-quality sensing station constrained to a vertical 316L stainless steel guide pole without active propulsion, motors, or GPS navigation. It floats at the surface of rivers, lakes, and estuaries to continuously gather water quality metrics.

```
+-------------------------------------------------------------------------------+
|                           AQUASENTINEL-FIXED V1                               |
|              Pole-Anchored Buoyant Water-Quality Sensing Station              |
+-------------------------------------------------------------------------------+
       |                                       |
       v                                       v
[MECHANICAL HULL & MOUNT]              [ELECTRONICS & SENSORS]
- Twin HDPE 110mm Pontoons             - ESP32-S3 Microcontroller
- Draft: 49.2mm (44.7% Submergence)    - 12.8V 6Ah 4S LiFePO4 Battery Pack
- 316L Stainless Steel Guide Pole      - Dedicated 4S MPPT Solar Charger
- Anti-Rotation Sliding Carriage       - TPS5430 Buck -> B0505S-1W -> TPS7A20 LDO
- Mechanical Hard Stops & Shear Pins   - ADS1115 16-Bit Isolated ADC
- Non-Metallic Polypropylene Guard     - MicroSD SPI Data Logger
- Submerged PVC Stilling Tube          - Core Sensors (pH, Temp, Turb, EC, DO, Level)
```

---

## 2. Frozen Production Subsystem Parameters

| Subsystem | Parameter | Frozen Production Engineering Spec |
|---|---|---|
| **Hull Geometry** | Pontoon Dimensions | Dual 110mm OD × 1.2m length HDPE pipes ($22.81\text{ L}$ max volume) |
| **Geometric Draft** | Theoretical Static Draft | **49.2 mm (44.7% pontoon outer diameter submergence)** for 9.88 kg loaded mass |
| **Reserve Margin** | Net Reserve Buoyancy | $12.93\text{ L}$ ($2.31\times$ gross ratio, $130.9\%$ reserve margin) |
| **Hydrodynamic Stress** | Drag & Pole Stress | Drag force $F_D = 170.0\text{ N}$ @ 2.0m/s flow; Bending Stress $\sigma_{max} = 60.7\text{ MPa}$ (**Safety Factor SF = 4.78x**) |
| **Breakaway Pins** | Sacrificial Protection | Dual 6mm Delrin shear pins (shears at $>1.2\text{ kN}$ load) |
| **Power Cascade** | Isolated Regulation | 12.8V Bat -> TPS5430 5V Buck -> B0505S-1W -> TPS7A20 3.3V Precision LDO |
| **Isolated Load** | B0505S Utilization | $21.0\text{ mA}$ peak load (**10.5% capacity utilization**) |
| **Transient Target** | LTE Oscilloscope Target | $470\mu\text{F}$ polymer capacitor (Bench oscilloscope verification target) |
| **Autonomy Label** | Zero-Sunlight Buffer | **46.8 Days (Modelled Worst-Case)** / **55.1 Days (Nominal 25°C)** |
| **Water Level** | Primary Sensor | Submerged 316L SS Vented Gauge Pressure Transducer |
| **Biofouling Engine**| Diagnostic Method | Multi-factor $S_{bio}$ inference score calculation |
