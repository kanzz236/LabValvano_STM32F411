# LAB 01 – Parity Check Using ARM Assembly

## 1. Overview

This lab implements a **Parity Check circuit** using ARM Assembly language on the STM32F411 microcontroller.

The system reads 3 digital inputs from logic switches (Key0, Key1, Key2) and controls an output LED based on the parity of the number of pressed switches.

- If the number of pressed switches is **odd**, the LED turns ON (logic 1).
- If the number of pressed switches is **even (including zero)**, the LED turns OFF (logic 0).

## 2. Hardware Connections

| Component | STM32 Pin | Description |
|---|---|---|
| Key0 | PA0 | Digital input, Pull-down 10 kΩ |
| Key1 | PA1 | Digital input, Pull-down 10 kΩ |
| Key2 | PA2 | Digital input, Pull-down 10 kΩ |
| LED | PC13 | Digital output, 470 Ω current-limiting resistor |

### Connection Diagram

- Three logic switches are connected to PA0, PA1, and PA2.
- Each input uses a 10 kΩ pull-down resistor to ensure a stable LOW state when the switch is not pressed.
- The output LED is connected to PC13 through a 470 Ω current-limiting resistor.

## 3. Operating Principle

The system determines the parity of three input bits using the XOR (Exclusive OR) operation.

The Boolean expression is:

```text
LED = Key0 XOR Key1 XOR Key2
```

XOR produces logic 1 when the number of input bits equal to 1 is odd. Otherwise, the output is logic 0.

### Truth Table

| Key2 | Key1 | Key0 | Number of pressed keys | LED |
|---|---|---|---|---|
| 0 | 0 | 0 | 0 (Even) | OFF |
| 0 | 0 | 1 | 1 (Odd) | ON |
| 0 | 1 | 0 | 1 (Odd) | ON |
| 0 | 1 | 1 | 2 (Even) | OFF |
| 1 | 0 | 0 | 1 (Odd) | ON |
| 1 | 0 | 1 | 2 (Even) | OFF |
| 1 | 1 | 0 | 2 (Even) | OFF |
| 1 | 1 | 1 | 3 (Odd) | ON |

## 4. ARM Assembly Requirements

The program must follow these restrictions:

- No conditional branch instructions are allowed, such as `BEQ`, `BNE`, `BGE`, etc.
- Only Boolean logic operations and bit-shift instructions are permitted for the parity calculation.
- Allowed instructions include:
  - `AND`: Bitwise AND
  - `ORR`: Bitwise OR
  - `EOR`: Bitwise XOR
  - `LSL`: Logical Shift Left
  - `LSR`: Logical Shift Right

The XOR operation (`EOR`) is the key instruction used to calculate the parity bit.

## 5. Expected Results

The LED output changes according to the number of pressed switches:

- 0 or 2 pressed switches: LED OFF.
- 1 or 3 pressed switches: LED ON.

All eight possible input combinations should produce the corresponding output shown in the truth table.

## 6. Conclusion

This lab demonstrates the implementation of a parity-check circuit using ARM Assembly on the STM32F411 microcontroller.

Through this exercise, the relationship between Boolean algebra and low-level processor instructions is explored. The XOR operation provides a simple and efficient way to determine whether the number of active inputs is odd or even.

The lab also reinforces the use of GPIO inputs and outputs, bitwise operations, and ARM Assembly programming without conditional branching instructions.
