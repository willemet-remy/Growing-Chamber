# SENSE PCB V2.0 - 12-Channel Valve Controller

**SENSE PCB V2.0** is the production board revision designed by Rémy Willemet for automated multi-chamber gas sampling.

## Key Features

- **12 Low-Side Actuator Channels**: Drives 24V DC solenoid valves up to 5.7A per channel via AO3400A N-channel MOSFETs.
- **Microchip MCP23017-E/ML I²C Expander**: QFN-28 footprint with hardware address selection (`0x20` to `0x27`) via onboard 3-position DIP switch.
- **Inductive Kickback Protection**: Dedicated Vishay B130-E3 Schottky flyback diodes on each channel.
- **Channel Indicators**: 12 green surface-mount LEDs providing visual confirmation of energized channels.
- **Microcontroller Interface**: 4-pin JST-XH connector carrying +3.3V, I²C SCL, I²C SDA, and GND. Compatible with Arduino Nano ESP32 and ESP32 DevKit boards.
- **Pneumatic Manifold**: Directly interfaces with 12-station SMC VV100 solenoid valve manifolds.

## File Manifest

- `PCB_V2.kicad_pro`: KiCad project configuration.
- `PCB_V2.kicad_sch`: Schematic design.
- `PCB_V2.kicad_pcb`: PCB layout and routing.
- `BOM.csv`: Detailed Bill of Materials including component values, footprints, and manufacturer part numbers.
- `PCB_V2.csv`: Pin and channel connection map.
- `Production/`: Complete Gerber and drill files ready for PCB manufacturing (JLCPCB, PCBWay, etc.).
- `Growing Chamber Library.kicad_sym`: Custom KiCad symbol library.
