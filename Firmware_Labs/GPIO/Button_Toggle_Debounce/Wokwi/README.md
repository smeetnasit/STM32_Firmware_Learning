\# Wokwi Simulation – Button Toggle with Software Debouncing



\## Overview



This simulation demonstrates pushbutton-controlled LED toggling with software debouncing using the STM32 Nucleo-C031C6 board.



Each valid button press changes the LED state once. Holding the button does not cause repeated toggling.



\## Hardware Connections



| Component | STM32 Connection |

|---|---|

| External LED anode | PA0 through a 220Ω resistor |

| External LED cathode | GND |

| Pushbutton | PA1 |

| Other pushbutton connection | GND |



\## GPIO Configuration



| Pin | Mode | Configuration |

|---|---|---|

| PA0 | GPIO Output | Push-pull, no pull-up/pull-down |

| PA1 | GPIO Input | Internal pull-up enabled |



\## Button Logic



The pushbutton uses an internal pull-up resistor, so its logic is active-low:



\- Released: HIGH

\- Pressed: LOW



The firmware checks whether the input remains stable for 50 ms before accepting a state change.



Only a confirmed transition to the pressed state toggles the LED.



\## Expected Behaviour



| Action | LED Behaviour |

|---|---|

| Start simulation | OFF |

| First valid press | ON |

| Release button | Remains ON |

| Second valid press | OFF |

| Hold button for 3 seconds | Toggles only once |



\## Project Files



\- `diagram.json` – Circuit layout and component connections.

\- `code.c` – STM32 HAL simulation firmware.

\- `README.md` – Simulation documentation.



\## Learning Objectives



\- Understand active-low GPIO inputs.

\- Configure an internal pull-up resistor.

\- Read pushbutton states using STM32 HAL.

\- Understand mechanical switch bouncing.

\- Implement software debouncing using `HAL\_GetTick()`.

\- Toggle an LED once per valid button press.



\## Simulation Procedure



1\. Open the online Wokwi simulation.

2\. Start the simulation.

3\. Press the pushbutton and observe the LED.

4\. Release the button and check that the LED retains its state.

5\. Press the button again to toggle the LED OFF.

6\. Hold the button for 3 seconds and verify that the LED toggles only once.



\## Online Wokwi Simulation



\[Open Button Toggle with Software Debouncing – Wokwi](https://wokwi.com/projects/483581995355315201)



\## Conclusion



This exercise demonstrates reliable pushbutton input handling using GPIO and software debouncing on the STM32C031C6.

