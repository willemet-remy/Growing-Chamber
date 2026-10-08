# Growing Chamber PC Companion Application

A cross-platform Python desktop companion for the SENSE PCB V2 Valve Controller.

## Features

- **Dual Connectivity**: Connects to the ESP32 via direct USB Serial (COM port) or Wi-Fi (HTTP REST API).
- **Interactive UI**: Real-time visual manifold diagram of all 12 stations with animated status feedback.
- **Sampling Automation**: Start, pause, resume, and stop cyclic chamber sampling sequences.
- **Parameter Configuration**: Easily adjust flush time, sampling duration, rest delay, active chambers, and designated flush valve. Settings are synchronized and saved to the ESP32's onboard Flash memory (NVS).
- **Synchronized Data Logging**: Automatically logs timestamped switching events to CSV (`data/raw/campaign_<date>/`) with chamber IDs and durations, ready for merging with your Gas Analyser's raw output.
- **Scriptable CLI**: Includes `cli.py` for headless automation, scheduling, or integration with external measurement scripts.

## Installation

1. Install Python 3.9 or higher.
2. Install the required dependencies:

```bash
pip install -r requirements.txt
```

## Running the Desktop GUI

```bash
python gui_app.py
```

1. Select **USB Serial** and choose your ESP32's COM port, or select **Wi-Fi (REST)** and enter the controller's IP (default `http://192.168.4.1`).
2. Click **Connect**.
3. Adjust the timing parameters and active chambers in the **Cycle Configuration** card and click **Save & Upload Configuration**.
4. Click **Start Cycle** to begin automated sampling.

## Using the CLI

```bash
# Check current status
python cli.py --port COM3 status

# Start sampling cycle
python cli.py --port COM3 start

# Stop cycle and close all valves
python cli.py --port COM3 stop

# Manually open valve 5
python cli.py --port COM3 valve 5

# Close all valves manually
python cli.py --port COM3 valve 0

# Check status via Wi-Fi REST API
python cli.py --url http://192.168.4.1 status
```
