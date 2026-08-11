# AquaSentinel-Fixed V1: Master Step-by-Step Build & Assembly Guide

This document is the definitive **Master Step-by-Step Fabrication, Electronics Wiring, Power System Assembly, Firmware Flashing, and Field Deployment Manual** for the **AquaSentinel-Fixed V1** stationary water-quality monitoring platform.

> [!IMPORTANT]
> **Recommended Construction Sequence**:
> **DO NOT** assemble the entire system at once. Follow the 5 phased milestones in order to minimize cost, risk, and debugging time:
> 1. **Phase 1**: Electronics Bench Prototype (Sensors + ESP32-S3 + MicroSD Logging)
> 2. **Phase 2**: Power System & Oscilloscope Transient Testing (12.8V LiFePO4 + MPPT + TPS5430 + B0505S-1W + TPS7A20)
> 3. **Phase 3**: Mechanical Fabrication (HDPE Pontoons + 2040 Frame + Anti-Rotation Carriage + Hard Stops + Mesh Guard)
> 4. **Phase 4**: Laboratory Tank Integration & Buoyancy/Draft Verification
> 5. **Phase 5**: Field Anchor Installation & River Commissioning

---

## 🛠️ Phase 1: Electronics Bench Prototype

### Objective:
Wire the ESP32-S3 microcontroller on a breadboard/perfboard to acquire data from all 6 V1 sensors (Temperature, pH, Turbidity, EC/TDS, Dissolved Oxygen, Hydrostatic Depth) and verify 100% data logging to the MicroSD card module.

```
                            PHASE 1 BENCH BREADBOARD WIRING
                            
       ┌────────────────────────────────────────────────────────┐
       │ ESP32-S3 WROOM-1 Microcontroller                       │
       │                                                        │
       │  GPIO4  ──────> DS18B20 1-Wire Temp (with 4.7kΩ pull)  │
       │  GPIO5  ──────> Optical Turbidity TS-300B Analog Out   │
       │  GPIO6  ──────> System I2C SDA  ───────┐               │
       │  GPIO7  ──────> System I2C SCL  ───────┼──────┐        │
       │  GPIO34 ──────> MOSFET Power Gate ────┼──────┼──────┐ │
       │  GPIO38-35 ───> MicroSD Card SPI Bus   │      │      │ │
       └────────────────────────────────────────┼──────┼──────┼─┘
                                                │      │      │
                                   ┌────────────▼──────▼──────▼┐
                                   │ ISO1540 Bidirectional     │
                                   │ Isolated I2C Isolator     │
                                   └────────────┬──────┬───────┘
                                                │      │ (Isolated I2C)
                                   ┌────────────▼──────▼───────┐
                                   │ TI ADS1115 16-Bit ADC     │
                                   │ Ch0: pH Probe AFE         │
                                   │ Ch1: EC Probe AFE         │
                                   │ Ch2: DO Galvanic AFE      │
                                   │ Ch3: Hydrostatic Level    │
                                   └───────────────────────────┘
```

### Step-by-Step Bench Assembly Instructions:
1. **Prepare Breadboard & ESP32-S3**:
   - Mount ESP32-S3 WROOM-1 dev board on breadboard.
   - Connect USB-C cable to PC for flashing and serial monitoring (115200 baud).

2. **Wire 1-Wire Temperature Sensor (DS18B20)**:
   - Red wire -> 3.3V; Black wire -> GND; Yellow/White wire -> GPIO4.
   - Insert a **4.7kΩ resistor** between 3.3V and GPIO4.

3. **Wire MicroSD SPI Module**:
   - VCC -> 3.3V; GND -> GND.
   - CS -> GPIO38; MOSI -> GPIO37; MISO -> GPIO36; SCK -> GPIO35.
   - Insert a FAT32-formatted 16GB/32GB MicroSD card.

4. **Wire Analog Sensors & Isolated ADC Front-End**:
   - Connect System $I^2C$ (GPIO6 SDA, GPIO7 SCL) to ISO1540 Side 1 (with 4.7kΩ pull-ups to 3.3V).
   - Connect ISO1540 Side 2 to ADS1115 $I^2C$ pins (with 4.7kΩ pull-ups to 3.3V Iso).
   - ADS1115 Analog Input Channels:
     - **Ch 0**: pH probe BNC signal amplifier output (0-4.0V).
     - **Ch 1**: Electrical Conductivity (EC) AC excitation driver board output.
     - **Ch 2**: Dissolved Oxygen (DO) galvanic amplifier output.
     - **Ch 3**: Hydrostatic pressure transducer (0.5-4.5V output).
   - Optical Turbidity (TS-300B): Out -> GPIO5 (direct ADC pin with 10kΩ voltage divider if 5V out).

5. **Wire Sensor Power-Gating MOSFET Switch**:
   - Connect GPIO34 to NPN transistor base (2N3904 with 1kΩ resistor).
   - NPN collector drives P-Channel MOSFET gate (AO3401A) to switch 5V power to the sensor rails.

6. **Firmware Flashing & Bench Test**:
   - Open PlatformIO / Arduino IDE. Select ESP32-S3 Dev Module.
   - Flash `stationary_node_firmware.cpp`.
   - Verify Serial Output: Inspect sensor raw voltages, median filtered readings, diagnostic flags, and `[SD SUCCESS] Data logged locally to MicroSD`.

---

## ⚡ Phase 2: Power System & Transient Testing

### Objective:
Wire the 12.8V 4S LiFePO4 battery pack, solar MPPT charger, primary 5V buck regulator, B0505S-1W isolated converter, and TPS7A20 precision LDO. Verify rail stability under simulated LTE transmission bursts using an oscilloscope.

```
                           PHASE 2 POWER CASCADE SCHEMATIC
                           
┌─────────────────┐
│ 15W PV Panel    │ (Vmp = 18.2V, Imp = 0.82A)
└────────┬────────┘
         │
┌────────▼────────────────────────────────────────────┐
│ Dedicated 4S LiFePO4 MPPT Solar Charge Controller   │
│ (14.6V Absorption / 13.8V Float Charge Profile)     │
└────────┬────────────────────────────────────────────┘
         │
┌────────▼────────────────────────────────────────────┐
│ 12.8V 6.0Ah LiFePO4 Battery Pack (76.8 Wh Nominal)   │
│ Integrated 4S BMS (Over-charge, Over-discharge, Temp)│
└────────┬────────────────────────────────────────────┘
         │ (12.8V Main Bus)
┌────────▼────────────────────────────────────────────┐
│ TPS5430 Primary 5.0V Buck Regulator (3.0A Rating)    │
│ + 470µF Polymer Decoupling Capacitor Bank           │
└────────┬────────────────────────────────────────────┘
         │
 ┌───────┴────────────────────────────────────────────┐
 │ SYSTEM 5.0V BUS                                    │
 └───────┬────────────────────────────────────────────┘
         │
┌────────▼─────────────────┐   ================ ISOLATION BOUNDARY ================
│ Mornsun B0505S-1W        │   (1500 VDC Power Isolation)
│ Isolated DC/DC (5V-5V)   │
└────────┬─────────────────┘   ====================================================
         │ (Unregulated 5V VCC_ISO_RAW)
┌────────▼─────────────────┐
│ TPS7A20 Low-Noise LDO    │
└────────┬─────────────────┘
         │ (Regulated 3.3V VCC_ISO_3V3 & GND_ISO)
         └─> ADS1115 ADC & Analog Front-End Op-Amps (21.0mA Load)
```

### Step-by-Step Power Assembly & Bench Testing:
1. **Battery Pack & BMS Inspection**:
   - Verify 4S LiFePO4 battery voltage (nominal 12.8V - 13.2V fully charged).
   - Ensure integrated 4S BMS includes 10A over-current and 10.0V low-voltage cut-off.

2. **Connect Dedicated 4S LiFePO4 Solar MPPT Charger**:
   - Connect 15W Solar Panel to Solar Input (+/-).
   - Connect Battery output to 12.8V LiFePO4 Battery. Verify charge absorption terminates at **14.6V** and float drops to **13.8V**.

3. **Wire Primary TPS5430 5V 3A Buck Regulator**:
   - Input: 12.8V Battery Bus; Output: Regulated 5.0V System Rail.
   - Solder a **$470\mu\text{F} / 10\text{V}$ low-ESR polymer capacitor** directly across the 5V output terminals.

4. **Wire Isolated Rail (B0505S-1W + TPS7A20 LDO)**:
   - Connect B0505S-1W input pins to Regulated System 5.0V & System GND.
   - Connect B0505S-1W output pins (`VCC_ISO_RAW`, `GND_ISO`) to TPS7A20 LDO input.
   - Output of TPS7A20 generates clean, ultra-low-noise **3.3V Isolated Analog Power (`VCC_ISO_3V3`)** for ADS1115 ADC and sensor AFEs.

5. **Oscilloscope Cellular Transient Verification Standard**:
   - Attach oscilloscope channel 1 to the System 5.0V Rail (AC coupling, 20mV/div).
   - Trigger a SIM7080G LTE transmission burst (or 1.5A pulsed electronic load for 577 µs).
   - **Acceptance Criteria**: Verify 5.0V rail voltage dip remains **$< 45\text{ mV}$**, preventing ESP32-S3 brownout reset.

---

## 🏗️ Phase 3: Mechanical Fabrication

### Objective:
Fabricate the catamaran pontoon hull, 2040 aluminium cross-frame, anti-rotation Delrin guide carriage, top/bottom mechanical hard stops, submerged stilling tube, non-metallic mesh guard, and sacrificial shear pin breakaway mechanism.

```
       SOLAR PANEL
    ┌───────────────┐
    │  15W PV Panel │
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

### Step-by-Step Mechanical Construction:
1. **Fabricate HDPE Pontoons**:
   - Cut 2x 110mm OD HDPE 100 pipes to 1200mm length.
   - Heat-fusion weld conical HDPE end caps onto both ends of both pipes.
   - Leak-test pontoons by submerging under water with 5 PSI internal air pressure (verify zero bubbles).

2. **Assemble Aluminium Cross-Frame**:
   - Cut 4x 2040 anodized aluminium profiles to 490mm beam width.
   - Bolt cross-profiles to HDPE pontoons using 316 SS U-bolts and rubber isolation pads (380mm center-to-center pontoon spacing).

3. **Machine Anti-Rotation Guide Carriage & Shear Pins**:
   - Machine central carriage block from Delrin (POM-H) with a 50.5mm central bore and 4x sealed 316 SS roller bearings.
   - Fit dual **6mm Delrin sacrificial shear pins** between carriage block and cross-frame bracket (shears at $>1.2\text{ kN}$ load during extreme floating log strikes).

4. **Install Mechanical Hard Stops on Guide Pole**:
   - Install 316L SS split-collar clamps with 15mm EPDM rubber bumpers at top and bottom travel limits of the 50mm OD 316L Stainless Steel guide pole.

5. **Build Submerged Stilling Tube & Non-Metallic Mesh Guard**:
   - Cut 90mm slotted PVC stilling tube (350mm submerged length). Drill 8x 8mm intake ports.
   - Mount non-metallic Polypropylene/Nylon 3mm mesh sleeve using a tool-less twist-lock bayonet mechanism. Zero copper/zinc metal parts!

6. **Assemble IP68 Enclosure & GORE-TEX Vent**:
   - Mount Polycarbonate NEMA 4X box onto top aluminum deck.
   - Install 4x PG9/PG11 nickel-plated brass cable glands with neoprene gaskets.
   - Install M12 GORE-TEX protective vent membrane for pressure/humidity equalization.

---

## 🌊 Phase 4: Laboratory Tank Integration & Buoyancy Verification

### Objective:
Assemble the complete system, place in a water testing tank/basin, and verify static buoyancy, theoretical draft, trim, carriage smoothness, sensor immersion, waterproofing, and 24-hour power draw.

### Step-by-Step Integration & Testing Protocol:
1. **Mass & Buoyancy Inspection**:
   - Weigh fully assembled station on precision digital scale. Confirm **Loaded Mass = $9.88\text{ kg} \pm 0.2\text{ kg}$**.

2. **Static Buoyancy & Draft Test**:
   - Place station into fresh water testing basin.
   - **Acceptance Criteria**: Measure pontoon waterline. Confirm **Theoretical Static Draft = $49.2\text{ mm} \pm 3.0\text{ mm}$ (44.7% submergence)**.
   - Verify deck freeboard ($212\text{ mm}$ total height above waterline) and level roll/pitch trim (< 1.0° tilt).

3. **Guide Carriage Vertical Sliding Clearance Test**:
   - Slide carriage along 316L guide pole over full 3.5m travel.
   - Verify smooth vertical sliding with zero mechanical binding, lateral oscillation, or rotation around pole.

4. **Sensor Immersion & Waterproofing Check**:
   - Confirm all submerged probes (pH, Turbidity, Temp, EC, DO, Hydrostatic Transducer) are submerged 150-300mm below waterline inside stilling tube.
   - Inspect IP68 enclosure internal moisture indicator after 24 hours of floatation. Confirm zero moisture ingress.

5. **24-Hour Continuous Power Draw Verification**:
   - Run station for 24 hours on 15-minute sampling duty cycle.
   - Confirm total daily energy consumption $= 1.09\text{ Wh/day} \pm 0.05\text{ Wh}$.

---

## 🚀 Phase 5: Field Deployment & River Commissioning

### Objective:
Deploy the validated station at the target riverbank, bridge pier, or submerged pole site and perform initial sensor calibration and telemetry cloud setup.

### Step-by-Step Field Commissioning Protocol:
1. **Guide Pole Installation**:
   - Secure 50mm OD 316L guide pole vertically to bridge pier bracket or riverbed auger anchor. Check vertical alignment with spirit level.

2. **Mount Station & Hard Stops**:
   - Slide anti-rotation carriage onto guide pole.
   - Lock top and bottom 316L SS hard stop clamps with rubber bumpers at $\pm 1.75\text{ m}$ extreme water level limits.

3. **Attach Debris Guard**:
   - Twist-lock the non-metallic Polypropylene mesh guard around the stilling tube.

4. **Perform Multi-Point Sensor Calibration**:
   - **pH**: 3-point calibration using standard buffer solutions (pH 4.01, 7.00, 10.01).
   - **EC**: 2-point calibration in 1413 µS/cm and 12.88 mS/cm standards.
   - **DO**: 100% air-saturation calibration in humid air.
   - **Hydrostatic Depth**: Zero-datum elevation calibration ($Z_{surface} = Z_{sensor} + h_{water}$).

5. **Telemetry & Dashboard Online Verification**:
   - Power on station, verify LoRaWAN / LTE-M cloud data packet transmission, MicroSD log writing, and real-time dashboard display at `05_Dashboard/index.html`.
