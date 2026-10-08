# Growing Chamber Gas-Exchange Automation (SENSE PCB V2.0)

[![Hardware: CERN-OHL-P v2](https://img.shields.io/badge/Hardware-CERN--OHL--P%20v2-blue.svg)](LICENSE)
[![Software: CC0-1.0](https://img.shields.io/badge/Software-CC0--1.0%20Public%20Domain-lightgrey.svg)](LICENSE)
[![Hardware: SENSE PCB V2.0](https://img.shields.io/badge/Hardware-SENSE%20PCB%20V2.0-brightgreen.svg)](hardware/pcb/PCB_V2/)
[![PlatformIO ESP32](https://img.shields.io/badge/Firmware-ESP32%20%2F%20PlatformIO-green.svg)](firmware/)

An open-source hardware and software automation system for multi-chamber plant gas-exchange measurements. The system periodically routes air from multiple plant growing chambers into a shared high-precision gas analyser (\(\text{CO}_2\), \(\text{H}_2\text{O}\), \(\text{CH}_4\), \(\text{N}_2\text{O}\)), using a designated flush/control valve between measurements to prevent line contamination and maintain calibration zero.

![Hardware Assembly](assets/images/hardware-assembly-overview.jpeg)
*Figure 1: Complete hardware setup featuring SENSE PCB V2.0 and the 12-station SMC solenoid valve manifold.*

![PCB V2 3D Model](assets/images/pcb-v2.png)
*Figure 2: SENSE PCB V2.0 3D Rendering.*

---

## Measurement Concept & Gas Routing

Single-analyzer setups require deterministic multiplexing. The controller selects one chamber line at a time, energizes the corresponding manifold valve, and flushes the lines before sampling to eliminate pneumatic dead-volume memory effects:

```text
Growing Chamber 1 ──┐
Growing Chamber 2 ──┼──> [ SMC VV100 MANIFOLD ] ──> Sampling Pump ──> Gas Analyser
      ...         ──┤           ▲
Growing Chamber 7 ──┤           │ (I2C / Low-side MOSFETs)
Flush / Ref Line  ──┘   [ SENSE PCB V2.0 ]
                                ▲
                                │ (I2C / Serial / Wi-Fi)
                        [ Arduino Nano ESP32 ]
                                ▲
                        ┌───────┴───────┐
                        │               │
                 Embedded Web UI   PC Companion App
               (192.168.4.1 AP)   (CSV Data Logger)
```

### Flush Between Every Chamber
To eliminate cross-chamber contamination:
$$\text{Flush} \longrightarrow \text{Chamber 1} \longrightarrow \text{Flush} \longrightarrow \text{Chamber 2} \longrightarrow \text{Flush} \longrightarrow \dots \longrightarrow \text{Rest} \longrightarrow \text{Repeat}$$

See [the Gas Sampling Guide](docs/gas-sampling-guide.md) for flow calculations, purge timings, and analyzer calibration guidelines.

---

## User Interfaces

This system provides two independent, feature-complete control interfaces:

### 1. Embedded Web Dashboard (Zero Installation)
The ESP32 firmware hosts a standalone, responsive web application served directly from flash memory.
- **Wi-Fi Access Point**: Connect directly to `GrowingChamber-Valves` (no local router or internet needed).
- **Web Address**: Open `http://192.168.4.1/` in any browser on a phone, tablet, or laptop.
- **Visual Manifold**: Real-time interactive 12-station schematic showing energized valves with LED animations.
- **Live Cycle Monitor**: Large countdown clock, phase label, round number, and active chamber indicator.
- **Controls**: Start, Pause, Resume, Emergency Stop, and manual valve toggle testing with single-valve interlock.
- **Flash Persistence**: Timings and chamber configurations save to ESP32 Flash (NVS) and persist across power cycles.
- **Event Logging**: Built-in event table with one-click **Export CSV** download.

### 2. Python Desktop Companion (`software/pc_app/`)
A cross-platform desktop application designed for laboratory PCs connected via USB Serial or Wi-Fi:
- **Synchronized Data Logging**: Automatically logs timestamped switching events directly to `data/raw/` in CSV format, ready for timestamp correlation with your gas analyzer's raw output.
- **Interactive GUI**: Full graphical control panel (`python gui_app.py`).
- **Command-Line Interface (CLI)**: Scriptable headless CLI (`python cli.py --port COM3 start`) for batch runs and scheduling.

See [the Software & UI Guide](docs/software-guide.md) for full instructions.

---

## Hardware Overview: SENSE PCB V2.0

> [!IMPORTANT]
> **Active Hardware Revision**: `hardware/pcb/PCB_V2/` is the active, verified production revision. `PCB_V1/` is preserved as a legacy prototype.

- **Microcontroller**: Arduino Nano ESP32 (or ESP32-S3 / DevKit).
- **I/O Expander**: Microchip MCP23017-E/ML (QFN-28) over I²C (`0x20` to `0x27`, set via onboard DIP switch).
- **12 Actuator Outputs**: AO3400A N-channel MOSFETs (30V, 5.7A rating) switching low-side ground.
- **Inductive Suppression**: Dedicated Vishay B130-E3 Schottky flyback diodes per channel.
- **Indicators**: 12 surface-mount green LEDs for visual channel status.
- **Pneumatics**: Directly interfaces with 12-station **SMC VV100 series** valve manifolds.
  - *Current setup*: 8 stations populated (Valves 5–12) with 4 blanking plates (Valves 1–4).
  - Valve 5 is designated as the default Flush/Zero line; Valves 6–12 connect to Chambers 1–7.

See [Hardware Documentation](docs/hardware.md) for schematics, connector pinouts, and BOM details.

---

## Repository Structure

```text
Growing_chamber/
├── assets/images/              Photos, 3D renderings, and schematic illustrations
├── docs/
│   ├── hardware.md             PCB V2 schematic, pinout, wiring, and assembly
│   ├── gas-sampling-guide.md   Pneumatic architecture, flushing strategy & analyzer sync
│   ├── software-guide.md       Firmware upload, Web Dashboard, and API reference
│   ├── git-clean-guide.md      Security guide for scrubbing history before going public
│   ├── data-management-plan.md Scientific data traceability plan
│   └── software-roadmap.md     Roadmap & development milestones
├── hardware/
│   ├── pcb/
│   │   ├── PCB_V2/             ★ ACTIVE production revision (KiCad, BOM, Gerbers)
│   │   └── PCB_V1/             Legacy prototype revision
│   └── cad/Fusion_360/         3D models for manifold mounts & brackets
├── firmware/                   ★ Production ESP32 firmware (PlatformIO)
│   ├── platformio.ini          Build configurations for Nano ESP32, S3, DevKit
│   ├── include/config.h        Hardware pinouts, default cycle timings & channels
│   └── src/                    State machine, valve manager, web server & CLI
├── software/
│   └── pc_app/                 ★ Python Desktop GUI, CLI & synchronized CSV logger
├── data/
│   ├── raw/                    Immutable analyser exports and controller event logs
│   ├── processed/              Derived and quality-controlled measurement sets
│   └── metadata/               Chamber maps and campaign run configurations
├── LICENSE                     Dual License: CERN-OHL-P v2 (Hardware) & CC0-1.0 (Software)
└── README.md
```

---

## Getting Started

### 1. Flash the ESP32 Firmware
Ensure [PlatformIO](https://platformio.org/) is installed, connect the ESP32 via USB-C, and run:

```powershell
# Build and upload to Arduino Nano ESP32
pio run -d firmware -e nanoesp32 --target upload

# Open Serial Monitor
pio device monitor -b 115200
```

### 2. Connect to the Web UI
1. Connect your computer or phone to Wi-Fi SSID **`GrowingChamber-Valves`**.
2. Open your browser and navigate to **`http://192.168.4.1/`**.
3. Verify valve operation and press **Start Cycle**.

### 3. Run the PC Companion App
```bash
cd software/pc_app
pip install -r requirements.txt
python gui_app.py
```

---

## Security Notice Before Making Public

> [!CAUTION]
> If this repository previously contained private credentials (such as institutional emails or Wi-Fi passwords) in earlier Git commits, simply modifying current files does not erase them from commit history.
>
> Please follow the step-by-step instructions in [Git History Sanitation Guide](docs/git-clean-guide.md) to purge secrets from your Git history before setting the GitHub repository to **Public**.

---

## Authors

- **Rémy Willemet** – *ILVO / Ghent University* – [remy.willemet@ilvo.vlaanderen.be](mailto:remy.willemet@ilvo.vlaanderen.be)
- **Rens Accou**

## License

This project utilizes separate licensing for hardware designs and software:

- **Hardware Designs** (`hardware/`): Licensed under the **[CERN Open Hardware Licence Version 2 - Permissive (CERN-OHL-P v2)](LICENSE)**.
  - Copyright © 2026 **Rémy Willemet**, **Rens Accou**.
- **Software & Firmware** (`firmware/`, `software/`, companion scripts): Dedicated to the **Public Domain** under **[Creative Commons CC0 1.0 Universal](LICENSE)** (or The Unlicense) with no copyright reserved.
