# Production Acceptance Checklist: AquaSentinel-Fixed V1

Use this checklist to record sign-off for each phase before proceeding to the next.

---

## Phase 1 Sign-Off: Electronics Bench Prototype
- [ ] ESP32-S3 boots cleanly and initializes RTC sleep timer
- [ ] DS18B20 1-Wire temperature sensor reads accurate °C values
- [ ] pH probe BNC signal conditioner responds linearly to buffer solutions
- [ ] Optical Turbidity (TS-300B) voltage output changes with clarity
- [ ] EC probe AC excitation bridge outputs clean analog voltage
- [ ] Galvanic DO probe outputs micro-amp signal proportional to oxygen
- [ ] Vented gauge hydrostatic transducer reads 0.5V - 4.5V output
- [ ] MicroSD card initializes and appends CSV rows to `telemetry_log.csv`
- [ ] MOSFET power gating turns off sensor rails during deep sleep

---

## Phase 2 Sign-Off: Power System & Oscilloscope Test
- [ ] 12.8V 4S LiFePO4 battery pack charges up to 14.6V and floats at 13.8V
- [ ] TPS5430 buck regulator outputs stable 5.0V System Rail
- [ ] Oscilloscope verification confirms 5V rail voltage dip $< 45\text{ mV}$ during LTE transmission
- [ ] Mornsun B0505S-1W isolated 5V output operates cleanly under 21.0mA isolated load
- [ ] TPS7A20 precision LDO generates low-noise 3.3V Isolated Reference Rail (`VCC_ISO_3V3`)

---

## Phase 3 Sign-Off: Mechanical Fabrication
- [ ] HDPE pontoons (110mm OD × 1.2m) pass 5 PSI leak test
- [ ] 2040 aluminium cross-frame is square and rigidly bolted (380mm pontoon spacing)
- [ ] Delrin anti-rotation carriage slides smoothly along 50mm OD 316L SS guide pole
- [ ] Top and bottom 316L SS mechanical hard stop clamps locked at $\pm 1.75\text{ m}$
- [ ] Sacrificial 6mm Delrin shear pins installed on carriage bracket
- [ ] Non-metallic polypropylene 3mm mesh guard bayonet twist-lock works tool-lessly
- [ ] Polycarbonate NEMA 4X / IP68 enclosure mounted with GORE-TEX vent membrane

---

## Phase 4 Sign-Off: Laboratory Tank Integration
- [ ] Loaded system mass confirmed at $9.88\text{ kg} \pm 0.2\text{ kg}$
- [ ] Static draft confirmed at **$49.2\text{ mm} \pm 3.0\text{ mm}$ (44.7% submergence)** in freshwater
- [ ] Total deck freeboard confirmed at $212\text{ mm}$
- [ ] Pitch and roll static trim $< 1.0^\circ$
- [ ] 24-hour continuous power draw confirmed at $1.09\text{ Wh/day} \pm 0.05\text{ Wh}$

---

## Phase 5 Sign-Off: Field River Commissioning
- [ ] 316L guide pole anchored vertically to riverbed/pier
- [ ] Field calibration performed for pH, EC, DO, and hydrostatic depth zero-datum
- [ ] MicroSD logging and cloud telemetry streaming verified online
- [ ] Real-time web dashboard displaying live telemetry and digital twin at `05_Dashboard/index.html`
