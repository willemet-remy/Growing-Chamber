# Software & User Interface Guide

This guide covers building and uploading the ESP32 firmware, connecting to the embedded Web Dashboard, and running the Python Desktop companion application.

---

## 1. Building and Flashing Firmware

### Prerequisites
- [PlatformIO](https://platformio.org/) installed (CLI or via VS Code PlatformIO extension).
- USB-C cable connecting your PC to the Arduino Nano ESP32 (or ESP32 DevKit).

### Compile and Upload
From the repository root in PowerShell or terminal:

```powershell
# Build firmware for Arduino Nano ESP32
pio run -d firmware -e nanoesp32

# Build and upload to connected ESP32
pio run -d firmware -e nanoesp32 --target upload

# Open Serial Monitor (115200 baud)
pio device monitor -b 115200
```

> [!TIP]
> If using an ESP32-S3 or standard DevKit board instead of Nano ESP32, replace `-e nanoesp32` with `-e devkitc` or `-e esp32dev`.

---

## 2. Embedded Web Dashboard (Zero-Install)

The ESP32 firmware hosts an onboard, fully responsive web application. No software installation is required on your laptop, phone, or tablet.

### How to Connect
1. Power on the controller board.
2. On your computer or mobile device, look for the Wi-Fi network:
   - **SSID**: `GrowingChamber-Valves`
   - **Password**: *(None by default / open network)*
3. Open any web browser (Chrome, Firefox, Safari, Edge) and navigate to:
   ```text
   http://192.168.4.1/
   ```

### Dashboard Features
- **Visual Manifold**: Real-time interactive diagram of the 12 valve channels with active LEDs and station tags.
- **Cycle Monitor**: Live countdown timer, current phase (Flushing, Sampling, Resting), active chamber number, and cycle round counter.
- **Controls**: **Start**, **Pause**, **Resume**, and **Emergency Stop** buttons.
- **Configuration Panel**: Configure flush channel, active chamber checkboxes, flush duration, sample duration, and rest delay. Settings are written directly to ESP32 Flash (NVS) and persist across reboots.
- **Manual Override**: Click any valve block to manually energize it for plumbing leak checks or line priming (single-valve safety lock enforced).
- **Event Log**: Live scrollable event history with one-click **Export CSV** download.

---

## 3. Python Desktop Companion Application (`software/pc_app/`)

For lab setups where a PC is connected via USB and automating data capture alongside gas analyzer exports.

### Installation
```bash
cd software/pc_app
pip install -r requirements.txt
```

### Running the GUI
```bash
python gui_app.py
```

1. Select **USB Serial** and choose the COM port (or select **Wi-Fi** and enter `http://192.168.4.1`).
2. Click **Connect**.
3. The GUI synchronizes the live state with the ESP32.
4. When sampling runs, the app automatically generates synchronized CSV logs in `data/raw/campaign_<date>/valve_events_<timestamp>.csv`.

### Running the Command-Line Interface (CLI)
```bash
# Check status
python cli.py --port COM3 status

# Start cycle
python cli.py --port COM3 start

# Stop cycle and close all valves
python cli.py --port COM3 stop

# Manually open valve 5
python cli.py --port COM3 valve 5

# Close all valves
python cli.py --port COM3 valve 0
```

---

## 4. USB Serial Command Protocol (115200 Baud)

When connected via USB Serial, the firmware accepts ASCII text commands:

| Command | Description | Example Response |
| :--- | :--- | :--- |
| `START` | Start automated sampling cycle | `OK: Cycle started.` |
| `STOP` | Stop cycle and de-energize all valves | `OK: Cycle stopped. All valves closed.` |
| `PAUSE` | Pause countdown & close valves | `OK: Cycle paused.` |
| `RESUME` | Resume paused cycle | `OK: Cycle resumed.` |
| `STATUS` | Print human-readable status block | Status parameters table |
| `JSON` | Dump machine-readable status in JSON | `{"state":"SAMPLING","active_valve":6,...}` |
| `VALVE <1..12>` | Manually energize channel 1–12 | `OK: Valve 6 opened.` |
| `VALVE 0` | Manually de-energize all valves | `OK: All valves closed.` |
| `SET FLUSH <ch>` | Set designated flush channel | `OK: Flush channel set to 5.` |
| `SET T_FLUSH <s>`| Set flush duration in seconds | `OK: Flush duration set to 60 seconds.` |
| `SET T_SAMPLE <s>`| Set sample duration in seconds | `OK: Sample duration set to 180 seconds.` |
| `SET T_REST <s>` | Set rest duration in seconds | `OK: Rest duration set to 0 seconds.` |
| `HELP` | Display command syntax | Help menu |

---

## 5. REST API Specification

The embedded web server provides the following endpoints:

- `GET /api/status`: Returns current state, active valve, timing, and parameters in JSON format.
- `POST /api/cycle/start`: Initiates the sampling cycle.
- `POST /api/cycle/pause`: Pauses active cycle.
- `POST /api/cycle/resume`: Resumes paused cycle.
- `POST /api/cycle/stop`: Terminates active cycle.
- `POST /api/cycle/config`: Updates timing and channel configuration (JSON payload).
- `POST /api/valve/open?channel=<1..12>`: Manually energizes a single valve.
- `POST /api/valve/close`: Closes all valves.
