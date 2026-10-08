# Hardware Documentation: SENSE PCB V2.0

## System Architecture Overview

The **SENSE PCB V2.0** is an automated actuator board engineered to control pneumatic solenoid valves for gas sampling systems in plant growth chambers. It interfaces an ESP32 microcontroller (e.g., Arduino Nano ESP32) with a 12-channel valve manifold using an I²C bus expander and dedicated MOSFET low-side drivers.

![PCB V2 3D Model](../assets/images/pcb-v2.png)
*Figure 1: SENSE PCB V2.0 3D Rendering.*

![Hardware Assembly](../assets/images/hardware-assembly-overview.jpeg)
*Figure 2: Complete hardware assembly: PCB V2 coupled with 12-station SMC valve manifold.*

---

## Technical Specifications

| Parameter | Specification | Notes |
| :--- | :--- | :--- |
| **Board Revision** | SENSE PCB V2.0 | Designed by Rémy Willemet |
| **Microcontroller Interface** | 4-pin JST-XH (3.3V, SCL, SDA, GND) | Compatible with Arduino Nano ESP32, ESP32-S3 |
| **I/O Expander** | Microchip MCP23017-E/ML (QFN-28) | 16-bit I²C expander |
| **I²C Addresses** | `0x20` to `0x27` | Configurable via 3-position onboard DIP switch |
| **Output Channels** | 12 Independent Low-Side Drivers | JST-XH 2-pin connectors (XH1 to XH12) |
| **Switching Transistor** | Alpha & Omega AO3400A (SOT-23) | N-Channel MOSFET (30V, 5.7A, \(R_{DS(on)} < 30\,\text{m}\Omega\)) |
| **Inductive Protection** | Vishay B130-E3 Schottky Diodes (SMA) | 30V, 1A flyback suppression per channel |
| **Visual Indicators** | 12 Channel LEDs (D14–D25) + Power LED | Surface-mount LEDs indicating active energized channels |
| **Actuator Power Supply** | 24V DC via JST-XH 2-pin connector (`J2`) | Dedicated high-current rail for solenoid coils |
| **Valve Manifold** | SMC VV100 Series (12 Stations) | 24VDC solenoids, 8 populated + 4 blanking plates |

---

## Pinout and Connector Reference

### MCU Header (`J3`) - 4-Pin JST-XH
Connects the ESP32 microcontroller to the MCP23017 expander:
- **Pin 1 (3V)**: +3.3V logic supply from ESP32
- **Pin 2 (SCL)**: I²C Clock line (pulled up on controller)
- **Pin 3 (SDA)**: I²C Data line (pulled up on controller)
- **Pin 4 (GND)**: Common ground reference

### Power Header (`J2`) - 2-Pin JST-XH
Supplies power for solenoid actuation:
- **Pin 1 (GND)**: 24V Power Supply Ground (tied to board ground plane)
- **Pin 2 (24V)**: +24V DC Power Supply Input

### Channel Outputs (`JST XH1` to `JST XH12`)
Each output connector provides:
- **Pin 1 (+24V)**: Constant +24V rail
- **Pin 2 (DRAIN)**: Switched to ground by the channel MOSFET when energized

---

## MCP23017 Channel Mapping

The 12 channels are mapped across the two 8-bit ports of the MCP23017:

| Channel | Connector | Physical Pin | Port / Bit | Default Role in Manifold |
| :---: | :---: | :---: | :---: | :--- |
| **1** | JST XH1 | Pin 11 | GPB3 | Reserved / Blanking Plate |
| **2** | JST XH2 | Pin 10 | GPB2 | Reserved / Blanking Plate |
| **3** | JST XH3 | Pin 9 | GPB1 | Reserved / Blanking Plate |
| **4** | JST XH4 | Pin 8 | GPB0 | Reserved / Blanking Plate |
| **5** | JST XH5 | Pin 7 | GPA7 | **Flush / Reference Line (Zero Gas)** |
| **6** | JST XH6 | Pin 6 | GPA6 | **Growing Chamber 1** |
| **7** | JST XH7 | Pin 5 | GPA5 | **Growing Chamber 2** |
| **8** | JST XH8 | Pin 4 | GPA4 | **Growing Chamber 3** |
| **9** | JST XH9 | Pin 3 | GPA3 | **Growing Chamber 4** |
| **10** | JST XH10 | Pin 2 | GPA2 | **Growing Chamber 5** |
| **11** | JST XH11 | Pin 1 | GPA1 | **Growing Chamber 6** |
| **12** | JST XH12 | Pin 0 | GPA0 | **Growing Chamber 7** |

> [!NOTE]
> In the current hardware prototype, the SMC manifold has 8 valves installed on Stations 5 through 12, corresponding to MCP pins 7 down to 0 (Port A). Channels 1 to 4 are fitted with blanking plates for future expansion.

---

## I²C Address Selection (DIP Switch `SW2`)

The board includes a 3-position DIP switch connected to address pins A0, A1, and A2 of the MCP23017 with 100k\(\Omega\) pull-down resistors:

| Switch 1 (A0) | Switch 2 (A1) | Switch 3 (A2) | I²C Bus Address |
| :---: | :---: | :---: | :---: |
| OFF (0) | OFF (0) | OFF (0) | `0x20` (Default) |
| ON (1) | OFF (0) | OFF (0) | `0x21` |
| OFF (0) | ON (1) | OFF (0) | `0x22` |
| ON (1) | ON (1) | OFF (0) | `0x23` |
| OFF (0) | OFF (0) | ON (1) | `0x24` |
| ON (1) | OFF (0) | ON (1) | `0x25` |
| OFF (0) | ON (1) | ON (1) | `0x26` |
| ON (1) | ON (1) | ON (1) | `0x27` |

*The firmware automatically scans the I²C bus on startup to detect the active address dynamically.*

---

## Valve Wiring & Manifold Assembly

![Wiring Detail](../assets/images/hardware-pcb-valves-wiring.jpeg)
*Figure 3: Detailed view of valve wiring from JST-XH headers to solenoid coils.*

1. **Polarity**: Solenoid coils are non-polarized, but the flyback diode is polarized on the PCB. Ensure the wiring from the JST plug is securely crimped and seated.
2. **Flyback Suppression**: The onboard Schottky diodes (`D1`–`D12`) clamp inductive kickback spikes generated when the valve coil is de-energized, preventing MOSFET breakdown and MCU brownouts.
3. **Safety Mutual Exclusion**: The firmware enforces that **only one valve is energized at any given moment**. This prevents over-current draw on the 24V supply and eliminates cross-contamination between chambers.
