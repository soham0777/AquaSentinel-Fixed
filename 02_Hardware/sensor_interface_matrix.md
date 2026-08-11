# Sensor Interface Matrix & Pinout Allocation: AquaSentinel-Fixed

## 1. V1 Core Sensor Suite Overview

| Priority | Parameter | Sensor Model / Technology | Operating Voltage | Interface Type | Signal Conditioning / Isolation |
|---|---|---|---|---|---|
| ⭐⭐⭐⭐⭐ | **Water Temperature** | DS18B20 Sealed Probe | 3.3V System | 1-Wire Digital (GPIO4) | 4.7kΩ Pull-up, Direct ESP32 Pin |
| ⭐⭐⭐⭐⭐ | **pH** | Sealed Combination Glass Electrode | 3.3V Iso | Analog -> ADS1115 (Ch 0) | High-Impedance Op-Amp + TPS7A20/B0505S/ISO1540 |
| ⭐⭐⭐⭐⭐ | **Turbidity** | Optical TS-300B Nephelometric | 5.0V System | Analog -> ESP32 ADC (GPIO5) | Transimpedance Amp + 850nm IR LED |
| ⭐⭐⭐⭐ | **EC / TDS** | Graphite 2-Electrode (K=1.0) | 3.3V Iso | Analog -> ADS1115 (Ch 1) | AC Excitation Driver + TPS7A20/B0505S/ISO1540 |
| ⭐⭐⭐⭐ | **Dissolved Oxygen** | Galvanic DO Probe | 3.3V Iso | Analog -> ADS1115 (Ch 2) | Micro-amp Current AFE + TPS7A20/B0505S/ISO1540 |
| ⭐⭐⭐ | **Water Level (Depth)** | Submerged Vented Gauge Pressure | 3.3V System | Analog -> ADS1115 (Ch 3) | 316L SS Vented Transducer (0.5-4.5V Output) |

---

## 2. Microcontroller Pin Mapping (ESP32-S3 WROOM-1)

```
                       ESP32-S3 WROOM-1 PINOUT
                     ┌─────────────────────────┐
             3V3 ─── │  1 [3V3]       [GND] 40 │ ─── GND
    EN (Reset)   ─── │  2 [EN]       [IO38] 39 │ ─── SD_CS (MicroSD SPI)
    DS18B20 Temp ─── │  3 [IO4]      [IO37] 38 │ ─── SD_MOSI (MicroSD SPI)
    Turbidity ADC─── │  4 [IO5]      [IO36] 37 │ ─── SD_MISO (MicroSD SPI)
    SYS_I2C_SDA  ─── │  5 [IO6]      [IO35] 36 │ ─── SD_SCK (MicroSD SPI)
    SYS_I2C_SCL  ─── │  6 [IO7]      [IO34] 35 │ ─── PWR_GATE_SENSORS (MOSFET)
    LoRa_NSS     ─── │  7 [IO8]      [IO33] 34 │ ─── PWR_GATE_LTE (MOSFET)
    LoRa_DIO1    ─── │  8 [IO9]      [IO21] 33 │ ─── Status LED (Green)
    LoRa_RST     ─── │  9 [IO10]     [IO20] 32 │ ─── Fault LED (Red)
    LTE_TX       ─── │ 10 [IO16]     [IO19] 31 │ ─── Battery Voltage ADC (GPIO19)
    LTE_RX       ─── │ 11 [IO17]     [IO18] 30 │ ─── Solar Current ADC (GPIO18)
                     └─────────────────────────┘
```

---

## 3. Hydrostatic Vented Gauge Level Equation

The submerged piezoresistive pressure transducer features an integrated atmospheric reference vent tube in its cable, inherently compensating for barometric pressure changes.

$$\text{Water Depth } h_{water} = \frac{V_{adc} - 0.50\text{ V}}{4.00\text{ V}} \times 5.0\text{ m}$$
$$\text{River Water Surface Elevation } Z_{surface} = Z_{sensor\_elevation} + h_{water}$$
