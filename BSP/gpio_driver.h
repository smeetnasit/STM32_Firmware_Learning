#ifndef GPIO_DRIVER_H
#define GPIO_DRIVER_H

#include "main.h"

/* Initialize the GPIO output */
void GPIO_Driver_Init(void);

/* Change the output state */
void GPIO_Driver_Toggle(void);

/* Set the output HIGH */
void GPIO_Driver_Set(void);

/* Set the output LOW */
void GPIO_Driver_Reset(void);

#endif /* GPIO_DRIVER_H */
