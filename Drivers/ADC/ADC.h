/*
 ******************************************************************************
 * @file    ADC.h
 * @brief   ADC driver function declarations.
 *
 * @date    Dec 7, 2026
 * @author  Siddhu
 ******************************************************************************
 */

#ifndef INC_ADC_H_
#define INC_ADC_H_

/* Includes -----------------------------------------------------------------*/

#include "stm32f4xx.h"
#include <stdint.h>

/* Function Prototypes ------------------------------------------------------*/

uint8_t ADC_Init(uint8_t channel);
uint8_t ADC_Start_Conversion(uint8_t channel);
uint8_t ADC_Start_Contionous_Conversion(uint8_t channel);
uint8_t ADC_Stop_Conversion(uint8_t channel);
uint16_t ADC_Read(uint8_t channel);

#endif /* INC_ADC_H_ */
