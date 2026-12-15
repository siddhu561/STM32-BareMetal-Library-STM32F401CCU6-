/*
 ******************************************************************************
 * @file    GPIO.h
 * @brief   GPIO driver function declarations and definitions.
 *
 * @date    Dec 3, 2026
 * @author  Siddhu
 ******************************************************************************
 */

#ifndef INC_GPIO_H_
#define INC_GPIO_H_

/* Includes -----------------------------------------------------------------*/

#include "stm32f4xx.h"
#include <stdint.h>

/* GPIO Logic States --------------------------------------------------------*/

#define GPIO_HIGH       1U
#define GPIO_LOW        0U

/* GPIO Pin Modes -----------------------------------------------------------*/

#define GPIO_IN         0U
#define GPIO_OUT        1U
#define GPIO_AF         2U
#define GPIO_AN         3U

/* GPIO Pull-Up / Pull-Down Options -----------------------------------------*/

#define PU              1U
#define PD              2U

/* Function Prototypes ------------------------------------------------------*/

uint8_t GPIO_Init(GPIO_TypeDef *port, uint8_t pin, uint8_t mode);
uint8_t GPIO_SetAF(GPIO_TypeDef *port, uint8_t pin, uint8_t af);
uint8_t GPIO_Write(GPIO_TypeDef *port, uint8_t pin, uint8_t state);
uint8_t GPIO_Read(GPIO_TypeDef *port, uint8_t pin);
uint8_t GPIO_Toggle(GPIO_TypeDef *port, uint8_t pin);
uint8_t GPIO_Blink(GPIO_TypeDef *port, uint8_t pin, uint8_t delay,
                   uint8_t count);
uint8_t GPIO_Set_OD(GPIO_TypeDef *port, uint8_t pin);
uint8_t GPIO_Set_PUPD(GPIO_TypeDef *port, uint8_t pin, uint8_t state);

#endif /* INC_GPIO_H_ */
