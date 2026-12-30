# STM32 Firmware Learning

A hands-on embedded firmware learning repository focused on STM32 microcontrollers, Embedded C, GPIO, timers, PWM, and peripheral programming.

The goal of this repository is to build practical embedded software skills through independent projects, testing, simulation, and version control.

## Hardware and Development Tools

- **Microcontroller:** STM32C031C6
- **Development environment:** STM32CubeIDE
- **Configuration tool:** STM32CubeMX
- **Programming language:** Embedded C
- **Hardware simulation:** Wokwi
- **Version control:** Git and GitHub

## Firmware Labs

### 1. GPIO

| Project | Description | Source | Simulation |
|---|---|---|---|
| Digital Output | Basic GPIO output and LED control | [Source](Firmware_Labs/GPIO/Digital_Output/) | [Wokwi – to be added](#) |
| Button LED Control | Control an LED while a pushbutton is pressed | [Source](Firmware_Labs/GPIO/Button_LED_Control/) | [Wokwi](https://wokwi.com/projects/483570221934759937) |
| Button Toggle Debounce | Toggle an LED once per valid button press using software debouncing and an internal pull-up | [Source](Firmware_Labs/GPIO/Button_Toggle_Debounce/) | [Wokwi](https://wokwi.com/projects/483581995355315201) |
| Button Toggle Debounce – Pull-Down | Implement button toggling with an internal pull-down and active-HIGH logic | [Source](Firmware_Labs/GPIO/Button_Toggle_Debounce_PullDown/) | [Wokwi](https://wokwi.com/projects/484782019397997569) |

### 2. Timers and PWM

| Project | Description | Source | Simulation |
|---|---|---|---|
| PWM LED Dimming | Generate 50 Hz PWM and smoothly change LED brightness in 5% steps while a button is pressed | [Source](Firmware_Labs/Timers/PWM_LED_Dimming/) | [Wokwi](https://wokwi.com/projects/484856437685397505) |

## What I Implemented

I worked on the firmware logic, peripheral configuration, and simulation of these projects.

My implementation includes:

- Configuring STM32 GPIO pins as inputs and outputs.
- Controlling LEDs through GPIO.
- Reading pushbutton states.
- Understanding active-HIGH and active-LOW input logic.
- Configuring internal pull-up and pull-down resistors.
- Implementing software debouncing to prevent multiple toggles from a single press.
- Configuring TIM3 for PWM generation.
- Calculating timer prescaler, auto-reload, and compare values.
- Generating a 50 Hz PWM signal with a 20 ms period.
- Changing PWM duty cycle in 5% steps at 200 ms intervals.
- Using Wokwi to simulate and test firmware behaviour.
- Using Git and GitHub to track project development.

## Repository Structure

```text
STM32_Firmware_Learning/
├── Firmware_Labs/
│   ├── GPIO/
│   │   ├── Digital_Output/
│   │   ├── Button_LED_Control/
│   │   ├── Button_Toggle_Debounce/
│   │   └── Button_Toggle_Debounce_PullDown/
│   └── Timers/
│       └── PWM_LED_Dimming/
├── BSP/
├── Common/
├── Middleware/
├── Tests/
└── Documentation/
```

Each lab is maintained as an independent STM32CubeIDE project.

## Testing

Projects are built in STM32CubeIDE and tested using Wokwi where applicable.

**Note:** Wokwi simulation verifies firmware behaviour in a simulated environment. It does not replace testing on physical STM32 hardware.

## Learning Roadmap

Further topics planned for this repository:

- Timer and external interrupts
- Analog-to-Digital Conversion (ADC)
- UART, SPI, I2C, and CAN communication
- Direct Memory Access (DMA)
- Watchdog timers and fault handling
- FreeRTOS and real-time embedded systems
- Advanced firmware architecture and testing

## Repository Goal

Build a practical embedded firmware portfolio demonstrating understanding of STM32 peripherals, Embedded C programming, debugging, and structured firmware development.