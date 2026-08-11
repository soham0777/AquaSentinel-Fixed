# Mechanical Design & Anchoring Specification: AquaSentinel-Fixed

## 1. System Overview & Structural Principles
AquaSentinel-Fixed is a non-propelled, buoyant water-quality monitoring station designed for long-term deployment in surface waters.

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

---

## 2. Structural Specifications

### 2.1 Buoyant Hull & Geometric Draft Math
- **Pontoons**: 2x HDPE 100 pipes (110 mm OD, 4.2 mm wall thickness, length $L = 1200\text{ mm}$, outer radius $R = 55\text{ mm}$).
- **Maximum Pontoon Volume**: $V_{max} = 2 \times \pi \times (0.055)^2 \times 1.2 = \mathbf{22.81\text{ Liters}}$.
- **Loaded System Mass ($M = 9.88\text{ kg}$)**: Required submerged volume $V_{sub} = 9.88\text{ L}$.
- **Submerged Circular Segment Math**:
  $$\text{Theoretical Static Draft } d \approx \mathbf{49.2\text{ mm (44.7\% pontoon outer diameter submergence)}}$$
- **Reserve Displacement**: $22.81\text{ L} - 9.88\text{ L} = \mathbf{12.93\text{ Liters}}$. Gross Ratio: $\mathbf{2.31\times}$. Net Reserve Margin: $\mathbf{130.9\%}$.

### 2.2 Anti-Rotation Carriage, Hard Stops & Shear Pins
- **Guide Pole**: 316L Stainless Steel tube (50 mm OD, 3 mm wall thickness).
- **Mechanical Hard Stops**: Top and bottom 316L SS split collar clamps with 15mm EPDM rubber bumpers at $\pm 1.75\text{ m}$.
- **Sacrificial Shear Release**: Dual 6mm Delrin shear pins that shear at $> 1.2\text{ kN}$ load during extreme floating log strikes, decoupling the buoy to protect the primary pole and foundation.

### 2.3 Guide-Pole Hydrodynamic Stress Math
- **Design River Velocity**: $v = 2.0\text{ m/s}$. Hydrodynamic Drag Force: $F_D = 170.0\text{ N}$ ($17.3\text{ kgf}$).
- **Cantilever Bending Moment at Base ($L_{pole} = 1.75\text{ m}$)**: $M_{max} = 297.5\text{ N}\cdot\text{m}$.
- **Bending Stress on 50mm OD 316L SS Pole**: $\sigma_{max} = \mathbf{60.7\text{ MPa}}$.
- **Safety Factor**: $\mathbf{SF = 4.78\times}$ against 316L yield strength ($\sigma_y = 290\text{ MPa}$).

### 2.4 Submerged Vented Gauge Hydrostatic Transducer
- **Transducer Type**: Submerged 316L SS piezoresistive pressure transducer (0.5-4.5V output, 0-5m depth range).
- **Atmospheric Compensation**: Internal atmospheric reference vent tube inside cable, eliminating barometric pressure changes.

### 2.5 Enclosure Sealing Specification
- **Rating**: Polycarbonate NEMA 4X / IP68 box rated for continuous submersion at 1.0m for 24h.
- **Cable Glands**: 4x PG9 / PG11 nickel-plated brass cable glands.
- **Vent**: M12 GORE-TEX protective vent membrane.
