# Wokwi Simulation – Button Controlled LED

## 1. Overview

This project demonstrates how to control an external LED using a pushbutton connected to an STM32 Nucleo-C031C6 microcontroller.

The LED turns ON when the pushbutton is pressed and turns OFF when the button is released.

The circuit and firmware are tested using the Wokwi simulator.

## 2. Hardware Connections

| Component | STM32 Pin | Description |
|---|---|---|
| External LED (Anode) | PA0 | LED control output |
| External LED (Cathode) | GND | Ground connection |
| Pushbutton | PA1 | Digital input |
| Pushbutton (Other Terminal) | GND | Ground connection |
| Current-Limiting Resistor | 220 Ω | Connected in series with LED |

## 3. GPIO Configuration

| GPIO Pin | Mode | Configuration |
|---|---|---|
| PA0 | GPIO Output | Push-pull, no pull-up/pull-down |
| PA1 | GPIO Input | Internal pull-up enabled |

### Pushbutton Logic

The pushbutton uses an internal pull-up resistor.

- **Button released:** HIGH (Logic 1)
- **Button pressed:** LOW (Logic 0)

When the button is pressed, PA1 is connected to GND, so the input reads LOW.

## 4. Expected Behaviour

| User Action | LED State |
|---|---|
| System starts | OFF |
| Press and hold the pushbutton | ON |
| Release the pushbutton | OFF |

## 5. Project Files

| File Name | Description |
|---|---|
| `diagram.json` | Contains the Wokwi circuit layout and component connections. |
| `code.c` | Contains the simulator firmware source code. |
| `README.md` | Contains simulation details, hardware connections and instructions. |

## 6. Learning Objectives

1. Understand STM32 GPIO output configuration.
2. Read digital input from a pushbutton.
3. Understand internal pull-up resistors.
4. Understand active-low input logic.
5. Control an external LED using a pushbutton.
6. Understand the relationship between hardware connections and firmware.

## 7. Simulation Procedure

1. Open the Button LED Control project in Wokwi.
2. Start the simulation.
3. Press and hold the pushbutton.
4. Observe that the external LED turns ON.
5. Release the pushbutton.
6. Observe that the external LED turns OFF.

## 8. Online Wokwi Simulation

The circuit and firmware are available through the following online Wokwi project.

**Wokwi Project Link:**

https://wokwi.com/projects/483570221934759937

Open the link to access the interactive circuit and test the pushbutton-controlled LED behaviour.

## 9. Conclusion

This exercise demonstrates basic STM32 GPIO input and output operations. It also provides practical experience with pushbutton interfacing, internal pull-up resistors and active-low logic.

The simulation demonstrates how an external LED responds to the state of a pushbutton connected to the STM32 microcontroller.