#ifndef __KEY_H
#define __KEY_H

#include "main.h"


#define LED1_ON()       HAL_GPIO_WritePin(GPIOA, GPIO_PIN_6, GPIO_PIN_RESET)
#define LED1_OFF()      HAL_GPIO_WritePin(GPIOA, GPIO_PIN_6, GPIO_PIN_SET)
#define LED1_TOGGLE()   HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_6)

#define LED2_ON()       HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, GPIO_PIN_RESET)
#define LED2_OFF()      HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, GPIO_PIN_SET)
#define LED2_TOGGLE()   HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_7)

void BSP_Init(void);


#endif // __KEY_H

