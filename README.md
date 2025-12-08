# Growing Chamber Gas Exchange System Automation

## Description
This project automates a growing chamber gas exchange system. The final aim is to create automated and flexible growing chamber units coupled with a gas analyzer system. The system supports multiple machines and growing units with flexible analyzing intervals.

## Repository Structure
```
├── src/                 # Main source code
│   ├── Blynk_Eduoram/  # Blynk IoT integration
│   ├── Blynk_Wifi/     # WiFi connectivity
│   └── MCP_test/       # MCP sensor testing
├── include/            # Project header files
├── lib/                # Custom libraries
├── test/               # Unit tests
├── Fusion 360/         # Hardware design files (PCB & 3D models)
└── platformio.ini      # PlatformIO configuration
```

## Hardware
- **Microcontroller**: Arduino Nano ESP32
- **PCB Design**: Available in `Fusion 360/` folder
- **Components**: See Fusion 360 project files for detailed BOM

## Features
- Automated gas exchange control
- WiFi connectivity via ESP32
- Blynk IoT integration for remote monitoring

## Getting Started

### Prerequisites
- PlatformIO (VSCode extension or CLI)
- Arduino Nano ESP32 board
- Required libraries (auto-installed via platformio.ini)

### Build & Upload
```sh
platformio run --target upload
```

### Monitor Serial Output
```sh
platformio device monitor
```

## Authors
- **Rémy Willemet** - Remy.Willemet@ilvo.vlaanderen.be
- **Rens Accou**

## License
MIT License - See LICENSE file for details

## Status
🚧 In Progress

