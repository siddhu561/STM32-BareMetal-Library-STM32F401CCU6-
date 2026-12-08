/*
 * SYSTICK.h
 *
 *  Created on: Dec 8, 2026
 *      Author: Siddhu
 */

#ifndef INC_SYSTICK_H_
#define INC_SYSTICK_H_

#include "GPIO.h"
#include "stm32f4xx.h"

#define SYSTICK_LOAD_VAL 16000
#define SYSTICK_CTRL_ENABLE (1U << 0)
#define SYSTICK_INTERNAL_CLK_SELECT (1U << 2)


void Delay_ms(uint32_t delay);

#endif /* INC_SYSTICK_H_ */
