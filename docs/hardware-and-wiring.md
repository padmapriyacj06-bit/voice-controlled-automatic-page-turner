# Hardware and Wiring Guide

## Pin Configuration

| Module / Device | Controller | Pins Used | Purpose |
| :--- | :--- | :--- | :--- |
| AI Thinker VC-02 Voice Module | Arduino Uno | `D2` (`TX` -> RX), `D3` (`RX` -> TX) | Voice command communication (`SoftwareSerial` at `9600` baud) |
| MG995 Servo Motor (Main Handle) | Arduino Uno | `D10` (PWM) | Forward & backward positioning of the lifting assembly |
| SG90 Tyre Servo | Arduino Uno | `D9` (PWM) | Drives rubber wheel to lift a single page |
| SG90 Flip Servo | Arduino Uno | `D6` (PWM) | Flips lifted page to the opposite side |
| SG90 Left Holder Servo | Arduino Uno | `D8` | Holds and stabilizes pages on the left side |
| SG90 Right Holder Servo | Arduino Uno | `D7` | Holds and stabilizes pages on the right side |
| 7805 Voltage Regulator | Battery Pack | Input: Battery `OUT+`, `GND` | Regulates battery supply to stable `5V` |
| TP4056 Charging Module 1 | Battery 1 | `B+`, `B-` | Safe charging and protection for cell 1 |
| TP4056 Charging Module 2 | Battery 2 | `B+`, `B-` | Safe charging and protection for cell 2 |
| Battery Pack (`2 × 18650` Li-ion) | — | — | Portable `3.7V, 2200 mAh` cell power source |
| Servo Power Rail | 7805 Output | `5V`, `GND` | Supplies common power to all 5 servos |
| Arduino Power Input | 7805 Output | `5V`, `GND` | Powers Arduino Uno |
| VC-02 Power | 7805 Output | `5V`, `GND` | Powers voice recognition module |

## Calibration & Mechanical Notes

- **Common Ground:** Ensure the `GND` of the `7805` regulator, battery pack, Arduino Uno, VC-02 module, and all five servo motors are tied together.
- **Rubber Wheel Grip:** The SG90 tyre wheel uses a thin adhesive coating on the rubber surface to lift one page at a time without double-feeding thin paper.
- **Adjustable Stand:** Built on an adjustable foam-board frame (wood-finish exterior) with angular positioning and adjustable side support bars for varying book thicknesses and dimensions.
