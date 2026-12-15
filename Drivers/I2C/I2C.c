/*
 * I2c.c
 *
 *  Created on: Dec 15, 2026
 *      Author: Siddhu
 */
#include "stm32f4xx.h"
#include <stdint.h>
#include "I2C.h"


void I2C_Init(I2C_TypeDef I2Cx){

	int pin ;

	// enable clock access
	if(I2Cx==I2C1){
		pin = 1;
	}else if(I2Cx==I2C2){
		pin = 2 ;
	}else if(I2cx==I2C3){
		pin = 3 ;
	}else return 0;

	RCC->APB1ENR |=(1U << pin);

	I2Cx->CR1 |= SRESET;

	I2Cx->CR1 &= ~SRESET;

	// set perif clk frequency

	I2Cx->CR2 |= (16<<0);

	// set a clk divider

	I2Cx->CCR |= (80U<<0);

	I2Cx->TRISE = SD_TRISE;

	I2Cx->CR1 |= (1U << 0);





}
