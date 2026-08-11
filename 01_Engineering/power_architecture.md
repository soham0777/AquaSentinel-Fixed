# Power Architecture & Autonomy Math: AquaSentinel-Fixed

## 1. Power System Topology

```
┌──────────────────┐
│ 15W PV Panel     │ (Vmp = 18.2V, Imp = 0.82A)
└────────┬─────────┘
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

---

## 2. Modelled Autonomy Math

1. **Nominal Battery Energy ($E_{nom}$)**: $76.80\text{ Wh} = 76,800\text{ mWh}$.
2. **Usable SOC Window ($\eta_{SOC} = 85\%$)**: $65.28\text{ Wh}$.
3. **Synchronous Buck Efficiency ($\eta_{reg} = 92\%$)**: $60.06\text{ Wh}$.
4. **Cold Temp ($5^\circ\text{C}$) & Battery Aging Derating ($\eta = 85\%$)**: $\mathbf{51.05\text{ Wh} = 51,050\text{ mWh}}$ effective usable energy.
5. **Daily Energy Consumption ($E_{daily}$)**: $96\text{ cycles/day} \times 11.359\text{ mWh/cycle} = \mathbf{1.0905\text{ Wh/day}}$.
6. **Modelled Autonomy**:
   $$\text{Modelled Worst-Case Autonomy} = \frac{51,050\text{ mWh}}{1,090.5\text{ mWh/day}} = \mathbf{46.8\text{ Days (Pending Verification)}}$$

---

## 3. Peak Current & Transient Protection Standard

- **Peak Load**: 5.0V System Bus peak load = **1.65 A peak load** ($8.25\text{ W}$, during SIM7080G LTE transmission slot).
- **Capacitance & Verification**: A $470\mu\text{F} / 10\text{V}$ polymer capacitor supports 5.0V rail during cellular bursts; rail voltage deviation shall be oscilloscope-verified during bench testing.
