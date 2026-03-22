#pragma once

const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Rover UI V2</title>
    <style>
        :root {
            --bg: #0f172a; --surface: #1e293b; --surface-hover: #334155;
            --primary: #3b82f6; --primary-hover: #2563eb; --accent: #8b5cf6;
            --text-main: #f8fafc; --text-muted: #94a3b8; --border: #334155;
            --danger: #ef4444; --success: #10b981; --warning: #f59e0b;
            --radius: 12px; --font: 'Inter', system-ui, sans-serif;
        }
        body { margin: 0; padding: 0; background: var(--bg); color: var(--text-main); font-family: var(--font); -webkit-font-smoothing: antialiased; }
        .container { max-width: 900px; margin: 40px auto; padding: 0 20px; }
        h1 { font-size: 2.2rem; background: linear-gradient(135deg, #60a5fa, #3b82f6); -webkit-background-clip: text; -webkit-text-fill-color: transparent; margin-bottom: 5px; text-align: center; }
        .subtitle { color: var(--text-muted); text-align: center; margin-bottom: 30px; }
        
        .tabs { display: flex; gap: 8px; border-bottom: 1px solid var(--border); margin-bottom: 24px; padding-bottom: 8px; overflow-x: auto; }
        .tab { background: transparent; color: var(--text-muted); border: none; padding: 10px 20px; font-size: 1rem; font-weight: 600; cursor: pointer; border-radius: 8px; transition: all 0.2s; white-space: nowrap; }
        .tab:hover { background: var(--surface); color: var(--text-main); }
        .tab.active { background: var(--primary); color: white; }
        
        .tab-content { display: none; animation: fadeIn 0.3s; }
        .tab-content.active { display: block; }
        @keyframes fadeIn { from { opacity: 0; transform: translateY(5px); } to { opacity: 1; transform: translateY(0); } }
        
        .card { background: var(--surface); border: 1px solid var(--border); border-radius: var(--radius); padding: 20px; margin-bottom: 16px; }
        .grid-2 { display: grid; grid-template-columns: repeat(auto-fit, minmax(300px, 1fr)); gap: 16px; }
        .grid-16 { display: grid; grid-template-columns: repeat(auto-fit, minmax(150px, 1fr)); gap: 12px; }
        
        .ch-row { display: flex; align-items: center; gap: 16px; padding: 12px 0; border-bottom: 1px solid var(--border); }
        .ch-row:last-child { border-bottom: none; }
        .ch-label { width: 80px; font-weight: 600; color: var(--text-muted); }
        .ch-val { width: 60px; font-family: monospace; font-size: 1.1rem; color: var(--primary); font-weight: bold; text-align: right; }
        
        .progress-bg { flex: 1; background: var(--bg); height: 12px; border-radius: 6px; position: relative; border: 1px solid var(--border); overflow: hidden; }
        .progress-bar { height: 100%; background: linear-gradient(90deg, #3b82f6, #60a5fa); width: 0%; transition: width 0.1s linear; border-radius: 6px; }
        
        .input-group { display: flex; flex-direction: column; gap: 6px; flex: 1; }
        label { font-size: 0.85rem; color: var(--text-muted); font-weight: 500; }
        input[type="number"], select { background: var(--bg); border: 1px solid var(--border); color: var(--text-main); padding: 10px; border-radius: 8px; font-family: monospace; font-size: 1rem; width: 100%; box-sizing: border-box; }
        input[type="number"]:focus, select:focus { outline: none; border-color: var(--primary); }
        
        .checkbox-wrapper { display: flex; align-items: center; gap: 10px; cursor: pointer; margin-top: 10px; }
        .checkbox-wrapper input { width: 18px; height: 18px; accent-color: var(--primary); }
        
        .action-bar { display: flex; justify-content: flex-end; gap: 12px; padding: 20px; background: var(--surface); border: 1px solid var(--border); border-radius: var(--radius); margin-top: 30px; }
        button { padding: 12px 24px; border: none; border-radius: 8px; font-weight: 600; font-size: 1rem; cursor: pointer; transition: 0.2s; }
        .btn-primary { background: var(--primary); color: white; }
        .btn-primary:hover { background: var(--primary-hover); transform: translateY(-1px); }
        .btn-danger { background: transparent; color: var(--danger); border: 1px solid var(--danger); }
        .btn-danger:hover { background: rgba(239, 68, 68, 0.1); }
        .btn-success { background: var(--success); color: white; }
        .btn-success:hover { background: #059669; }
        .btn-warning { background: var(--warning); color: white; }
        .btn-warning:hover { background: #d97706; }
        
        /* Calibration specific styles */
        .calib-header { display: flex; flex-direction: column; align-items: center; gap: 16px; text-align: center; padding: 30px; background: var(--surface); border: 2px dashed var(--border); border-radius: var(--radius); margin-bottom: 24px; }
        .calib-status { font-size: 1.2rem; font-weight: 600; color: var(--warning); margin: 10px 0; }
        .calib-box { background: var(--bg); padding: 12px; border-radius: 8px; border: 1px solid var(--border); display: flex; flex-direction: column; gap: 8px; }
        .calib-ch-head { font-weight: bold; color: var(--primary); display: flex; justify-content: space-between; }
        .calib-vals { display: flex; justify-content: space-between; font-family: monospace; font-size: 0.9rem; color: var(--text-muted); }
        .calib-live { font-size: 1.4rem; font-weight: bold; color: var(--text-main); text-align: center; margin: 4px 0; font-family: monospace; }
        
        .about-text { line-height: 1.6; color: var(--text-muted); }
        .about-val { color: var(--text-main); font-weight: 600; }
        
        #toast { position: fixed; bottom: -60px; left: 50%; transform: translateX(-50%); background: var(--success); color: white; padding: 12px 24px; border-radius: 8px; font-weight: 600; transition: bottom 0.3s; z-index: 100; box-shadow: 0 4px 12px rgba(0,0,0,0.2); }
        #toast.show { bottom: 30px; }
        #toast.error { background: var(--danger); }
        .hidden { display: none !important; }
    </style>
</head>
<body>
    <div class="container">
        <h1>Skid Steer Web UI</h1>
        <p class="subtitle">Advanced 16-Channel SBUS Calibration System</p>
        
        <div class="tabs">
            <button class="tab active" onclick="openTab(event, 'tab-monitor')">Monitor</button>
            <button class="tab" onclick="openTab(event, 'tab-calibration')">Calibration</button>
            <button class="tab" onclick="openTab(event, 'tab-motor')">Motor Config</button>
            <button class="tab" onclick="openTab(event, 'tab-about')">About</button>
        </div>
        
        <!-- Tab 1: Monitor -->
        <div id="tab-monitor" class="tab-content active">
            <div class="card" id="monitor-list">
                <!-- Injected via JS -->
            </div>
        </div>
        
        <!-- Tab 2: Interactive Calibration -->
        <div id="tab-calibration" class="tab-content">
            <div class="calib-header">
                <div id="calib-inst">
                    <h3 style="margin-top: 0; font-size: 1.5rem;">RC Endpoint Calibration</h3>
                    <p style="color: var(--text-muted); margin-top: 8px;">Ensure your transmitter is powered on. Click the button below, then physically move all sticks, switches, and knobs on your radio to their absolute maximum and minimum extents to capture their ranges.</p>
                </div>
                <div id="calib-status-msg" class="calib-status hidden">
                    <span class="animate-pulse">🔴 Recording boundaries... Move all controls to extremes!</span>
                </div>
                <div style="display: flex; gap: 12px;">
                    <button class="btn-warning" id="btn-start-cal">
                        <svg width="18" height="18" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" style="vertical-align: middle; margin-right: 6px;"><circle cx="12" cy="12" r="10"/><circle cx="12" cy="12" r="3"/></svg>
                        Start Calibration
                    </button>
                    <button class="btn-success hidden" id="btn-save-cal">
                        <svg width="18" height="18" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" style="vertical-align: middle; margin-right: 6px;"><path d="M19 21H5a2 2 0 0 1-2-2V5a2 2 0 0 1 2-2h11l5 5v11a2 2 0 0 1-2 2z"/><polyline points="17 21 17 13 7 13 7 21"/><polyline points="7 3 7 8 15 8"/></svg>
                        Save New Range
                    </button>
                    <button class="btn-danger hidden" id="btn-cancel-cal">Cancel</button>
                </div>
            </div>
            
            <div class="grid-16" id="calib-grid">
                <!-- Injected via JS -->
            </div>
        </div>
        
        <!-- Tab 3: Motor Config -->
        <div id="tab-motor" class="tab-content">
            <div class="grid-2">
                <div class="card">
                    <h3 style="margin-top: 0;">Throttle Mapping</h3>
                    <div class="input-group">
                        <label>SBUS Channel for Throttle</label>
                        <select id="sel-throttle"></select>
                    </div>
                    <label class="checkbox-wrapper">
                        <input type="checkbox" id="inv-throttle">
                        <span>Invert Throttle Output</span>
                    </label>
                </div>
                <div class="card">
                    <h3 style="margin-top: 0;">Steering Mapping</h3>
                    <div class="input-group">
                        <label>SBUS Channel for Steering</label>
                        <select id="sel-steering"></select>
                    </div>
                    <label class="checkbox-wrapper">
                        <input type="checkbox" id="inv-steering">
                        <span>Invert Steering Output</span>
                    </label>
                </div>
            </div>
            
            <div class="card" style="margin-top: 16px;">
                <h3 style="margin-top: 0;">Hardware Motor Direction</h3>
                <div class="grid-2">
                    <label class="checkbox-wrapper">
                        <input type="checkbox" id="inv-motor-left">
                        <span>Invert Left Motor (MDD3A M1)</span>
                    </label>
                    <label class="checkbox-wrapper">
                        <input type="checkbox" id="inv-motor-right">
                        <span>Invert Right Motor (MDD3A M2)</span>
                    </label>
                </div>
            </div>
            
            <div class="action-bar" style="margin-top: 16px;">
                <button class="btn-primary" id="btn-save-motor">Update Motor Configuration</button>
            </div>
        </div>
        
        <!-- Tab 4: About -->
        <div id="tab-about" class="tab-content">
            <div class="card">
                <h2 style="margin-top: 0;">Project Information</h2>
                <p class="about-text">
                    <strong>Project:</strong> <span class="about-val">ESP32-C3 Skid Steer Rover</span><br>
                    <strong>Firmware Version:</strong> <span class="about-val">v1.1.0</span><br>
                    <strong>Author:</strong> <span class="about-val">Ark Technology Hardware</span><br>
                    <strong>Hardware:</strong> <span class="about-val">Seeed XIAO ESP32-C3, Cytron MDD3A</span>
                </p>
                
                <div style="margin-top: 30px; padding-top: 20px; border-top: 1px solid var(--border);">
                    <h3 style="color: var(--danger); margin-top: 0;">Danger Zone</h3>
                    <button class="btn-danger" id="btn-reset">Factory Reset Configuration</button>
                </div>
            </div>
        </div>
    </div>
    
    <div id="toast">Saved Successfully!</div>

    <style>
        .animate-pulse { animation: pulse 1s cubic-bezier(0.4, 0, 0.6, 1) infinite; }
        @keyframes pulse { 0%, 100% { opacity: 1; } 50% { opacity: .5; } }
    </style>

    <script>
        let state = {
            sbus: new Array(16).fill(0),
            config: {
                channels: Array.from({length: 16}, () => ({min: 200, max: 1800})),
                steeringChannel: 0,
                throttleChannel: 1,
                steeringInverted: false,
                throttleInverted: false,
                leftMotorInverted: false,
                rightMotorInverted: false
            }
        };
        
        let calibState = {
            active: false,
            bounds: Array.from({length: 16}, () => ({min: 1500, max: 1500}))
        };

        const initUI = () => {
            // Monitor list
            const monHtml = Array.from({length: 16}).map((_, i) => `
                <div class="ch-row">
                    <div class="ch-label">CH ${i+1}</div>
                    <div class="progress-bg"><div class="progress-bar" id="bar-${i}"></div></div>
                    <div class="ch-val" id="val-${i}">0</div>
                </div>
            `).join('');
            document.getElementById('monitor-list').innerHTML = monHtml;
            
            // Calibration grid
            const calHtml = Array.from({length: 16}).map((_, i) => `
                <div class="calib-box" id="calib-box-${i}">
                    <div class="calib-ch-head"><span>CH ${i+1}</span></div>
                    <div class="calib-live" id="calib-val-${i}">0</div>
                    <div class="calib-vals">
                        <span>Min: <span id="calib-min-${i}" style="color:var(--text-main)">---</span></span>
                        <span>Max: <span id="calib-max-${i}" style="color:var(--text-main)">---</span></span>
                    </div>
                </div>
            `).join('');
            document.getElementById('calib-grid').innerHTML = calHtml;

            // Selects
            const options = Array.from({length: 16}).map((_, i) => `<option value="${i}">Channel ${i+1}</option>`).join('');
            document.getElementById('sel-throttle').innerHTML = options;
            document.getElementById('sel-steering').innerHTML = options;
        };

        const syncDOM = () => {
            const c = state.config;
            
            // Sync initial bounds visually for calib grid to match saved config
            c.channels.forEach((ch, i) => {
                const minEl = document.getElementById(`calib-min-${i}`);
                const maxEl = document.getElementById(`calib-max-${i}`);
                if(minEl) minEl.textContent = ch.min;
                if(maxEl) maxEl.textContent = ch.max;
            });
            
            document.getElementById('sel-throttle').value = c.throttleChannel;
            document.getElementById('sel-steering').value = c.steeringChannel;
            document.getElementById('inv-throttle').checked = c.throttleInverted;
            document.getElementById('inv-steering').checked = c.steeringInverted;
            document.getElementById('inv-motor-left').checked = c.leftMotorInverted;
            document.getElementById('inv-motor-right').checked = c.rightMotorInverted;
        };

        const openTab = (evt, tabId) => {
            document.querySelectorAll('.tab-content').forEach(el => el.classList.remove('active'));
            document.querySelectorAll('.tab').forEach(el => el.classList.remove('active'));
            document.getElementById(tabId).classList.add('active');
            evt.currentTarget.classList.add('active');
            
            // Auto cancel calib if navigating away
            if(calibState.active && tabId !== 'tab-calibration') {
                cancelCalibration();
            }
        };

        const showToast = (msg, err=false) => {
            const t = document.getElementById('toast');
            t.textContent = msg;
            t.className = err ? 'show error' : 'show';
            setTimeout(() => t.className = '', 3000);
        };

        const fetchConfig = async () => {
            try {
                const res = await fetch('/api/config');
                state.config = await res.json();
                syncDOM();
            } catch (e) { console.error("Config load failed"); }
        };

        // Calibration logic
        const startCalibration = () => {
            calibState.active = true;
            // Seed bounds with very extreme values so any incoming standard SBUS read overrides them
            state.sbus.forEach((v, i) => {
                calibState.bounds[i] = { min: v, max: v }; // dynamically seed with immediate current val
            });
            
            document.getElementById('btn-start-cal').classList.add('hidden');
            document.getElementById('calib-inst').classList.add('hidden');
            
            document.getElementById('calib-status-msg').classList.remove('hidden');
            document.getElementById('btn-save-cal').classList.remove('hidden');
            document.getElementById('btn-cancel-cal').classList.remove('hidden');
            
            Array.from({length: 16}).forEach((_, i) => {
                document.getElementById(`calib-min-${i}`).style.color = "var(--warning)";
                document.getElementById(`calib-max-${i}`).style.color = "var(--warning)";
                document.getElementById(`calib-box-${i}`).style.borderColor = "var(--warning)";
            });
        };

        const cancelCalibration = () => {
            calibState.active = false;
            document.getElementById('btn-start-cal').classList.remove('hidden');
            document.getElementById('calib-inst').classList.remove('hidden');
            
            document.getElementById('calib-status-msg').classList.add('hidden');
            document.getElementById('btn-save-cal').classList.add('hidden');
            document.getElementById('btn-cancel-cal').classList.add('hidden');
            
            Array.from({length: 16}).forEach((_, i) => {
                document.getElementById(`calib-min-${i}`).style.color = "var(--text-main)";
                document.getElementById(`calib-max-${i}`).style.color = "var(--text-main)";
                document.getElementById(`calib-box-${i}`).style.borderColor = "var(--border)";
            });
            syncDOM(); // Restore visual saved bounds from state.config
        };

        const saveCalibration = async () => {
            calibState.active = false;
            
            const btn = document.getElementById('btn-save-cal');
            btn.textContent = 'Saving...';
            btn.disabled = true;

            // Apply new extents into config state
            calibState.bounds.forEach((b, i) => {
                state.config.channels[i].min = b.min;
                state.config.channels[i].max = b.max;
            });
            
            await pushConfigToServer();
            
            btn.innerHTML = `<svg width="18" height="18" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" style="vertical-align: middle; margin-right: 6px;"><path d="M19 21H5a2 2 0 0 1-2-2V5a2 2 0 0 1 2-2h11l5 5v11a2 2 0 0 1-2 2z"/><polyline points="17 21 17 13 7 13 7 21"/><polyline points="7 3 7 8 15 8"/></svg> Save New Range`;
            btn.disabled = false;
            
            cancelCalibration(); // Resets UI appearance to default mode
        };

        const updateLive = async () => {
            try {
                const res = await fetch('/api/sbus');
                const data = await res.json();
                state.sbus = data.sbus;
                
                data.sbus.forEach((v, i) => {
                    if(i >= 16) return; // safeguard bounded 16 channel array limit
                    
                    // Always Update Monitor Tab visually
                    const monVal = document.getElementById(`val-${i}`);
                    if(monVal) monVal.textContent = v;
                    
                    const min = state.config.channels[i].min || 200;
                    const max = state.config.channels[i].max || 1800;
                    
                    let pct = ((v - min)/(max-min))*100;
                    pct = Math.max(0, Math.min(100, pct));
                    const bar = document.getElementById(`bar-${i}`);
                    if(bar) bar.style.width = `${pct}%`;
                    
                    // Always Update Calibration Tab Live Readout
                    const calVal = document.getElementById(`calib-val-${i}`);
                    if(calVal) calVal.textContent = v;
                    
                    // Interactive Wizard Boundary Check
                    if(calibState.active) {
                        let updated = false;
                        if(v < calibState.bounds[i].min) { calibState.bounds[i].min = v; updated = true; }
                        if(v > calibState.bounds[i].max) { calibState.bounds[i].max = v; updated = true; }
                        
                        if(updated || calibState.bounds[i].min === v) {
                           document.getElementById(`calib-min-${i}`).textContent = calibState.bounds[i].min;
                        }
                        if(updated || calibState.bounds[i].max === v) {
                           document.getElementById(`calib-max-${i}`).textContent = calibState.bounds[i].max;
                        }
                    }
                });
            } catch (e) {}
            setTimeout(updateLive, 60); // 60ms tight polling loop for fluid RC precision UI capturing
        };

        const pushConfigToServer = async () => {
            try {
                // Ensure motor config bindings are injected into payload sequentially
                state.config.steeringChannel = parseInt(document.getElementById('sel-steering').value);
                state.config.throttleChannel = parseInt(document.getElementById('sel-throttle').value);
                state.config.steeringInverted = document.getElementById('inv-steering').checked;
                state.config.throttleInverted = document.getElementById('inv-throttle').checked;
                state.config.leftMotorInverted = document.getElementById('inv-motor-left').checked;
                state.config.rightMotorInverted = document.getElementById('inv-motor-right').checked;

                const res = await fetch('/api/config', {
                    method: 'POST',
                    headers: {'Content-Type': 'application/json'},
                    body: JSON.stringify(state.config)
                });
                if(res.ok) showToast("Configuration Saved!");
                else showToast("Failed to save!", true);
            } catch(e) { showToast("Connection Error", true); }
        };

        const saveMotorConfig = async () => {
            const btn = document.getElementById('btn-save-motor');
            btn.disabled = true;
            btn.textContent = 'Saving...';
            
            await pushConfigToServer();
            
            btn.disabled = false;
            btn.textContent = 'Update Motor Configuration';
            syncDOM();
        };

        const factoryReset = async () => {
            if(confirm("Restore to factory defaults? All calibration erased.")) {
                try {
                    const res = await fetch('/api/reset', { method: 'POST' });
                    if(res.ok) {
                        showToast("Reset Completed!");
                        setTimeout(() => location.reload(), 1000);
                    }
                } catch(e) { showToast("Error", true); }
            }
        };

        document.getElementById('btn-start-cal').addEventListener('click', startCalibration);
        document.getElementById('btn-save-cal').addEventListener('click', saveCalibration);
        document.getElementById('btn-cancel-cal').addEventListener('click', cancelCalibration);
        
        document.getElementById('btn-save-motor').addEventListener('click', saveMotorConfig);
        document.getElementById('btn-reset').addEventListener('click', factoryReset);

        initUI();
        fetchConfig().then(updateLive);
    </script>
</body>
</html>
)rawliteral";
