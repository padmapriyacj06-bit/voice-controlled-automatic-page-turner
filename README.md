# Voice Controlled Automatic Page Turner

An offline, voice-controlled, servo-driven assistive reading device built with an **Arduino Uno** and **AI Thinker VC-02** voice recognition module, enabling hands-free book reading for physically challenged individuals and elderly users.

> **B.Tech Mini Project (2025–26)** — Department of Electronics and Communication Engineering, **NSS College of Engineering, Palakkad** (APJ Abdul Kalam Technological University, Kerala).

---

## Overview

Turning physical book pages requires manual dexterity that can be a barrier for individuals with paralysis, arthritis, muscular dystrophy, or limited hand mobility. This project provides a portable, battery-powered, fully offline assistive page-turning system mounted on an adjustable wooden/foam-board reading stand.

### Key Highlights

- **100% Offline Voice Control:** Uses the AI Thinker VC-02 module over UART (`9600` baud) — no Wi-Fi, cloud APIs, or smartphone required.
- **Bidirectional Page Turning:** Supports both forward and backward page-turning orientation (`Forward` / `Backward`), single-page turns, and multi-page jumps (`Turn Five`, `Turn Ten`).
- **Coordinated 5-Servo Mechanism:**
  - **1 × MG995 high-torque servo** positions the central handle assembly.
  - **1 × SG90 tyre servo** drives an adhesive-coated rubber wheel to lift a single page via controlled friction.
  - **1 × SG90 flip servo** sweeps the lifted page across to the opposite side.
  - **2 × SG90 holder servos** clamp and stabilize the left and right pages independently.
- **Portable Power Management:** Dual `18650` Li-ion cells (`3.7 V, 2200 mAh`), safe charging via `TP4056` modules, and a `7805` 5V voltage regulator.

---

## Hardware Prototype

| Hardware Prototype | Working Prototype (Top View) |
| :---: | :---: |
| ![Hardware Prototype](docs/images/prototype-overview.jpg) | ![Working Prototype](docs/images/prototype-working.jpg) |
| *Adjustable reading frame with servo holders, rubber wheel lifter, and VC-02 module* | *Prototype holding an open book during automated page turning* |

<p align="center">
  <img src="docs/images/prototype-side-view.jpg" alt="Side View Angular Positioning Setup" width="420" />
  <br />
  <em>Side view showing the multi-view angular positioning stand</em>
</p>

---

## System Architecture

```mermaid
flowchart TD
    TP[TP4056 Charging Modules] --> BAT[Battery Pack: 2 x 18650 Li-ion]
    BAT --> REG[7805 5V Voltage Regulator]
    REG -->|5V Power Rail| UNO[Arduino Uno - ATmega328P]
    REG -->|5V Power Rail| VC02[AI Thinker VC-02 Voice Module]
    REG -->|5V Power Rail| SERVOS[Servo Power Rail]

    VC02 -->|UART Hex Codes - D2 RX / D3 TX| UNO

    UNO -->|D10 PWM| MG995[MG995 Handle Actuator]
    UNO -->|D9 PWM| TYRE[SG90 Tyre Wheel Servo]
    UNO -->|D6 PWM| FLIP[SG90 Flip Servo]
    UNO -->|D8| LH[SG90 Left Holder Servo]
    UNO -->|D7| RH[SG90 Right Holder Servo]
```

### Functional Layers

1. **Input Layer:** AI Thinker VC-02 activates via a wake-up word and streams 2-byte UART hex commands when a trained phrase is recognized.
2. **Control Layer:** Arduino Uno (`SoftwareSerial` on pins `D2`/`D3`) decodes incoming hex pairs and coordinates smooth servo trajectories (`smoothMove`).
3. **Actuation Layer:** MG995 handle servo and four SG90 servos execute clamping, lifting, flipping, and re-clamping sequences.
4. **Power Management Layer:** Dual 18650 Li-ion cells charged via TP4056 modules and regulated to `5V` through a `7805` regulator.
5. **Mechanical Layer:** Adjustable angular reading frame with side supports accommodating books of varying sizes and thicknesses.

---

## Supported Voice Commands

| Voice Command | Hex Code | Firmware Handler | Action |
| :--- | :--- | :--- | :--- |
| **Forward** | `0xA1 0x90` | `selectRight()` | Aligns handle & tyre to turn forward (right-to-left) |
| **Backward** | `0xA1 0x91` | `selectLeft()` | Aligns handle & tyre to turn backward (left-to-right) |
| **Turn** | `0xA0 0x90` | `turnPage()` | Executes a single coordinated page-turn cycle |
| **Turn Five** | `0xA0 0x91` | `turnMultiplePages(5)` | Turns 5 pages sequentially |
| **Turn Ten** | `0xA0 0x92` | `turnMultiplePages(10)` | Turns 10 pages sequentially |
| **Holders Up** | `0xA0 0x95` | Both holder servos up | Releases both page holders simultaneously |
| **Right Holder Up** | `0xA0 0x96` | Right holder servo up | Lifts the right page holder independently |
| **Left Holder Up** | `0xA0 0x97` | Left holder servo up | Lifts the left page holder independently |

See [docs/vc02-commands.md](docs/vc02-commands.md) for UART protocol details and the 7-step page-turning sequence.

---

## Circuit & Pin Configuration

![System Circuit Diagram](docs/images/circuit-diagram.png)

| Module / Servo | Arduino Uno Pin | Role |
| :--- | :--- | :--- |
| AI Thinker VC-02 `TX` | `D2` (`SoftwareSerial RX`) | Receives voice command hex codes |
| AI Thinker VC-02 `RX` | `D3` (`SoftwareSerial TX`) | Serial TX to VC-02 module |
| SG90 Flip Servo | `D6` (PWM) | Flips the lifted page across |
| SG90 Right Holder Servo | `D7` | Stabilizes pages on the right side |
| SG90 Left Holder Servo | `D8` | Stabilizes pages on the left side |
| SG90 Tyre Servo | `D9` (PWM) | Drives rubber wheel to lift a single page |
| MG995 Handle Servo | `D10` (PWM) | Positions the lifting handle assembly |

Full wiring and bill of materials are available in [docs/hardware-and-wiring.md](docs/hardware-and-wiring.md) and [hardware/bill-of-materials.csv](hardware/bill-of-materials.csv).

---

## Repository Structure

```text
voice-controlled-automatic-page-turner/
├── firmware/
│   └── voice_controlled_page_turner/
│       └── voice_controlled_page_turner.ino   # Arduino Uno control firmware
├── docs/
│   ├── images/
│   │   ├── circuit-diagram.png                # System circuit schematic
│   │   ├── prototype-overview.jpg             # Hardware prototype front view
│   │   ├── prototype-working.jpg              # Working prototype with open book
│   │   └── prototype-side-view.jpg            # Side view angular stand
│   ├── hardware-and-wiring.md                 # Pinout, power rail, and mechanical notes
│   └── vc02-commands.md                       # UART hex command mapping & turn sequence
├── hardware/
│   └── bill-of-materials.csv                  # Complete hardware components list
├── .gitignore
└── README.md
```

---

## Getting Started

### Prerequisites

- **Arduino IDE** (1.8.x or 2.x) with standard built-in `Servo` and `SoftwareSerial` libraries
- **AI Thinker VC-02 Configuration Tool** to flash the custom offline voice commands and `9600` baud UART hex outputs (`A1 90`, `A1 91`, `A0 90`, `A0 91`, `A0 92`, `A0 95`, `A0 96`, `A0 97`)

### Flashing the Firmware

1. Clone this repository:
   ```bash
   git clone https://github.com/padmapriyacj06-bit/voice-controlled-automatic-page-turner.git
   ```
2. Open `firmware/voice_controlled_page_turner/voice_controlled_page_turner.ino` in **Arduino IDE**.
3. Select **Board: Arduino Uno** and the appropriate **Port**.
4. Click **Upload** (disconnect VC-02 only if pins overlap during debugging; pins `D2`/`D3` use `SoftwareSerial`, leaving hardware `D0`/`D1` free for USB upload).
5. Power the servo rail from the regulated `5V` output (`7805` + `18650` battery pack) — avoid powering all 5 servos solely from USB.

---

## Test Summary

All 8 voice commands (`Forward`, `Backward`, `Turn`, `Turn Five`, `Turn Ten`, `Holders Up`, `Right Holder Up`, `Left Holder Up`) were verified under normal indoor conditions with consistent page-lifting, flipping, and holder stabilization.

---

## Future Scope

- Wireless control via Bluetooth/Wi-Fi mobile app
- Camera-based page-edge detection and page-number tracking
- Noise-robust AI voice assistant / smart home integration
- Expanded mechanical compatibility for a wider range of book dimensions and paper weights

---

## Authors

**Project Team (B.Tech ECE, 2025–26):**
- **Amjum Shareef A S**
- **Padmapriya C J**
- **Mofaq Asfar A**
- **Sivaraman P K**
