# Power Architecture & Autonomy Math: AquaSentinel-Fixed

## 1. Power System Topology & Rail Flow

AquaSentinel-Fixed utilizes a 12.8V 4S LiFePO4 battery pack charged by a dedicated 4S MPPT Solar Charge Controller, with multi-stage buck and low-noise LDO regulation for clean digital and isolated analog power rails.

```
┌──────────────────┐
│ 15W PV Panel     │ (Vmp = 18.2V, Imp = 0.82A)
└────────┬─────────┘
         │
┌────────▼────────────────────────────────────────────┐
│ Dedicated 4S LiFePO4 MPPT Solar Charge Controller   │
│ (Charge Profile: 14.6V Absorption / 13.8V Float)    │
└────────┬────────────────────────────────────────────┘
         │
┌────────▼────────────────────────────────────────────┐
│ 12.8V 6.0Ah LiFePO4 Battery Pack (76.8 Wh Nominal)   │
│ Integrated 4S BMS (Over-charge, Over-discharge, Temp)│
└────────┬────────────────────────────────────────────┘
         │
         │ (12.8V Main Power Bus)
┌────────▼────────────────────────────────────────────┐
│ TPS5430 Primary 5.0V Buck Regulator (3.0A Rating)    │
│ + 470µF Polymer Decoupling Capacitor Bank           │
└────────┬────────────────────────────────────────────┘
         │
 ┌───────┴────────────────────────────────────────────┐
 │ (System 5.0V Bus)                                  │
 │                                                    │
┌▼──────────────────────┐   ┌─────────────────────────▼┐
│ Mornsun B0505S-1W     │   │ 3.3V LDO Regulator      │
│ Isolated DC/DC (5V-5V)│   │ (AP2112K-3.3)           │
└───────┬───────────────┘   └────────┬────────────────┘
        │                            │
        │ (Unregulated 5V ISO)       │ (System 3.3V Bus)
┌───────▼───────────────┐            ├─> ESP32-S3 Microcontroller
│ TPS7A20 Low-Noise LDO │            ├─> MicroSD Card Module (SPI)
└───────┬───────────────┘            ├─> LoRaWAN SX1262 Module
        │                            └─> Hydrostatic Level Transducer
        │ (Regulated 3.3V VCC_ISO_3V3)
        ├─> ADS1115 Isolated ADC
        ├─> pH AFE Op-Amps
        ├─> EC AFE AC Excitation Bridge
        └─> DO Galvanic AFE
```

---

## 2. Modelled Autonomy Math & Derating Pipeline

> [!NOTE]
> **Labeling Standard**: The calculated 46.8-day figure represents **Modelled Worst-Case Autonomy**. Final battery autonomy shall be experimentally verified via a controlled discharge test under field temperature conditions.

1. **Nominal Battery Energy ($E_{nom}$)**:
   $$E_{nom} = 12.8\text{ V} \times 6.0\text{ Ah} = 76.80\text{ Wh} = 76,800\text{ mWh}$$

2. **Usable State of Charge Window ($\eta_{SOC} = 85\%$)**:
   $$E_{usable\_bat} = 76.80\text{ Wh} \times 0.85 = 65.28\text{ Wh}$$

3. **Synchronous Buck Regulator Efficiency ($\eta_{reg} = 92\%$)**:
   $$E_{delivered} = 65.28\text{ Wh} \times 0.92 = 60.06\text{ Wh}$$

4. **Cold Temperature ($5^\circ\text{C}$) & Battery Aging Derating ($\eta_{env/age} = 85\%$)**:
   $$E_{effective} = 60.06\text{ Wh} \times 0.85 = \mathbf{51.05\text{ Wh} = 51,050\text{ mWh}}$$

5. **Daily Energy Consumption ($E_{daily}$)**:
   $$E_{daily} = 96\text{ cycles/day} \times 11.359\text{ mWh/cycle} = 1,090.5\text{ mWh/day} = \mathbf{1.0905\text{ Wh/day}}$$

6. **Modelled Autonomy Results**:
   $$\text{Modelled Worst-Case Autonomy (5}^\circ\text{C Ambient)} = \frac{51,050\text{ mWh}}{1,090.5\text{ mWh/day}} = \mathbf{46.8\text{ Days}}$$
   $$\text{Modelled Nominal Autonomy (25}^\circ\text{C Ambient)} = \frac{60,060\text{ mWh}}{1,090.5\text{ mWh/day}} = \mathbf{55.1\text{ Days}}$$

---

## 3. Peak Current & Transient Voltage Protection Verification Standard

- **Peak Load**: 5.0V System Bus peak current during simultaneous SIM7080G LTE transmission slot ($1.50\text{ A}$) + sensors ($0.15\text{ A}$) = **1.65 A peak load** ($8.25\text{ W}$).
- **Capacitive Support**: A $470\mu\text{F} / 10\text{V}$ low-ESR conductive polymer tantalum capacitor is installed at the 5.0V output rail of the TPS5430 regulator.
- **Verification Requirement**: A $470\mu\text{F}$ low-ESR polymer bulk capacitor is provided for transient support; exact rail voltage deviation during SIM7080G cellular transmission bursts shall be experimentally verified using an oscilloscope during bench testing to guarantee voltage droop remains $< 45\text{ mV}$.
