# LAB 03 – LED Blinking and Breathing Effect

## 1. Overview

This lab focuses on GPIO input handling and LED brightness control using the STM32F411 microcontroller.

The system uses two push buttons to control the LED operating modes:

- Change Button: Changes the LED blinking duty cycle.
- Breathe Button: Activates a smooth LED breathing effect while the button is held.
- LED Output: Displays the blinking and breathing effects.

The PWM signal is generated using TIM2 Channel 1, configured through direct register access.

## 2. Objectives

- Configure GPIO pins as digital inputs and alternate-function outputs.
- Read and process push button states.
- Generate PWM signals using the STM32 hardware timer.
- Control LED brightness through duty-cycle adjustment.
- Implement periodic LED blinking.
- Generate a breathing effect using a sine-like lookup table.
- Switch between operating modes based on button input.

## 3. Operating Principle

### 3.1. Default Mode – LED Blinking

When the system starts, the LED blinks at a frequency of 2 Hz, corresponding to a period of 500 ms.

The initial duty cycle is 30%.

TIM2 is configured with:
- Prescaler (PSC): 15999
- Auto-reload register (ARR): 499
- PWM output: TIM2 Channel 1

With a 16 MHz timer clock, the timer counter frequency is 1 kHz, resulting in a PWM period of 500 ms.

### 3.2. Change Button – Duty Cycle Adjustment

Each press of the Change Button increases the duty cycle by 20%.

The duty cycle follows a circular sequence:

**30% → 50% → 70% → 90% → 10% → 30% → ...**

The program uses a lookup array:

`duty_tab[] = {30, 50, 70, 90, 10}`

The button is detected using a rising-edge check. A short delay of 30 ms is added for button debouncing.

### 3.3. Breathe Button – Breathing Effect

When the Breathe Button is pressed and held, the system switches to the breathing mode.

A predefined `SinTable` lookup table stores values approximating a sine waveform. These values are used to update the PWM duty cycle continuously.

- PWM frequency: Approximately 100 Hz.
- Timer prescaler (PSC): 15.
- Auto-reload register (ARR): 9999.
- Duty-cycle values: Read from `SinTable`.
- Update interval: Approximately 5 ms.

The program cycles through 192 samples of the lookup table to create a smooth increase and decrease in LED brightness.

When the Breathe Button is released, the system returns to the normal 2 Hz blinking mode and restores the previously selected duty cycle.

## 4. Hardware Connections

### 4.1. GPIO Pin Configuration

| Component | STM32F411 Pin | Function |
|---|---|---|
| Change Button | PA1 | Changes the LED blinking duty cycle |
| Breathe Button | PA2 | Activates the breathing effect while held |
| LED Output | PA15 | TIM2 Channel 1 PWM output |

### 4.2. Circuit Connections

**Inputs:**
- Change Button is connected to PA1 with a 10 kΩ pull-down resistor.
- Breathe Button is connected to PA2 with a 10 kΩ pull-down resistor.

**Output:**
- LED is connected to PA15 through a 470 Ω current-limiting resistor.
- PA15 is configured as Alternate Function 1 (AF1) for TIM2 Channel 1.

## 5. Software Implementation

The program uses a combination of STM32 HAL functions and direct register manipulation.

| Function / Component | Description |
|---|---|
| `SystemClock_Config()` | Configures the system clock using the internal 16 MHz HSI oscillator |
| `TIM2_PWM_Init()` | Configures TIM2 Channel 1 for PWM generation |
| `Mode_Blink()` | Configures PWM for 2 Hz LED blinking |
| `Mode_Breathe()` | Configures PWM for the breathing effect |
| `SinTable[]` | Stores predefined values for changing LED brightness |

## 6. Expected Results

After completing the lab:

- At startup, the LED blinks at 2 Hz with a 30% duty cycle.
- Each press of the Change Button changes the duty cycle according to the predefined sequence.
- Holding the Breathe Button produces a smooth breathing effect.
- Releasing the Breathe Button returns the LED to normal blinking mode.
- The previously selected blinking duty cycle is preserved after leaving breathing mode.

## 7. Conclusion

This lab provides practical experience with GPIO configuration, timer operation and PWM-based LED brightness control on the STM32F411.

By combining timer configuration, button input handling and a sine-like lookup table, the program implements both periodic LED blinking and a smooth breathing effect.
