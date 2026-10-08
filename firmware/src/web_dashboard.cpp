#include "web_dashboard.h"
#include <ArduinoJson.h>

WebDashboard dashboard;

// HTML/CSS/JavaScript User Interface stored in Flash (PROGMEM)
static const char INDEX_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
  <title>Growing Chamber Valve Controller | SENSE V2.0</title>
  <style>
    :root {
      --bg: #0f172a;
      --card-bg: #1e293b;
      --border: #334155;
      --text: #f8fafc;
      --text-dim: #94a3b8;
      --accent: #38bdf8;
      --accent-hover: #0ea5e9;
      --success: #10b981;
      --warning: #f59e0b;
      --danger: #ef4444;
      --flush: #06b6d4;
    }
    * { box-sizing: border-box; margin: 0; padding: 0; }
    body {
      font-family: -apple-system, BlinkMacSystemFont, "Segoe UI", Roboto, Helvetica, Arial, sans-serif;
      background-color: var(--bg);
      color: var(--text);
      line-height: 1.5;
      padding: 16px;
    }
    .container { max-width: 1100px; margin: 0 auto; }
    header {
      display: flex;
      justify-content: space-between;
      align-items: center;
      padding-bottom: 16px;
      border-bottom: 1px solid var(--border);
      margin-bottom: 24px;
      flex-wrap: wrap;
      gap: 12px;
    }
    h1 { font-size: 1.5rem; font-weight: 700; color: #fff; }
    .badge {
      display: inline-block;
      padding: 4px 10px;
      border-radius: 9999px;
      font-size: 0.8rem;
      font-weight: 600;
      text-transform: uppercase;
      letter-spacing: 0.05em;
    }
    .badge-idle { background: #475569; color: #fff; }
    .badge-flush { background: var(--flush); color: #000; }
    .badge-sample { background: var(--success); color: #000; }
    .badge-paused { background: var(--warning); color: #000; }
    .badge-manual { background: #8b5cf6; color: #fff; }
    .grid { display: grid; grid-template-columns: repeat(auto-fit, minmax(320px, 1fr)); gap: 20px; }
    .card {
      background: var(--card-bg);
      border: 1px solid var(--border);
      border-radius: 12px;
      padding: 20px;
      box-shadow: 0 4px 6px -1px rgba(0,0,0,0.2);
    }
    .card-title {
      font-size: 1.1rem;
      font-weight: 600;
      margin-bottom: 16px;
      display: flex;
      justify-content: space-between;
      align-items: center;
      border-bottom: 1px solid var(--border);
      padding-bottom: 8px;
    }
    .status-hero { text-align: center; padding: 12px 0; }
    .timer {
      font-size: 3.2rem;
      font-family: monospace;
      font-weight: 700;
      color: var(--accent);
      margin: 8px 0;
    }
    .phase-label { font-size: 1.25rem; font-weight: 600; color: #fff; }
    .meta-text { color: var(--text-dim); font-size: 0.9rem; }
    .controls { display: flex; gap: 10px; justify-content: center; flex-wrap: wrap; margin-top: 16px; }
    button {
      background: var(--accent);
      color: #0f172a;
      border: none;
      padding: 10px 18px;
      border-radius: 8px;
      font-weight: 600;
      cursor: pointer;
      font-size: 0.95rem;
      transition: all 0.2s;
    }
    button:hover { background: var(--accent-hover); }
    button:disabled { opacity: 0.4; cursor: not-allowed; }
    button.btn-success { background: var(--success); color: #000; }
    button.btn-warning { background: var(--warning); color: #000; }
    button.btn-danger { background: var(--danger); color: #fff; }
    button.btn-secondary { background: #475569; color: #fff; }

    /* Manifold Visualization */
    .manifold-grid {
      display: grid;
      grid-template-columns: repeat(6, 1fr);
      gap: 10px;
      margin-top: 12px;
    }
    @media (max-width: 600px) {
      .manifold-grid { grid-template-columns: repeat(3, 1fr); }
    }
    .valve-cell {
      background: #0f172a;
      border: 2px solid var(--border);
      border-radius: 8px;
      padding: 10px 6px;
      text-align: center;
      position: relative;
      cursor: pointer;
      transition: all 0.2s;
    }
    .valve-cell:hover { border-color: var(--accent); }
    .valve-cell.active-valve {
      border-color: var(--success);
      background: rgba(16, 185, 129, 0.15);
      box-shadow: 0 0 12px rgba(16, 185, 129, 0.4);
    }
    .valve-cell.active-flush {
      border-color: var(--flush);
      background: rgba(6, 182, 212, 0.15);
      box-shadow: 0 0 12px rgba(6, 182, 212, 0.4);
    }
    .valve-cell.is-flush { border-top: 4px solid var(--flush); }
    .valve-num { font-weight: 700; font-size: 1.05rem; }
    .valve-tag { font-size: 0.72rem; color: var(--text-dim); }
    .valve-led {
      width: 10px; height: 10px;
      border-radius: 50%;
      background: #475569;
      margin: 6px auto 0;
      transition: background 0.2s;
    }
    .valve-cell.active-valve .valve-led { background: var(--success); box-shadow: 0 0 8px var(--success); }
    .valve-cell.active-flush .valve-led { background: var(--flush); box-shadow: 0 0 8px var(--flush); }

    /* Form Inputs */
    .form-group { margin-bottom: 14px; }
    label { display: block; font-size: 0.85rem; color: var(--text-dim); margin-bottom: 4px; }
    input[type="number"], select {
      width: 100%;
      background: #0f172a;
      border: 1px solid var(--border);
      border-radius: 6px;
      color: #fff;
      padding: 8px 10px;
      font-size: 0.95rem;
    }
    .checkbox-grid {
      display: grid;
      grid-template-columns: repeat(4, 1fr);
      gap: 8px;
      margin-top: 6px;
    }
    .checkbox-item {
      display: flex;
      align-items: center;
      gap: 6px;
      background: #0f172a;
      padding: 6px 8px;
      border-radius: 6px;
      border: 1px solid var(--border);
      font-size: 0.85rem;
    }

    /* Event Log Table */
    .log-box {
      background: #0f172a;
      border: 1px solid var(--border);
      border-radius: 6px;
      height: 180px;
      overflow-y: auto;
      padding: 8px;
      font-family: monospace;
      font-size: 0.85rem;
    }
    .log-entry { margin-bottom: 4px; padding-bottom: 4px; border-bottom: 1px solid #1e293b; }
    .log-time { color: var(--text-dim); }
    .log-flush { color: var(--flush); }
    .log-sample { color: var(--success); }
    .log-alert { color: var(--warning); }
  </style>
</head>
<body>
  <div class="container">
    <header>
      <div>
        <h1>🌱 Growing Chamber Valve Control</h1>
        <div class="meta-text" id="hwInfo">Hardware: SENSE PCB V2.0 (12 Channels)</div>
      </div>
      <div>
        <span class="badge badge-idle" id="stateBadge">IDLE</span>
      </div>
    </header>

    <div class="grid">
      <!-- Status Card -->
      <div class="card">
        <div class="card-title">
          <span>Active State & Timing</span>
          <span class="meta-text" id="roundInfo">Round #0</span>
        </div>
        <div class="status-hero">
          <div class="phase-label" id="phaseText">Standby (Idle)</div>
          <div class="timer" id="countdown">00:00</div>
          <div class="meta-text" id="detailsText">All valves closed (Safe Default)</div>
        </div>

        <div class="controls">
          <button class="btn-success" id="btnStart" onclick="startCycle()">▶ Start Cycle</button>
          <button class="btn-warning" id="btnPause" onclick="pauseCycle()" disabled>⏸ Pause</button>
          <button class="btn-secondary" id="btnResume" onclick="resumeCycle()" disabled>⏵ Resume</button>
          <button class="btn-danger" id="btnStop" onclick="stopCycle()">⏹ Stop</button>
        </div>
      </div>

      <!-- Valve Manifold Diagram Card -->
      <div class="card">
        <div class="card-title">
          <span>SMC Manifold & Valve Stations</span>
          <span class="meta-text">Click cell for manual test</span>
        </div>
        <div class="manifold-grid" id="manifoldGrid">
          <!-- Rendered dynamically -->
        </div>
        <div style="text-align: right; margin-top: 12px;">
          <button class="btn-secondary" style="padding: 6px 12px; font-size: 0.8rem;" onclick="manualCloseAll()">Close All Valves</button>
        </div>
      </div>
    </div>

    <div class="grid" style="margin-top: 20px;">
      <!-- Configuration Card -->
      <div class="card">
        <div class="card-title">Cycle Configuration</div>
        <form id="cfgForm" onsubmit="saveConfig(event)">
          <div class="form-group">
            <label for="flushChannel">Designated Flush / Control Valve (Zero Gas):</label>
            <select id="flushChannel" onchange="renderManifold()"></select>
          </div>

          <div style="display: grid; grid-template-columns: 1fr 1fr; gap: 12px;">
            <div class="form-group">
              <label for="flushDuration">Flush Duration (seconds):</label>
              <input type="number" id="flushDuration" min="5" max="3600" value="60">
            </div>
            <div class="form-group">
              <label for="sampleDuration">Sample Duration (seconds):</label>
              <input type="number" id="sampleDuration" min="5" max="7200" value="180">
            </div>
          </div>

          <div style="display: grid; grid-template-columns: 1fr 1fr; gap: 12px;">
            <div class="form-group">
              <label for="restDuration">Cycle Rest Delay (seconds):</label>
              <input type="number" id="restDuration" min="0" max="86400" value="0">
            </div>
            <div class="form-group">
              <label for="maxCycles">Max Rounds (0 = Infinite Continuous):</label>
              <input type="number" id="maxCycles" min="0" max="10000" value="0">
            </div>
          </div>

          <div class="form-group">
            <label>Active Chambers in Cycle Sequence:</label>
            <div class="checkbox-grid" id="chamberCheckboxes"></div>
          </div>

          <button type="submit" style="width: 100%; margin-top: 8px;">💾 Save & Apply Configuration</button>
        </form>
      </div>

      <!-- Live Event Log Card -->
      <div class="card">
        <div class="card-title">
          <span>Real-time Event Log</span>
          <button class="btn-secondary" style="padding: 4px 10px; font-size: 0.8rem;" onclick="exportLogCsv()">Export CSV</button>
        </div>
        <div class="log-box" id="logBox">
          <div class="log-entry"><span class="log-time">[Init]</span> Controller web dashboard initialized.</div>
        </div>
      </div>
    </div>
  </div>

  <script>
    let currentConfig = null;
    let lastState = -1;
    let eventLog = [];

    function formatTime(sec) {
      const m = Math.floor(sec / 60);
      const s = sec % 60;
      return String(m).padStart(2, '0') + ':' + String(s).padStart(2, '0');
    }

    function addLogEntry(text, typeClass) {
      const d = new Date();
      const timeStr = d.toTimeString().split(' ')[0];
      const entry = { time: timeStr, text: text };
      eventLog.push(entry);

      const logBox = document.getElementById('logBox');
      const div = document.createElement('div');
      div.className = 'log-entry';
      div.innerHTML = `<span class="log-time">[${timeStr}]</span> <span class="${typeClass || ''}">${text}</span>`;
      logBox.appendChild(div);
      logBox.scrollTop = logBox.scrollHeight;
    }

    function exportLogCsv() {
      if (eventLog.length === 0) return alert('No log events recorded yet.');
      let csv = 'Timestamp,Event\n';
      eventLog.forEach(e => {
        csv += `"${e.time}","${e.text.replace(/"/g, '""')}"\n`;
      });
      const blob = new Blob([csv], { type: 'text/csv' });
      const url = URL.createObjectURL(blob);
      const a = document.createElement('a');
      a.href = url;
      a.download = `valve_events_${Date.now()}.csv`;
      a.click();
    }

    function renderManifold(activeValve, isFlushPhase) {
      const grid = document.getElementById('manifoldGrid');
      const flushCh = parseInt(document.getElementById('flushChannel').value || 5);
      grid.innerHTML = '';

      for (let i = 1; i <= 12; i++) {
        const isFlush = (i === flushCh);
        const isActive = (i === activeValve);
        const div = document.createElement('div');
        div.className = 'valve-cell';
        if (isFlush) div.classList.add('is-flush');
        if (isActive) {
          div.classList.add(isFlushPhase ? 'active-flush' : 'active-valve');
        }

        let tag = isFlush ? 'FLUSH' : `Chamber ${i > flushCh ? i - 1 : i}`;
        div.innerHTML = `
          <div class="valve-num">V${i}</div>
          <div class="valve-tag">${tag}</div>
          <div class="valve-led"></div>
        `;
        div.onclick = () => manualToggleValve(i, isActive);
        grid.appendChild(div);
      }
    }

    function populateConfigForm(cfg) {
      currentConfig = cfg;
      const flushSel = document.getElementById('flushChannel');
      flushSel.innerHTML = '';
      for (let i = 1; i <= 12; i++) {
        const opt = document.createElement('option');
        opt.value = i;
        opt.textContent = `Valve ${i} (JST XH${i})`;
        if (i === cfg.flush_channel) opt.selected = true;
        flushSel.appendChild(opt);
      }

      document.getElementById('flushDuration').value = cfg.flush_s;
      document.getElementById('sampleDuration').value = cfg.sample_s;
      document.getElementById('restDuration').value = cfg.rest_s;
      document.getElementById('maxCycles').value = cfg.max_cycles;

      const chGrid = document.getElementById('chamberCheckboxes');
      chGrid.innerHTML = '';
      for (let i = 1; i <= 12; i++) {
        const checked = (cfg.active_mask & (1 << (i - 1))) !== 0 && (i !== cfg.flush_channel);
        const item = document.createElement('div');
        item.className = 'checkbox-item';
        item.innerHTML = `
          <input type="checkbox" id="chk_${i}" value="${i}" ${checked ? 'checked' : ''} ${i === cfg.flush_channel ? 'disabled' : ''}>
          <label for="chk_${i}" style="margin:0; cursor:pointer;">V${i}</label>
        `;
        chGrid.appendChild(item);
      }
      renderManifold();
    }

    async function fetchStatus() {
      try {
        const res = await fetch('/api/status');
        if (!res.ok) return;
        const d = await res.json();

        // Update Header & Badge
        const badge = document.getElementById('stateBadge');
        badge.textContent = d.state;
        badge.className = 'badge ' + (
          d.state === 'FLUSHING' ? 'badge-flush' :
          d.state === 'SAMPLING' ? 'badge-sample' :
          d.state === 'PAUSED' ? 'badge-paused' :
          d.state === 'MANUAL' ? 'badge-manual' : 'badge-idle'
        );

        // Buttons state
        document.getElementById('btnStart').disabled = (d.state !== 'IDLE' && d.state !== 'MANUAL');
        document.getElementById('btnPause').disabled = (d.state !== 'FLUSHING' && d.state !== 'SAMPLING' && d.state !== 'RESTING');
        document.getElementById('btnResume').disabled = (d.state !== 'PAUSED');
        document.getElementById('btnStop').disabled = (d.state === 'IDLE');

        // Countdown & Phase
        document.getElementById('countdown').textContent = formatTime(d.remaining_s);
        document.getElementById('roundInfo').textContent = `Round #${d.cycle_count}`;

        let phaseText = 'Standby (All Closed)';
        let details = `Hardware address: ${d.i2c_addr}`;
        const isFlushPhase = (d.state === 'FLUSHING');

        if (d.state === 'FLUSHING') {
          phaseText = `Purging / Flushing Lines (Valve ${d.active_valve})`;
          details = `Next Chamber: ${d.current_chamber} of ${d.total_chambers}`;
        } else if (d.state === 'SAMPLING') {
          phaseText = `Sampling Chamber ${d.current_chamber} of ${d.total_chambers} (Valve ${d.active_valve})`;
          details = `Analyzer line receiving chamber air`;
        } else if (d.state === 'RESTING') {
          phaseText = `Inter-Round Rest Period`;
          details = `Waiting for next scheduled round`;
        } else if (d.state === 'PAUSED') {
          phaseText = `Cycle Paused`;
          details = `Valves safely de-energized`;
        } else if (d.state === 'MANUAL') {
          phaseText = d.active_valve ? `Manual Test: Valve ${d.active_valve} OPEN` : `Manual Mode (All Closed)`;
          details = `Single-valve interlock active`;
        }

        document.getElementById('phaseText').textContent = phaseText;
        document.getElementById('detailsText').textContent = details;

        // Populate config once
        if (!currentConfig && d.config) {
          populateConfigForm(d.config);
        }

        // Render Manifold
        renderManifold(d.active_valve, isFlushPhase);

        // State change log
        if (lastState !== d.state_id) {
          if (lastState !== -1) {
            addLogEntry(`State transition -> ${d.state} (Valve ${d.active_valve})`,
              d.state === 'FLUSHING' ? 'log-flush' : d.state === 'SAMPLING' ? 'log-sample' : 'log-alert');
          }
          lastState = d.state_id;
        }

      } catch (err) {
        console.error('Fetch error:', err);
      }
    }

    async function startCycle() {
      await fetch('/api/cycle/start', { method: 'POST' });
      addLogEntry('User requested START cycle', 'log-sample');
      fetchStatus();
    }
    async function pauseCycle() {
      await fetch('/api/cycle/pause', { method: 'POST' });
      addLogEntry('User requested PAUSE cycle', 'log-alert');
      fetchStatus();
    }
    async function resumeCycle() {
      await fetch('/api/cycle/resume', { method: 'POST' });
      addLogEntry('User requested RESUME cycle', 'log-sample');
      fetchStatus();
    }
    async function stopCycle() {
      await fetch('/api/cycle/stop', { method: 'POST' });
      addLogEntry('User requested STOP cycle', 'log-alert');
      fetchStatus();
    }

    async function manualToggleValve(channel, isCurrentlyActive) {
      const url = isCurrentlyActive ? '/api/valve/close' : `/api/valve/open?channel=${channel}`;
      await fetch(url, { method: 'POST' });
      addLogEntry(`Manual override: Valve ${channel} ${isCurrentlyActive ? 'CLOSED' : 'OPEN'}`, 'log-alert');
      fetchStatus();
    }

    async function manualCloseAll() {
      await fetch('/api/valve/close', { method: 'POST' });
      addLogEntry('Manual override: All valves CLOSED', 'log-alert');
      fetchStatus();
    }

    async function saveConfig(e) {
      e.preventDefault();
      const flushCh = parseInt(document.getElementById('flushChannel').value);
      let mask = 0;
      for (let i = 1; i <= 12; i++) {
        const chk = document.getElementById(`chk_${i}`);
        if (chk && chk.checked && i !== flushCh) {
          mask |= (1 << (i - 1));
        }
      }

      const body = {
        flush_channel: flushCh,
        active_mask: mask,
        flush_s: parseInt(document.getElementById('flushDuration').value),
        sample_s: parseInt(document.getElementById('sampleDuration').value),
        rest_s: parseInt(document.getElementById('restDuration').value),
        max_cycles: parseInt(document.getElementById('maxCycles').value)
      };

      const res = await fetch('/api/cycle/config', {
        method: 'POST',
        headers: { 'Content-Type': 'application/json' },
        body: JSON.stringify(body)
      });

      if (res.ok) {
        addLogEntry('Cycle configuration saved to Flash', 'log-sample');
        alert('Configuration saved successfully!');
        currentConfig = null; // force reload form
        fetchStatus();
      } else {
        alert('Failed to save configuration');
      }
    }

    setInterval(fetchStatus, 1000);
    fetchStatus();
  </script>
</body>
</html>
)rawliteral";

WebDashboard::WebDashboard() : _server(WEB_SERVER_PORT) {}

void WebDashboard::begin() {
    // 1. Start SoftAP mode so user can connect directly without external router
    WiFi.mode(WIFI_AP_STA);
    WiFi.softAP(WIFI_AP_SSID, WIFI_AP_PASSWORD, WIFI_AP_CHANNEL, 0, WIFI_AP_MAX_CONNECTIONS);

    Serial.println("\n[WebDashboard] Wi-Fi SoftAP started.");
    Serial.printf("[WebDashboard] SSID: %s\n", WIFI_AP_SSID);
    Serial.printf("[WebDashboard] Web Dashboard URL: http://%s/\n", WiFi.softAPIP().toString().c_str());

    // Setup routes
    setupRoutes();
    _server.begin();
}

void WebDashboard::update() {
    _server.handleClient();
}

String WebDashboard::getIPAddress() const {
    return WiFi.softAPIP().toString();
}

void WebDashboard::sendJsonResponse(int code, const String& json) {
    _server.sendHeader("Access-Control-Allow-Origin", "*");
    _server.sendHeader("Access-Control-Allow-Methods", "GET, POST, OPTIONS");
    _server.sendHeader("Access-Control-Allow-Headers", "Content-Type");
    _server.send(code, "application/json", json);
}

void WebDashboard::setupRoutes() {
    // Options preflight for CORS
    _server.onNotFound([this]() {
        if (_server.method() == HTTP_OPTIONS) {
            _server.sendHeader("Access-Control-Allow-Origin", "*");
            _server.sendHeader("Access-Control-Allow-Methods", "GET, POST, OPTIONS");
            _server.sendHeader("Access-Control-Allow-Headers", "Content-Type");
            _server.send(204);
        } else {
            _server.send(404, "text/plain", "Not Found");
        }
    });

    _server.on("/", HTTP_GET, [this]() {
        _server.send_P(200, "text/html", INDEX_HTML);
    });

    _server.on("/api/status", HTTP_GET, [this]() {
        handleGetStatus();
    });

    _server.on("/api/cycle/start", HTTP_POST, [this]() {
        handleStartCycle();
    });

    _server.on("/api/cycle/pause", HTTP_POST, [this]() {
        handlePauseCycle();
    });

    _server.on("/api/cycle/resume", HTTP_POST, [this]() {
        handleResumeCycle();
    });

    _server.on("/api/cycle/stop", HTTP_POST, [this]() {
        handleStopCycle();
    });

    _server.on("/api/cycle/config", HTTP_POST, [this]() {
        handleConfigCycle();
    });

    _server.on("/api/valve/open", HTTP_POST, [this]() {
        handleManualValve();
    });

    _server.on("/api/valve/close", HTTP_POST, [this]() {
        engine.manualCloseValves();
        sendJsonResponse(200, "{\"status\":\"ok\",\"action\":\"closed_all\"}");
    });
}

void WebDashboard::handleGetStatus() {
    CycleConfig cfg = engine.getConfig();

    JsonDocument doc;
    doc["state"] = engine.getStateName();
    doc["state_id"] = (int)engine.getState();
    doc["active_valve"] = valves.getActiveValve();
    doc["current_chamber"] = engine.getCurrentChamberNumber();
    doc["total_chambers"] = engine.getTotalActiveChambers();
    doc["cycle_count"] = engine.getCycleCount();
    doc["remaining_s"] = engine.getRemainingSeconds();
    doc["elapsed_s"] = engine.getElapsedPhaseSeconds();
    doc["total_run_s"] = engine.getTotalRunSeconds();
    doc["hardware"] = HARDWARE_REVISION;

    char addrBuf[10];
    snprintf(addrBuf, sizeof(addrBuf), "0x%02X", valves.getI2CAddress());
    doc["i2c_addr"] = addrBuf;

    JsonObject c = doc["config"].to<JsonObject>();
    c["flush_channel"] = cfg.flushChannel;
    c["active_mask"] = cfg.activeChambersMask;
    c["flush_s"] = cfg.flushDurationS;
    c["sample_s"] = cfg.sampleDurationS;
    c["rest_s"] = cfg.restDurationS;
    c["max_cycles"] = cfg.maxCycles;

    String response;
    serializeJson(doc, response);
    sendJsonResponse(200, response);
}

void WebDashboard::handleStartCycle() {
    bool ok = engine.start();
    if (ok) {
        sendJsonResponse(200, "{\"status\":\"ok\",\"action\":\"started\"}");
    } else {
        sendJsonResponse(400, "{\"status\":\"error\",\"message\":\"Failed to start cycle. Check chamber selection.\"}");
    }
}

void WebDashboard::handlePauseCycle() {
    bool ok = engine.pause();
    if (ok) {
        sendJsonResponse(200, "{\"status\":\"ok\",\"action\":\"paused\"}");
    } else {
        sendJsonResponse(400, "{\"status\":\"error\",\"message\":\"Cycle not in running state.\"}");
    }
}

void WebDashboard::handleResumeCycle() {
    bool ok = engine.resume();
    if (ok) {
        sendJsonResponse(200, "{\"status\":\"ok\",\"action\":\"resumed\"}");
    } else {
        sendJsonResponse(400, "{\"status\":\"error\",\"message\":\"Cycle not paused.\"}");
    }
}

void WebDashboard::handleStopCycle() {
    engine.stop();
    sendJsonResponse(200, "{\"status\":\"ok\",\"action\":\"stopped\"}");
}

void WebDashboard::handleConfigCycle() {
    if (!_server.hasArg("plain")) {
        sendJsonResponse(400, "{\"status\":\"error\",\"message\":\"Missing JSON body\"}");
        return;
    }

    String body = _server.arg("plain");
    JsonDocument doc;
    DeserializationError error = deserializeJson(doc, body);
    if (error) {
        sendJsonResponse(400, "{\"status\":\"error\",\"message\":\"Invalid JSON\"}");
        return;
    }

    CycleConfig cfg = engine.getConfig();
    if (doc["flush_channel"].is<uint8_t>())  cfg.flushChannel = doc["flush_channel"];
    if (doc["active_mask"].is<uint16_t>())   cfg.activeChambersMask = doc["active_mask"];
    if (doc["flush_s"].is<uint32_t>())       cfg.flushDurationS = doc["flush_s"];
    if (doc["sample_s"].is<uint32_t>())      cfg.sampleDurationS = doc["sample_s"];
    if (doc["rest_s"].is<uint32_t>())        cfg.restDurationS = doc["rest_s"];
    if (doc["max_cycles"].is<uint32_t>())    cfg.maxCycles = doc["max_cycles"];

    engine.setConfig(cfg);
    sendJsonResponse(200, "{\"status\":\"ok\",\"message\":\"Configuration updated\"}");
}

void WebDashboard::handleManualValve() {
    if (!_server.hasArg("channel")) {
        sendJsonResponse(400, "{\"status\":\"error\",\"message\":\"Missing channel argument\"}");
        return;
    }

    int ch = _server.arg("channel").toInt();
    if (ch < 1 || ch > TOTAL_VALVE_CHANNELS) {
        sendJsonResponse(400, "{\"status\":\"error\",\"message\":\"Channel must be 1 to 12\"}");
        return;
    }

    bool ok = engine.manualOpenValve((uint8_t)ch);
    if (ok) {
        sendJsonResponse(200, "{\"status\":\"ok\",\"action\":\"valve_opened\",\"channel\":" + String(ch) + "}");
    } else {
        sendJsonResponse(400, "{\"status\":\"error\",\"message\":\"Failed to open valve (cycle may be running)\"}");
    }
}
