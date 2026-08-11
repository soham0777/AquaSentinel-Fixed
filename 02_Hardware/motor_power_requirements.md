# Motor Power Requirements & Propulsion Specification — AquaSentinel V1

> **Status**: APPROVED DRIVER TOPOLOGY / MOTOR CURRENT UNKNOWN  
> **Drive Configuration**: Twin Differential Surface/Underwater Thrusters (Skid-Steer Steering)  
> **Selected Driver Module**: 2x BTS7960 / IBT-2 Dual High-Power H-Bridge Driver Modules (1 per motor)

---

## 1. Driver Module Specification (BTS7960 / IBT-2)
- **Module Architecture**: Fully integrated Infineon BTS7960 high-current H-bridge ICs with thermal shut-down and overcurrent protection.
- **Operating Voltage Range**: 6.0 V to 27.0 V DC.
- **Continuous Current Capability**: 43 A peak (with active heatsink cooling).
- **Control Interface**: 3.3V and 5V micro-controller logic compatible.
  - `RPWM`: Forward Speed PWM signal (ESP32 LEDC PWM)
  - `LPWM`: Reverse Speed PWM signal (ESP32 LEDC PWM)
  - `R_EN` + `L_EN`: Tied together to ESP32 Digital Output (Driver Enable)

---

## 2. Critical Motor & Power Unknowns Register

> [!CAUTION]
> **CRITICAL HARDWARE HOLD**: The exact motor model and stall current are currently `UNKNOWN`. Per Phase 0 Architecture rules, no fuse, wire gauge, battery BMS, or power connector rating can be finalized until the motor datasheet is supplied.

| Parameter | Current Status | Dependent Hardware Design Item |
| :--- | :--- | :--- |
| **Propulsion Motor Model** | `UNKNOWN — DATASHEET REQUIRED` | Mounting footprint, shaft diameter, propeller pitch |
| **Nominal Operating Current** | `UNKNOWN — DATASHEET REQUIRED` | Average power draw, thermal dissipation, runtime |
| **Peak Stall Current (Per Motor)** | `UNKNOWN — DATASHEET REQUIRED` | **Main Fuse Rating, Battery BMS A, Wire AWG, XT Connector** |
| **Motor Inductive Back-EMF** | `UNKNOWN — DATASHEET REQUIRED` | Snubber diode rating, bulk capacitor sizing |

---

## 3. Parametric Sizing Equations (Pending Motor Datasheet)

Once the exact motor peak stall current ($I_{\text{stall}}$) is supplied, the following engineering formulas will immediately lock the power delivery components:

### A. Main Inline Fuse Rating
$$I_{\text{fuse}} = 1.25 \cdot \left( 2 \cdot I_{\text{stall}} \right)$$

### B. Battery BMS Continuous Discharge Current
$$I_{\text{BMS\_cont}} \ge 2 \cdot I_{\text{continuous\_max}} + I_{\text{electronics}}$$

### C. Battery BMS Peak Pulse Current
$$I_{\text{BMS\_peak}} \ge 2 \cdot I_{\text{stall}}$$

### D. Power Wire Gauge Sizing (Copper Conductors, < 3% Voltage Drop over 1.5m)

| Anticipated Total Peak Current | Required Wire Gauge | Recommended High-Power Connector |
| :--- | :--- | :--- |
| $< 15\text{ A}$ | 16 AWG Silicone Wire | XT60 Connector |
| $15\text{ A} - 30\text{ A}$ | 14 AWG Silicone Wire | XT60 Connector |
| $30\text{ A} - 60\text{ A}$ | 12 AWG Silicone Wire | XT90 Anti-Spark Connector |
| $> 60\text{ A}$ | 10 AWG Silicone Wire | XT90 Anti-Spark Connector |
