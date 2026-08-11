# Verification & Test Protocol: AquaSentinel-Fixed V1

This document specifies the step-by-step bench, laboratory, and field verification test procedures for the **AquaSentinel-Fixed V1** station across the 5 construction phases.

---

## Phase 1: Electronics & Sensor Acquisition Bench Test
- **Test 1.1 (Sensor Reading & Median Filter)**: Connect all 6 sensors to breadboard. Run 50 cycles. Verify zero `NaN` outputs and clean median filtering.
- **Test 1.2 (MicroSD Log Buffer)**: Verify CSV header and row logging to MicroSD card (`telemetry_log.csv`). Simulate 100 deep-sleep wakes. Confirm zero corrupted lines.
- **Test 1.3 (Power Gating Leakage)**: Measure sensor rail current during deep sleep. Confirm current $< 1.0\mu\text{A}$.

---

## Phase 2: Power System & Oscilloscope Transient Test
- **Test 2.1 (4S LiFePO4 Charge Termination)**: Verify MPPT charger absorption cutoff at 14.6V and float drop to 13.8V.
- **Test 2.2 (Oscilloscope Cellular Dip Test)**: Trigger 1.5A cellular pulse. Measure 5V rail droop on oscilloscope. Confirm droop $< 45\text{ mV}$.
- **Test 2.3 (B0505S-1W + TPS7A20 LDO Noise Test)**: Measure isolated 3.3V rail noise with oscilloscope (AC coupling). Confirm peak-to-peak noise $< 15\text{ mVp-p}$.

---

## Phase 3: Mechanical Construction Inspection
- **Test 3.1 (Pontoon Fusion Pressure Test)**: Submerge HDPE pontoons with 5 PSI internal air. Confirm zero bubbles over 30 minutes.
- **Test 3.2 (Carriage Sliding Clearance)**: Slide carriage along 50mm OD 316L pole over 3.5m travel. Confirm smooth sliding with zero binding.
- **Test 3.3 (Shear Pin Breakaway Test)**: Apply calibrated load to carriage. Confirm 6mm Delrin shear pins break cleanly at $> 1.2\text{ kN}$ force.

---

## Phase 4: Laboratory Tank & Buoyancy Test
- **Test 4.1 (Static Draft Verification)**: Place assembled station into freshwater tank. Measure waterline. Confirm **Static Draft = $49.2\text{ mm} \pm 3.0\text{ mm}$ ($44.7\%$ submergence)**.
- **Test 4.2 (24-Hour Continuous Autonomy Log)**: Run station for 24 hours in tank. Confirm daily energy draw $= 1.09\text{ Wh/day} \pm 0.05\text{ Wh}$.

---

## Phase 5: Field Commissioning Protocol
- **Test 5.1 (Multi-Point Calibration)**: 3-point pH calibration (4.01, 7.00, 10.01), 2-point EC calibration, 100% DO air saturation.
- **Test 5.2 (Cloud Telemetry & Web Dashboard)**: Verify real-time packet streaming to web dashboard at `05_Dashboard/index.html`.
