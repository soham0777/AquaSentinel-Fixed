# Mechanical Design & Anchoring Specification: AquaSentinel-Fixed

## 1. System Overview & Structural Principles
AquaSentinel-Fixed is a non-propelled, buoyant water-quality monitoring station designed for long-term deployment in surface waters. The mechanical design prioritizes hydrodynamic stability, vertical displacement tracking, anti-rotation guidance, passive biofouling resistance, and field maintenance.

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

## 2. Structural Specifications & Sealing Standards

### 2.1 Buoyant Hull & Geometric Draft Calculation
- **Material**: Heavy-duty UV-stabilized High-Density Polyethylene (HDPE 100) pipes (110 mm outer diameter, 4.2 mm wall thickness, length $L = 1200\text{ mm}$, outer radius $R = 55\text{ mm}$).
- **Maximum Pontoon Volume**:
  $$V_{max} = 2 \times \pi \times (0.055\text{ m})^2 \times 1.2\text{ m} = \mathbf{22.81\text{ Liters (22.81 kgf max displacement)}}$$
- **Submerged Circular Segment Geometry**:
  For loaded system mass $M = 9.88\text{ kg} \implies$ required submerged volume $V_{sub} = 9.88\text{ Liters} = 9,880,000\text{ mm}^3$.
  Required submerged area per pontoon $A(d) = \frac{9,880,000}{2 \times 1200} = 4,116.7\text{ mm}^2$.
  Solving $A(d) = R^2 \arccos\left(\frac{R-d}{R}\right) - (R-d)\sqrt{2Rd - d^2}$ for $R = 55\text{ mm}$ yields:
  $$\text{Theoretical Static Draft } d \approx \mathbf{49.2\text{ mm (44.7\% pontoon outer diameter submergence)}}$$
  *(Explicitly subject to final equipment load distribution, pontoon wall thickness, trim, and field measurement)*.
- **Reserve Displacement**: $22.81\text{ L} - 9.88\text{ L} = \mathbf{12.93\text{ Liters}}$.
- **Gross Displacement Ratio**: $\frac{22.81\text{ L}}{9.88\text{ L}} = \mathbf{2.31\times}$. Net Reserve Margin: $\mathbf{130.9\%}$.

### 2.2 Anti-Rotation Carriage, Hard Stops & Shear Protection
- **Guide Pole**: 316L Stainless Steel tube (50 mm outer diameter, 3 mm wall thickness, inner diameter 44 mm) mounted vertically.
- **Mechanical Hard Stops**: Top and bottom 316L SS split collar clamps with 15mm thick EPDM rubber shock bumpers installed at extreme travel limits ($\pm 1.75\text{ m}$).
- **Sacrificial Shear Release Mechanism**: Dual 6mm Delrin shear pins fitted between the guide carriage and main cross-frame bracket. In extreme flood events where heavy floating tree trunks strike the platform, the Delrin pins shear at $> 1.2\text{ kN}$ load, decoupling the float from the pole to protect the primary 316L guide pole and riverbed foundation.

### 2.3 Guide-Pole Hydrodynamic Stress & Bending Math
- **Design River Flow Velocity**: $v = 2.0\text{ m/s}$ ($3.88\text{ knots}$). Water Density: $\rho = 1000\text{ kg/m}^3$.
- **Hydrodynamic Drag Force ($F_D$)**:
  Submerged frontal area $A_{front} = 0.085\text{ m}^2$, Drag Coefficient $C_D = 1.0$:
  $$F_D = \frac{1}{2}\rho C_D A v^2 = \frac{1}{2} \times 1000 \times 1.0 \times 0.085 \times (2.0)^2 = \mathbf{170.0\text{ N (17.3 kgf)}}$$
- **Cantilever Bending Moment at Base ($L_{pole} = 1.75\text{ m}$)**:
  $$M_{max} = 170.0\text{ N} \times 1.75\text{ m} = \mathbf{297.5\text{ N}\cdot\text{m} = 297,500\text{ N}\cdot\text{mm}}$$
- **Bending Stress ($\sigma_{max}$)**:
  Moment of Inertia $I = \frac{\pi}{64}(50^4 - 44^4) = 122,570\text{ mm}^4$:
  $$\sigma_{max} = \frac{M y}{I} = \frac{297,500\text{ N}\cdot\text{mm} \times 25\text{ mm}}{122,570\text{ mm}^4} = \mathbf{60.7\text{ MPa}}$$
- **Safety Factor ($SF$)**:
  316L SS Yield Strength $\sigma_y = 290\text{ MPa} \implies \mathbf{SF = \frac{290}{60.7} = 4.78\times}$ against permanent bending deformation!
- **Carriage Roller Bearing Load**: $170\text{ N} / 4 = 42.5\text{ N}$ per bearing (well below 450N radial rating).

### 2.4 Submerged Vented Gauge Hydrostatic Transducer
- **Transducer Type**: Submerged 316L SS piezoresistive pressure transducer (0.5-4.5V output, 0-5m depth range).
- **Atmospheric Compensation**: Features an internal atmospheric reference vent tube integrated inside the 10m waterproof cable, terminated inside the IP68 enclosure via the GORE-TEX vent membrane. This inherently cancels barometric pressure changes.

### 2.5 Electronics Enclosure Sealing Specification
- **Rating**: Polycarbonate NEMA 4X / IP68 sealed box with clear UV-resistant lid.
- **Immersion Specification**: Rated for continuous submersion at 1.0 meter depth for 24 hours (ISO 20653 / IEC 60529 IP68 test standard).
- **Cable Glands**: 4x PG9 / PG11 nickel-plated brass cable glands with neoprene compression gaskets.
- **Pressure Equalization**: Integrated hydrophobic GORE-TEX protective vent membrane.
