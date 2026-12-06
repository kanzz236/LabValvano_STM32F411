# LAB 02 – Distance, Rectangle Overlap and LCD Output

## 1. Overview

This lab focuses on implementing basic geometric calculations and displaying characters on an ST7735 TFT LCD using the STM32F411 microcontroller.

The program requires implementing three functions in C:

- `Distance()`: Calculates the distance between two points using one of three methods.
- `OverLap()`: Determines whether two rectangles overlap.
- `SayHello()`: Calls `LCD_OutChar()` seven consecutive times to display seven characters on the LCD.

## 2. Objectives

- Implement different distance calculation methods.
- Check whether two axis-aligned rectangles overlap.
- Understand how to output characters to an LCD.
- Configure and use SPI1 communication on the STM32F411.

## 3. Function Description

### 3.1. Distance()

Calculates the distance between two points:

- Point 1: `(x1, y1)`
- Point 2: `(x2, y2)`

The function can use one of the following methods:

**Square (Euclidean) Distance**

Calculates the straight-line distance between two points.

**Manhattan Distance**

Calculates the sum of the absolute differences between the two coordinates.

**ECE319K Distance**

Uses the maximum and minimum absolute coordinate differences to estimate the distance.

### 3.2. OverLap()

Checks whether two rectangles overlap.

Each rectangle is defined by:
- The coordinates of its bottom-left corner.
- Width `w`.
- Height `h`.

The function determines whether the two rectangles share any overlapping area.

### 3.3. SayHello()

Calls `LCD_OutChar()` seven consecutive times to display seven required characters on the ST7735 LCD.

This function demonstrates how to send character data to the LCD through the provided LCD driver.

## 4. Hardware Connections

### 4.1. ST7735 LCD Pin Configuration

| ST7735 Pin | STM32F411 Pin | Function |
|---|---|---|
| GND | GND | Common ground |
| VCC | 3.3V | Power supply and backlight |
| SCL | PA5 | SPI1 Clock (SCK) |
| SDA | PA7 | SPI1 MOSI data |
| RES | PA2 | LCD Reset |
| DC | PA3 | Data/Command selection |
| CS | PA4 | SPI Chip Select |

### 4.2. Connection Diagram

The ST7735 LCD communicates with the STM32F411 through SPI1.

- PA5 provides the SPI clock signal.
- PA7 transmits data to the LCD.
- PA2 controls the LCD reset.
- PA3 selects between command and data mode.
- PA4 controls the chip select signal.

## 5. Expected Results

After completing the lab:

- `Distance()` returns the distance between two given points according to the selected calculation method.
- `OverLap()` correctly identifies whether two rectangles overlap.
- `SayHello()` displays seven required characters on the ST7735 LCD.

## 6. Conclusion

This lab provides practice in C programming, coordinate-based calculations, geometric overlap detection, and SPI communication with an external LCD module.

It also introduces the use of an LCD driver to display character data on the STM32F411 platform.
