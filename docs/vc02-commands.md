# AI Thinker VC-02 Voice Commands & Page-Turning Sequence

## UART Protocol

The AI Thinker VC-02 communicates with the Arduino Uno over `SoftwareSerial(2, 3)` at **`9600` baud**. After the wake-up phrase activates listening mode, each recognized command transmits a 2-byte hex code.

| Voice Command | Byte 1 | Byte 2 | Function | System Response |
| :--- | :--- | :--- | :--- | :--- |
| `Forward` | `0xA1` | `0x90` | Move to next page position | Positions flip, tyre, and handle servos for right-to-left turning (`selectRight`) |
| `Backward` | `0xA1` | `0x91` | Move to previous page position | Positions flip, tyre, and handle servos for left-to-right turning (`selectLeft`) |
| `Turn` | `0xA0` | `0x90` | Single page turn | Executes one full `turnPage()` cycle |
| `Turn Five` | `0xA0` | `0x91` | Turn 5 pages sequentially | Runs `turnPage()` 5 times with `600 ms` delay between pages |
| `Turn Ten` | `0xA0` | `0x92` | Turn 10 pages sequentially | Runs `turnPage()` 10 times with `600 ms` delay between pages |
| `Holders Up` | `0xA0` | `0x95` | Release both holders | Raises both left and right holder servos to `UP` position |
| `Right Holder Up` | `0xA0` | `0x96` | Release right holder | Lifts right holder servo independently |
| `Left Holder Up` | `0xA0` | `0x97` | Release left holder | Lifts left holder servo independently |

## 7-Step Page Turning Sequence (`turnPage()`)

1. **Clamp Both Sides:** Left and right holder servos clamp down to secure the book.
2. **Release Turning Side:** The holder on the active turning side lifts up while the opposite side stays clamped.
3. **Lower Handle & Grip Page:** MG995 moves the handle down (`HANDLE_DOWN`) and the SG90 tyre servo rotates the adhesive rubber wheel (`TYRE_HOME` -> `TYRE_PICK`) to lift the top page.
4. **Elevate & Flip:** Handle rises by `45°` (`HANDLE_UP`) and the flip servo sweeps `0°` <-> `180°` to transfer the page across.
5. **Release & Settle:** The opposite holder lifts briefly so the flipped page settles cleanly onto the opposite stack.
6. **Re-clamp Holders:** Both holders clamp down to stabilize the newly turned page.
7. **Return Home:** Handle, tyre, and flip servos smoothly return to their home positions for the next command.
