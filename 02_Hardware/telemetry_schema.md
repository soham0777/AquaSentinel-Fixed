# Telemetry Data Schema & Binary Packing Specification — AquaSentinel V1

> **Status**: APPROVED DATA SCHEMA SPECIFICATION  
> **Target Link**: SX1276 / SX1262 LoRa Telemetry Packet  
> **Key Requirement**: Maximize information density while minimizing LoRa airtime (Duty Cycle & Power Optimization).

---

## 1. Required Data Fields Specification

| Field Name | Description | Range / Engineering Unit | Precision Target | Raw Data Type | Packed Binary Type | Packed Size | Scaling Factor |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| `device_id` | Unique Vehicle Node ID | 0 to 255 | 1 unit | `uint8_t` | `uint8_t` | 1 Byte | Direct ID (e.g. ASV-01 = 1) |
| `timestamp` | Epoch Timestamp | Seconds since 1970 | 1 sec | `uint32_t` | `uint32_t` | 4 Bytes | UNIX Epoch Seconds |
| `latitude` | GPS Latitude | -90.0000000° to +90.0000000° | $10^{-7}$ deg (~1.1 cm) | `double` | `int32_t` | 4 Bytes | $\text{Lat} \times 10^7$ |
| `longitude` | GPS Longitude | -180.0000000° to +180.0000000°| $10^{-7}$ deg (~1.1 cm) | `double` | `int32_t` | 4 Bytes | $\text{Lon} \times 10^7$ |
| `hdop` | GPS Horizontal Dilution | 0.0 to 25.5 | 0.1 HDOP | `float` | `uint8_t` | 1 Byte | $\text{HDOP} \times 10$ |
| `ph_val` | Water pH Level | 0.00 to 14.00 pH | 0.01 pH | `float` | `uint16_t` | 2 Bytes | $\text{pH} \times 100$ |
| `ec_val` | Electrical Conductivity | 0 to 20,000 µS/cm | 1 µS/cm | `float` | `uint16_t` | 2 Bytes | Direct µS/cm |
| `do_val` | Dissolved Oxygen | 0.00 to 20.00 mg/L | 0.01 mg/L | `float` | `uint16_t` | 2 Bytes | $\text{DO} \times 100$ |
| `turbidity` | Water Turbidity | 0 to 1000 NTU | 1 NTU | `float` | `uint16_t` | 2 Bytes | Direct NTU |
| `water_temp` | Water Temperature | -10.0°C to +85.0°C | 0.1 °C | `float` | `int16_t` | 2 Bytes | $\text{Temp} \times 10$ |
| `batt_voltage`| Battery Bus Voltage | 0.00V to 18.00V | 0.01 V | `float` | `uint16_t` | 2 Bytes | $\text{Volts} \times 100$ |
| `rssi` | LoRa Field Signal | -150 dBm to 0 dBm | 1 dBm | `int16_t` | `int8_t` | 1 Byte | Direct dBm |
| `health_flags`| Sensor Health Bitmask | 8 Boolean Bitflags | Bitmask | `uint8_t` | `uint8_t` | 1 Byte | Bit 0:pH, Bit 1:EC, Bit 2:DO, Bit 3:Turb, Bit 4:Temp, Bit 5:GPS |
| `anomaly_stat`| Anomaly Score & Status | 0 to 255 (0=Normal, >128=Spike)| 1 score unit | `uint8_t` | `uint8_t` | 1 Byte | Bit 7: Anomaly Flag, Bits 0-6: Score |
| **TOTAL PACKET SIZE**| | | | | | **26 Bytes** | **Ultra-Compact** |

---

## 2. C++ Packed Structure Definition (`telemetry_packet.h`)

```cpp
#ifndef TELEMETRY_PACKET_H
#define TELEMETRY_PACKET_H

#include <stdint.h>

// Enforce 1-byte boundary alignment without compiler padding
#pragma pack(push, 1)

struct TelemetryPacket {
    uint8_t  device_id;     // Device ID (1 Byte)
    uint32_t timestamp;     // Epoch Seconds (4 Bytes)
    int32_t  latitude;      // Lat * 1e7 (4 Bytes)
    int32_t  longitude;     // Lon * 1e7 (4 Bytes)
    uint8_t  hdop;          // HDOP * 10 (1 Byte)
    uint16_t ph_val;        // pH * 100 (2 Bytes)
    uint16_t ec_val;        // EC in uS/cm (2 Bytes)
    uint16_t do_val;        // DO * 100 mg/L (2 Bytes)
    uint16_t turbidity;     // Turbidity in NTU (2 Bytes)
    int16_t  water_temp;    // Temp * 10 degC (2 Bytes)
    uint16_t batt_voltage;  // Volts * 100 (2 Bytes)
    int8_t   rssi;          // RSSI in dBm (1 Byte)
    uint8_t  health_flags;  // Sensor Health Bitmask (1 Byte)
    uint8_t  anomaly_status;// Anomaly Flag & Score (1 Byte)
};

#pragma pack(pop)

// Static assertion to verify exactly 26 bytes size
static_assert(sizeof(TelemetryPacket) == 26, "TelemetryPacket struct must be exactly 26 bytes!");

#endif // TELEMETRY_PACKET_H
```

---

## 3. Transmission Airtime & Performance Impact
- **Payload Size**: 26 Bytes
- **LoRa Settings**: Spreading Factor SF = 7, Bandwidth BW = 125 kHz, Coding Rate CR = 4/5.
- **Time-on-Air (ToA)**: **~56.6 ms** per transmission packet!
- **Duty Cycle Compliance**: Transmitting 26 bytes every 15 minutes utilizes $< 0.01\%$ airtime, strictly adhering to international regulatory duty cycle limits (< 1%) and extending vehicle battery life.
