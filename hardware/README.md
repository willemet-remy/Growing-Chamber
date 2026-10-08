# Growing Chamber Hardware Directory

This directory contains the electronics (PCB) and mechanical (CAD) designs for the automated gas-sampling system.

## Directory Structure

- **`pcb/PCB_V2/`**: **Current active hardware revision (SENSE PCB V2.0)**.
  - Complete KiCad 7/8 schematic and layout files.
  - Production fabrication outputs (Gerbers, Excellon drill files).
  - Bill of Materials (BOM) with manufacturer part numbers and footprints.
  - 12-channel low-side switching with Schottky diode inductive clamping.
- **`pcb/PCB_V1/`**: **Legacy prototype revision (V1)**.
  - Preserved for design history and backward compatibility reference.
- **`cad/Fusion_360/`**:
  - Mechanical CAD files and 3D models for the SMC VV100 valve manifold assembly and mounting brackets.

---

## Hardware Revision Differences (V1 vs V2)

| Feature | PCB V1 (Prototype) | PCB V2 (Current Production) |
| :--- | :--- | :--- |
| **Channel Count** | 8 Channels | **12 Channels** (JST XH1–XH12) |
| **I/O Expander** | MCP23017 (DIP-28) | **MCP23017-E/ML (QFN-28)** |
| **Address Selection** | Hardwired | **3-Position DIP Switch (`SW2`)** |
| **Power Protection** | Basic | **Bulk Capacitors (C3, C4) + Individual Schottky Diodes (D1–D12)** |
| **Status LEDs** | Limited | **Individual LED per valve channel (D14–D25)** |
| **Manifold Integration**| Prototype valves | **SMC VV100 Series 12-station manifold** |
