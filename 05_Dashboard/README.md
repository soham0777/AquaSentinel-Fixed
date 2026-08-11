# AquaSentinel-Fixed V1: Web Dashboard & Digital Twin UI

## Overview
The `05_Dashboard` directory contains the complete production-frozen HTML5, CSS3, and JavaScript web application for the **AquaSentinel-Fixed V1** station.

---

## Files
- **`index.html`**: Main single-page application structure featuring the interactive SVG digital twin diagram, telemetry grid, sensor health matrix, NSF-WQI score breakdown, SD log viewer, and power/stress calculator.
- **`style.css`**: Modern glassmorphism dark theme styling with responsive grid layouts, glowing status indicators, and custom typography.
- **`app.js`**: Application logic handling tab navigation, SVG component inspector hover tooltips, Chart.js multi-parameter trend graphs, simulated cycle generation, SD card log table population, and derated power math calculations.

---

## How to Run locally
1. Open `05_Dashboard/index.html` directly in any modern web browser (Chrome, Firefox, Edge, Safari). No build step required!
2. Click **"Simulate Cycle"** in the top right to generate a simulated 15-minute sensor reading cycle and observe live chart updates, SD log additions, and WQI score calculations.
