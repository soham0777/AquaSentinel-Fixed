// AquaSentinel-Fixed Dashboard Application Logic (Production Engineering Frozen V1)
document.addEventListener('DOMContentLoaded', () => {
    // 1. Navigation Tab Switching Logic
    const navItems = document.querySelectorAll('.nav-item');
    const tabPanes = document.querySelectorAll('.tab-pane');
    const tabTitle = document.getElementById('tab-title');

    const titleMap = {
        'twin': 'Station Digital Twin & Theoretical Draft (49.2mm)',
        'telemetry': 'Real-Time Telemetry & Vented Hydrostatic Level',
        'health': 'Sensor Diagnostic Matrix & Biofouling Score',
        'wqi': 'Water Quality Index (NSF-WQI) Analysis',
        'sdlogs': 'Local MicroSD Data Log Buffer',
        'config': 'Modelled Autonomy & Hydrodynamic Pole Stress'
    };

    navItems.forEach(item => {
        item.addEventListener('click', (e) => {
            e.preventDefault();
            const tabKey = item.getAttribute('data-tab');

            navItems.forEach(n => n.classList.remove('active'));
            tabPanes.forEach(p => p.classList.remove('active'));

            item.classList.add('active');
            document.getElementById(`pane-${tabKey}`).classList.add('active');
            if (titleMap[tabKey]) tabTitle.textContent = titleMap[tabKey];
        });
    });

    // 2. Interactive SVG Component Inspector
    const interactiveParts = document.querySelectorAll('.interactive-part');
    const inspectorTitle = document.getElementById('inspector-title');
    const inspectorDesc = document.getElementById('inspector-desc');

    interactiveParts.forEach(part => {
        part.addEventListener('mouseenter', () => {
            const name = part.getAttribute('data-name');
            const desc = part.getAttribute('data-desc');
            if (inspectorTitle) inspectorTitle.textContent = name;
            if (inspectorDesc) inspectorDesc.textContent = desc;
        });
    });

    // 3. Initialize Chart.js Telemetry Graphs
    const elPhDo = document.getElementById('chart-ph-do');
    const elTurbEc = document.getElementById('chart-turb-ec');
    
    if (!elPhDo || !elTurbEc) return;
    
    const ctxPhDo = elPhDo.getContext('2d');
    const ctxTurbEc = elTurbEc.getContext('2d');

    const timestamps = ['10:00', '10:15', '10:30', '10:45', '11:00', '11:15', '11:30', '11:45', '12:00'];
    const phData = [7.21, 7.24, 7.22, 7.26, 7.25, 7.28, 7.24, 7.23, 7.24];
    const doData = [8.10, 7.95, 7.88, 7.92, 7.84, 7.80, 7.82, 7.85, 7.82];

    const turbData = [12.1, 14.5, 18.2, 16.4, 15.1, 13.8, 14.2, 14.0, 14.2];
    const ecData = [410, 412, 415, 414, 416, 418, 417, 419, 418];

    const chartPhDo = new Chart(ctxPhDo, {
        type: 'line',
        data: {
            labels: timestamps,
            datasets: [
                {
                    label: 'pH Level',
                    data: phData,
                    borderColor: '#38bdf8',
                    backgroundColor: 'rgba(56, 189, 248, 0.1)',
                    tension: 0.4,
                    fill: true,
                    yAxisID: 'y'
                },
                {
                    label: 'Dissolved Oxygen (mg/L)',
                    data: doData,
                    borderColor: '#10b981',
                    backgroundColor: 'rgba(16, 185, 129, 0.1)',
                    tension: 0.4,
                    fill: true,
                    yAxisID: 'y1'
                }
            ]
        },
        options: {
            responsive: true,
            maintainAspectRatio: false,
            scales: {
                x: { grid: { color: 'rgba(255, 255, 255, 0.05)' }, ticks: { color: '#94a3b8' } },
                y: { type: 'linear', position: 'left', min: 6.0, max: 8.5, ticks: { color: '#38bdf8' } },
                y1: { type: 'linear', position: 'right', min: 4.0, max: 10.0, ticks: { color: '#10b981' } }
            },
            plugins: { legend: { labels: { color: '#f8fafc' } } }
        }
    });

    const chartTurbEc = new Chart(ctxTurbEc, {
        type: 'line',
        data: {
            labels: timestamps,
            datasets: [
                {
                    label: 'Turbidity (NTU)',
                    data: turbData,
                    borderColor: '#f59e0b',
                    backgroundColor: 'rgba(245, 158, 11, 0.1)',
                    tension: 0.4,
                    yAxisID: 'y'
                },
                {
                    label: 'Conductivity (µS/cm)',
                    data: ecData,
                    borderColor: '#a855f7',
                    backgroundColor: 'rgba(168, 85, 247, 0.1)',
                    tension: 0.4,
                    yAxisID: 'y1'
                }
            ]
        },
        options: {
            responsive: true,
            maintainAspectRatio: false,
            scales: {
                x: { grid: { color: 'rgba(255, 255, 255, 0.05)' }, ticks: { color: '#94a3b8' } },
                y: { type: 'linear', position: 'left', min: 0, max: 50, ticks: { color: '#f59e0b' } },
                y1: { type: 'linear', position: 'right', min: 300, max: 600, ticks: { color: '#a855f7' } }
            },
            plugins: { legend: { labels: { color: '#f8fafc' } } }
        }
    });

    // 4. Populate MicroSD Logs Simulation
    const sdLogBody = document.getElementById('sd-log-body');
    const mockLogs = [
        { time: '2026-08-11 12:00:00', boot: 48, temp: 24.8, ph: 7.24, turb: 14.2, ec: 418, do: 7.82, level: 1.42, bat: 13.10, bio: 14.5 },
        { time: '2026-08-11 11:45:00', boot: 47, temp: 24.6, ph: 7.23, turb: 14.0, ec: 419, do: 7.85, level: 1.40, bat: 13.08, bio: 14.2 },
        { time: '2026-08-11 11:30:00', boot: 46, temp: 24.5, ph: 7.24, turb: 14.2, ec: 417, do: 7.82, level: 1.38, bat: 13.05, bio: 14.0 },
        { time: '2026-08-11 11:15:00', boot: 45, temp: 24.3, ph: 7.28, turb: 13.8, ec: 418, do: 7.80, level: 1.35, bat: 13.02, bio: 13.8 },
        { time: '2026-08-11 11:00:00', boot: 44, temp: 24.1, ph: 7.25, turb: 15.1, ec: 416, do: 7.84, level: 1.32, bat: 12.98, bio: 13.5 }
    ];

    function renderSDLogs() {
        sdLogBody.innerHTML = mockLogs.map(row => `
            <tr>
                <td><code>${row.time}</code></td>
                <td>#${row.boot}</td>
                <td>${row.temp}</td>
                <td>${row.ph}</td>
                <td>${row.turb}</td>
                <td>${row.ec}</td>
                <td>${row.do}</td>
                <td>${row.level} m</td>
                <td>${row.bat} V</td>
                <td><span class="badge" style="color:#10b981; border:1px solid #10b981;">${row.bio}%</span></td>
            </tr>
        `).join('');
    }
    renderSDLogs();

    // 5. Interactive Power Derating Calculator
    const cfgBattery = document.getElementById('cfg-battery');
    const cfgSoc = document.getElementById('cfg-soc');
    const cfgEff = document.getElementById('cfg-eff');
    const cfgTempDerate = document.getElementById('cfg-temp-derate');

    const calcEffEnergy = document.getElementById('calc-eff-energy');
    const calcAutonomy = document.getElementById('calc-autonomy');

    function updateDeratingMath() {
        const nomWh = parseFloat(cfgBattery.value) || 76.8;
        const socPct = (parseFloat(cfgSoc.value) || 85) / 100.0;
        const effPct = (parseFloat(cfgEff.value) || 92) / 100.0;
        const deratePct = (parseFloat(cfgTempDerate.value) || 85) / 100.0;

        const effectiveWh = nomWh * socPct * effPct * deratePct;
        const dailyWh = 1.0905;

        const autonomyDays = effectiveWh / dailyWh;

        calcEffEnergy.textContent = `${effectiveWh.toFixed(2)} Wh`;
        calcAutonomy.textContent = `${autonomyDays.toFixed(1)} Days (Modelled Worst-Case)`;
    }

    cfgBattery.addEventListener('input', updateDeratingMath);
    cfgSoc.addEventListener('input', updateDeratingMath);
    cfgEff.addEventListener('input', updateDeratingMath);
    cfgTempDerate.addEventListener('input', updateDeratingMath);
    updateDeratingMath();

    // 6. Simulate Cycle Button Handler
    const btnSimulate = document.getElementById('btn-simulate');
    btnSimulate.addEventListener('click', () => {
        const newTemp = (24.0 + Math.random() * 1.5).toFixed(1);
        const newPh = (7.20 + Math.random() * 0.15).toFixed(2);
        const newTurb = (12.0 + Math.random() * 5.0).toFixed(1);
        const newDo = (7.6 + Math.random() * 0.5).toFixed(2);
        const newEc = Math.floor(410 + Math.random() * 15);
        const newLevel = (1.30 + Math.random() * 0.20).toFixed(2);

        document.getElementById('val-ph').textContent = newPh;
        document.getElementById('val-turb').textContent = newTurb;
        document.getElementById('val-temp').textContent = newTemp;
        document.getElementById('val-do').textContent = newDo;
        document.getElementById('val-ec').textContent = newEc;
        document.getElementById('val-level').textContent = newLevel;

        const now = new Date();
        const timeStr = `${now.getHours()}:${now.getMinutes() < 10 ? '0' : ''}${now.getMinutes()}`;
        
        chartPhDo.data.labels.shift();
        chartPhDo.data.labels.push(timeStr);
        chartPhDo.data.datasets[0].data.shift();
        chartPhDo.data.datasets[0].data.push(parseFloat(newPh));
        chartPhDo.data.datasets[1].data.shift();
        chartPhDo.data.datasets[1].data.push(parseFloat(newDo));
        chartPhDo.update();

        chartTurbEc.data.labels.shift();
        chartTurbEc.data.labels.push(timeStr);
        chartTurbEc.data.datasets[0].data.shift();
        chartTurbEc.data.datasets[0].data.push(parseFloat(newTurb));
        chartTurbEc.data.datasets[1].data.shift();
        chartTurbEc.data.datasets[1].data.push(parseFloat(newEc));
        chartTurbEc.update();

        mockLogs.unshift({
            time: `2026-08-11 ${timeStr}:00`,
            boot: mockLogs[0].boot + 1,
            temp: newTemp,
            ph: newPh,
            turb: newTurb,
            ec: newEc,
            do: newDo,
            level: newLevel,
            bat: '13.10',
            bio: (14.0 + Math.random() * 2.0).toFixed(1)
        });
        if (mockLogs.length > 8) mockLogs.pop();
        renderSDLogs();
    });
});
