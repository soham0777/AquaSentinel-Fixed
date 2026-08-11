# Electrical Signal Isolation Architecture: AquaSentinel-Fixed

## 1. Technical Topology & Power Cascade

- **Mornsun B0505S-1W**: Powered from TPS5430 System 5.0V Rail.
- **TPS7A20 Precision LDO**: Unregulated B0505S output passes through a TPS7A20 ultra-low-noise (9 µVrms) linear regulator to generate a clean **3.3V Precision Analog Reference Rail (`VCC_ISO_3V3`)** for the ADS1115 ADC and AFE Op-Amps.

```
┌──────────────────┐
│ 12.8V Battery    │
└────────┬─────────┘
         │
┌────────▼────────────────────────────────────────────┐
│ TPS5430 Primary 5.0V Buck Regulator                 │
└────────┬────────────────────────────────────────────┘
         │
 ┌───────┴────────────────────────────────────────────┐
 │ SYSTEM 5.0V RAIL                                   │
 └───────┬────────────────────────────────────────────┘
         │
┌────────▼─────────────────┐   ================ ISOLATION BOUNDARY ================
│ Mornsun B0505S-1W        │   (1500 VDC Power Isolation / 2500 Vrms Signal Iso)
│ Isolated DC/DC Converter │
└────────┬─────────────────┘   ====================================================
         │ (Unregulated 5V VCC_ISO_RAW)
┌────────▼─────────────────┐
│ TPS7A20 Low-Noise LDO    │
└────────┬─────────────────┘
         │ (Regulated 3.3V VCC_ISO_3V3 & GND_ISO)
┌────────▼────────────────────────────────────────────┐
│ ADS1115 16-Bit ADC + Electrochemical Probes (pH, EC)│
└────────┬────────────────────────────────────────────┘
         │ (Isolated I2C Bus: SDA_ISO, SCL_ISO with 4.7kΩ Pull-ups to VCC_ISO_3V3)
┌────────▼────────────────────────────────────────────┐
│ Texas Instruments ISO1540 Bidirectional I2C Isolator│
└────────┬────────────────────────────────────────────┘
         │ (System I2C Bus: SDA, SCL with 4.7kΩ Pull-ups to System 3.3V)
┌────────▼────────────────────────────────────────────┐
│ ESP32-S3 Microcontroller (System 3.3V Rail & GND)   │
└─────────────────────────────────────────────────────┘
```

---

## 2. Isolated Domain Load Budget Calculation

| Component | Operating Rail | Peak Current (mA) | Peak Power (mW) | % of B0505S Capacity |
|---|---|---|---|---|
| TI ISO1540 (Side 2 Isolated) | VCC_ISO_3V3 | 1.8 mA | 5.9 mW | 0.6% |
| TI ADS1115 16-Bit ADC | VCC_ISO_3V3 | 0.2 mA | 0.7 mW | 0.1% |
| pH Glass Electrode AFE | VCC_ISO_3V3 | 2.5 mA | 8.25 mW | 0.8% |
| EC Probe AC Excitation Bridge | VCC_ISO_3V3 | 15.0 mA | 49.5 mW | 5.0% |
| DO Galvanic Probe AFE | VCC_ISO_3V3 | 1.5 mA | 4.95 mW | 0.5% |
| **TOTAL ISOLATED LOAD** | **VCC_ISO_3V3** | **21.0 mA** | **69.3 mW** | **10.5% Capacity Utilization** |

---

## 3. PCB Layout Rules
- **Ground Split**: Complete isolation gap between `GND_SYSTEM` and `GND_ISO`.
- **Creepage & Clearance**: Minimum **2.5 mm creepage gap** with a milled isolation channel under the ISO1540 IC.
