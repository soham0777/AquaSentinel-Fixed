# LoRa Transceiver Module Selection — AquaSentinel V1

> **Status**: APPROVED LORA FREQUENCY & CORRECTION  
> **Frequency Band**: 865 – 867 MHz (Wireless Planning & Coordination Wing, India License-Exempt Band)  
> **Correction**: SX1278 is optimized for 433/470 MHz and is **INCORRECT** for 866 MHz. V1 uses **SX1276** or **SX1262** series transceivers.

---

## 1. Transceiver Chipset Comparison (SX1276 vs SX1262)

| Feature / Metric | Semtech SX1276 | Semtech SX1262 | Winner for AquaSentinel V1 |
| :--- | :--- | :--- | :--- |
| **Supported Frequency Range** | 137 – 1020 MHz (Includes 865–867 MHz) | 150 – 960 MHz (Includes 865–867 MHz) | Both |
| **Max Tx Power Output** | +20 dBm (100 mW) | +22 dBm (160 mW) | **SX1262** (+2 dBm higher link budget) |
| **Rx Current Draw** | ~11.0 mA | ~4.6 mA (with DC-DC converter) | **SX1262** (58% lower power draw) |
| **Interface Protocol** | SPI Bus + Discrete DIO Interrupts | SPI Bus + BUSY Pin + IRQ | **SX1276** (Simpler library support: RadioLib / LoRa) |
| **Library Ecosystem** | RadioLib, Arduino-LMIC, Sandeep Mistry | RadioLib, Semtech SX126x | Both supported in RadioLib |
| **Module Availability** | Extremely High (RFM95W-868) | High (Waveshare / EBYTE E22) | **SX1276** (RFM95W widely available in India) |

---

## 2. Candidate SPI-Based Module Packages

### Candidate 1: HopeRF RFM95W-868S2 (SX1276 Based) — *RECOMMENDED FOR V1*
- **Chipset**: Semtech SX1276
- **Frequency**: 868 MHz (Tunable to 865.0 – 867.0 MHz via software registers)
- **Interface**: Hardware SPI (VSPI)
- **Tx Power**: Up to +20 dBm (100 mW)
- **Package**: SMD castellated / breakout board with IPEX/SMA antenna connector

### Candidate 2: EBYTE E22-868T22S (SX1262 Based)
- **Chipset**: Semtech SX1262
- **Frequency**: 850.125 – 930.125 MHz
- **Interface**: Hardware SPI
- **Tx Power**: Up to +22 dBm (160 mW)

---

## 3. Hardware SPI Interface Pin Allocation

| LoRa Signal Name | ESP32 GPIO | Direction | Description |
| :--- | :--- | :--- | :--- |
| **SPI_SCK** | GPIO 18 | Output | Hardware VSPI SCK (Dedicated exclusively to LoRa) |
| **SPI_MISO** | GPIO 19 | Input | Hardware VSPI MISO |
| **SPI_MOSI** | GPIO 23 | Output | Hardware VSPI MOSI |
| **LORA_NSS (CS)** | GPIO 5 | Output | VSPI Chip Select (Strapping Pin: Must be HIGH at boot) |
| **LORA_RESET** | GPIO 14 | Output | Hardware Reset Line |
| **LORA_DIO0** | GPIO 26 | Input / IRQ | Packet Rx / Tx Done Interrupt Signal |

---

## 4. Antenna & Regulatory Requirements
- **Frequency Sub-band**: 865.000 MHz to 867.000 MHz.
- **WPC India Regulations**: GSR 564(E) dated 30th July 2008 allows license-exempt operation in 865–867 MHz with maximum Effective Isotropically Radiated Power (EIRP) of up to 1 Watt (+30 dBm).
- **Antenna Type**: 868 MHz Omnidirectional 3 dBi SMA Rubber Duck Antenna mounted externally on top of the Pelican enclosure, away from the motor driver power cabling.
