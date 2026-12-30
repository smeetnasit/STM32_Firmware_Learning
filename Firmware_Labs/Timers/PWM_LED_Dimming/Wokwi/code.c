
#include "stm32c0xx_hal.h"
#include <stdio.h>

TIM_HandleTypeDef htim3;


static void SystemClock_Config(void);
static void GPIO_Init(void);
static void TIM3_Init(void);
void Error_Handler(void);

int main(void)
{
    HAL_Init();

    SystemClock_Config();
    GPIO_Init();
    TIM3_Init();

/* Start PWM output on TIM3 Channel 1 */
HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1);
/* Brightness control variables */
uint32_t brightness = 0;
int8_t direction = 1;
uint32_t lastUpdateTime = 0;
const uint32_t updateInterval = 200;
uint32_t pulse = 0;

while (1)
{
    GPIO_PinState buttonState;
    buttonState = HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_1);

    /* Button pressed = LOW (internal pull-up) */
    if (buttonState == GPIO_PIN_RESET)
    {
        /* Update brightness every 200 ms */
        if ((HAL_GetTick() - lastUpdateTime) >= updateInterval)
        {
            lastUpdateTime = HAL_GetTick();

            /* Increase brightness */
            if (direction == 1)
            {
                brightness += 5;

                if (brightness >= 100)
                {
                    brightness = 100;
                    direction = -1;
                }
            }
            /* Decrease brightness */
            else
            {
                brightness -= 5;

                if (brightness == 0)
                {
                    direction = 1;
                }
            }

            /* Convert percentage to PWM compare value */
            pulse = brightness * 200;
printf("Brightness: %lu%%, Pulse: %lu\n", brightness, pulse);
            /* Update TIM3 Channel 1 */
            __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, pulse);
        }
    }
    else
    {
        /* Reset timing when button is released */
        lastUpdateTime = HAL_GetTick();
    }
  }
}

static void GPIO_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    /* Enable GPIOA clock */
    __HAL_RCC_GPIOA_CLK_ENABLE();

     /* PA6: PWM output for LED */
    GPIO_InitStruct.Pin = GPIO_PIN_6;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    GPIO_InitStruct.Alternate = GPIO_AF1_TIM3;

    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    /* Configure PA1 as input with pull-up */
GPIO_InitStruct.Pin = GPIO_PIN_1;
GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
GPIO_InitStruct.Pull = GPIO_PULLUP;
GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;

HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
}

static void TIM3_Init(void)
{
    TIM_OC_InitTypeDef config = {0};

    /* Enable TIM3 clock */
    __HAL_RCC_TIM3_CLK_ENABLE();

    /* Basic timer configuration */
    htim3.Instance = TIM3;
    htim3.Init.Prescaler = 11;
    htim3.Init.CounterMode = TIM_COUNTERMODE_UP;
    htim3.Init.Period = 19999;
    htim3.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    htim3.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;

    if (HAL_TIM_PWM_Init(&htim3) != HAL_OK)
    {
        Error_Handler();
    }

    /* Configure PWM channel 1 */
    config.OCMode = TIM_OCMODE_PWM1;
    config.Pulse = 0;
    config.OCPolarity = TIM_OCPOLARITY_HIGH;
    config.OCFastMode = TIM_OCFAST_DISABLE;

    if (HAL_TIM_PWM_ConfigChannel(&htim3, &config,TIM_CHANNEL_1) != HAL_OK)
    {
        Error_Handler();
    }
}

static void SystemClock_Config(void)
{
    RCC_OscInitTypeDef RCC_OscInitStruct = {0};
    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

    RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
    RCC_OscInitStruct.HSIState = RCC_HSI_ON;
    RCC_OscInitStruct.HSIDiv = RCC_HSI_DIV4;
    RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;

    if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
    {
        Error_Handler();
    }

    RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK |
                                  RCC_CLOCKTYPE_SYSCLK |
                                  RCC_CLOCKTYPE_PCLK1;

    RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
    RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
    RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;

    if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
    {
        Error_Handler();
    }
}

void Error_Handler(void)
{
    __disable_irq();

    while (1)
    {
    }
}
