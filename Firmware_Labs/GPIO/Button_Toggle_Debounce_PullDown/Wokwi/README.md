# Button Toggle Debounce – Pull-Down Configuration

## Overview

This project demonstrates pushbutton-controlled LED toggling using an STM32C031C6 microcontroller.

The button input uses an **internal pull-down resistor**, and software debouncing ensures that each valid button press toggles the LED only once.

## Hardware Configuration

| Component | STM32 Pin | Configuration |
|---|---|---|
| LED | PA0 | GPIO Output |
| Pushbutton | PA1 | GPIO Input with Pull-Down |

## Hardware Connections

### LED
- PA0 → 220Ω current-limiting resistor → LED anode (+).
- LED cathode (−) → GND.

### Pushbutton
- One side of the pushbutton → PA1.
- Opposite side → 3.3V.
- Internal pull-down resistor enabled in STM32 GPIO configuration.

## GPIO Configuration

**PA0 – LED**
- Mode: GPIO Output Push-Pull
- Pull: No Pull-up / Pull-down
- Speed: Low

**PA1 – Button**
- Mode: GPIO Input
- Pull: Pull-Down

## Pull-Down Logic

The internal pull-down resistor keeps the input LOW when the button is released.

| Button State | PA1 Logic | Behaviour |
|---|---|---|
| Released | LOW (0) | No toggle |
| Pressed | HIGH (1) | LED toggles after debounce |

This is an active-HIGH button configuration.

## Software Debouncing

Mechanical pushbuttons can produce multiple rapid electrical transitions when pressed or released. This is called switch bouncing.

The software uses a 50 ms debounce interval.

Main variables:

- `lastButtonState`: Previous raw button reading.
- `stableButtonState`: Last accepted stable button state.
- `currentButtonState`: Current GPIO reading.
- `lastDebounceTime`: Timestamp of the latest detected input change.
- `debounceDelay`: Required stable interval (50 ms).

### Algorithm

1. Read the button input.
2. Detect changes in the raw button state.
3. Record the time when a change occurs.
4. Wait until the input remains unchanged for at least 50 ms.
5. Accept the new stable state.
6. Toggle the LED only when the stable state becomes HIGH.

## Expected Behaviour

1. LED starts OFF.
2. First valid button press turns the LED ON.
3. Releasing the button does not change the LED state.
4. Second valid press turns the LED OFF.
5. Holding the button does not cause repeated toggling.

## Learning Objectives

- Configure STM32 GPIO input and output pins.
- Understand internal pull-down resistors.
- Understand active-HIGH input logic.
- Implement software button debouncing.
- Use `HAL_GetTick()` for non-blocking time measurement.
- Use `HAL_GPIO_TogglePin()` to control LED state.

## Build and Testing

- IDE: STM32CubeIDE
- Microcontroller: STM32C031C6
- Build result: 0 errors, 0 warnings
- Simulation: Wokwi
## Online Wokwi Simulation

You can open and run the project simulation using the link below:

[Open Project in Wokwi](https://wokwi.com/projects/484782019397997569)

The simulation allows you to test the GPIO configuration and button-controlled LED behaviour without physical STM32 hardware.
## Conclusion

This exercise demonstrates reliable pushbutton input handling using an internal pull-down resistor and non-blocking software debouncing. It complements the pull-up configuration exercise and helps illustrate the difference between active-HIGH and active-LOW input logic.
