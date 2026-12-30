# PWM LED Dimming – STM32

## 1. Project Overview

This project implements LED brightness control using Pulse Width Modulation (PWM) with the STM32C031C6 microcontroller.

An external pushbutton controls the LED brightness. While the button is pressed, brightness increases and decreases in 5% steps at 200 ms intervals.

## 2. Hardware Connections

### LED Connection

| Component | Connection |
|---|---|
| STM32 PA6 (D12) | 220Ω resistor |
| Resistor | LED Anode (+) |
| LED Cathode (-) | GND |

### Pushbutton Connection

| Component | Connection |
|---|---|
| STM32 PA1 | Pushbutton |
| Other button terminal | GND |
| Internal resistor | GPIO Pull-up |

**Button logic:**
- Released: HIGH (`GPIO_PIN_SET`).
- Pressed: LOW (`GPIO_PIN_RESET`).

## 3. GPIO Configuration

| Pin | Function | Configuration |
|---|---|---|
| PA6 | TIM3_CH1 | Alternate Function Push-Pull |
| PA1 | Pushbutton | GPIO Input with Pull-up |

PA6 is configured as the PWM output using TIM3 Channel 1.

## 4. Timer Configuration

The project uses TIM3 to generate a PWM signal.

| Parameter | Value |
|---|---:|
| Timer | TIM3 |
| Channel | Channel 1 |
| Timer Input Clock | 12 MHz |
| Prescaler | 11 |
| Counter Clock | 1 MHz |
| Auto-Reload Register (ARR) | 19999 |
| PWM Frequency | 50 Hz |
| PWM Period | 20 ms |
| PWM Mode | PWM Mode 1 |
| Output Polarity | High |

### Timer Calculations

**Step 1: Calculate the counter clock**

Timer input clock = 12,000,000 Hz

Prescaler = 11

Counter clock:

12,000,000 / (11 + 1) = 1,000,000 Hz

One timer count takes 1 microsecond.

**Step 2: Calculate the PWM period**

Required PWM frequency = 50 Hz

Period = 1 / 50 = 20 ms

Number of timer counts:

20 ms × 1,000 counts/ms = 20,000 counts

Therefore:

ARR = 20,000 - 1 = 19,999

## 5. PWM Duty Cycle and Brightness Control

The PWM duty cycle controls the average power delivered to the LED.

Brightness changes in steps of **5%**.

The sequence is:

0% → 5% → 10% → 15% → ... → 95% → 100% → 95% → ... → 5% → 0%

### CCR1 Calculation

The timer has 20,000 counts per PWM period.

CCR1 = (Brightness / 100) × 20,000

Simplified:

CCR1 = Brightness × 200

| Brightness | CCR1 | HIGH Time |
|---:|---:|---:|
| 0% | 0 | 0 ms |
| 5% | 1000 | 1 ms |
| 10% | 2000 | 2 ms |
| 15% | 3000 | 3 ms |
| 20% | 4000 | 4 ms |
| 25% | 5000 | 5 ms |
| 50% | 10000 | 10 ms |
| 75% | 15000 | 15 ms |
| 95% | 19000 | 19 ms |
| 100% | 20000 | 20 ms |

## 6. Button-Controlled Brightness Logic

The external pushbutton controls the brightness changes.

- When the button is pressed, brightness changes every 200 ms.
- Brightness increases by 5% until it reaches 100%.
- Direction then reverses and brightness decreases by 5%.
- At 0%, direction reverses again.
- When the button is released, the current brightness is maintained.
- Pressing the button again resumes the brightness sequence.

The program uses `HAL_GetTick()` for non-blocking timing instead of `HAL_Delay()`.

## 7. Simulation Results

The project was tested using the Wokwi STM32 Nucleo-C031C6 simulator.

**Simulation link:**

https://wokwi.com/projects/484856437685397505

### Test Results

- LED starts with 0% brightness.
- Pressing and holding the button starts brightness changes.
- Brightness increases and decreases in 5% steps.
- Brightness changes every 200 ms.
- Releasing the button stops brightness changes.
- The current brightness is maintained after release.
- Pressing again resumes the brightness sequence.

## 8. Logic Analyzer Verification

The PWM output was inspected using the Wokwi Logic Analyzer connected to PA6 (D12).

The captured waveform confirmed:

- PWM frequency: approximately 50 Hz.
- PWM period: approximately 20 ms.
- HIGH pulse width changes according to the duty cycle.
- The pulse width increases and decreases as brightness changes.

### Example at 10% Duty Cycle

- HIGH time = 2 ms.
- LOW time = 18 ms.
- Total period = 20 ms.

### Example at 50% Duty Cycle

- HIGH time = 10 ms.
- LOW time = 10 ms.
- Total period = 20 ms.

**Observation:** The LED's visual brightness in Wokwi was difficult to judge accurately, particularly at low duty cycles. The Logic Analyzer provided a more reliable way to verify the PWM signal.

## 9. Learning Outcomes

Through this exercise, the following concepts were practised:

- STM32 hardware timer configuration.
- Prescaler and auto-reload register calculations.
- PWM generation using TIM3 Channel 1.
- PWM frequency and duty-cycle calculations.
- Dynamically changing PWM duty cycle using CCR1.
- GPIO input with internal pull-up.
- Button-controlled brightness and direction logic.
- Non-blocking timing using `HAL_GetTick()`.
- PWM signal verification using a Logic Analyzer.

## 10. Conclusion

This project demonstrates how an STM32 hardware timer can generate a PWM signal to control LED brightness.

The pushbutton controls the brightness sequence in 5% steps, while TIM3 generates a continuous 50 Hz PWM signal.

The exercise provides practical experience with STM32 timers, PWM, GPIO and embedded firmware development.