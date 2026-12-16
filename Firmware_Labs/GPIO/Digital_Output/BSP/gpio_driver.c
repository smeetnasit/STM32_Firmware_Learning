
#include "gpio_driver.h"

/* Initialize the GPIO output */
void GPIO_Driver_Init(void)
{
    HAL_GPIO_WritePin(LED_TEST_GPIO_Port,
                      LED_TEST_Pin,
                      GPIO_PIN_RESET);
}

/* Set GPIO output HIGH */
void GPIO_Driver_Set(void)
{
    HAL_GPIO_WritePin(LED_TEST_GPIO_Port,
                      LED_TEST_Pin,
                      GPIO_PIN_SET);
}

/* Set GPIO output LOW */
void GPIO_Driver_Reset(void)
{
    HAL_GPIO_WritePin(LED_TEST_GPIO_Port,
                      LED_TEST_Pin,
                      GPIO_PIN_RESET);
}

/* Toggle GPIO output state */
void GPIO_Driver_Toggle(void)
{
    HAL_GPIO_TogglePin(LED_TEST_GPIO_Port,
                       LED_TEST_Pin);
}
