/*
 * stm32f407xx_rcc_driver.h
 *
 *  Created on: Jan 5, 2026
 *      Author: Abdal Hussain
 */

#ifndef INC_STM32F407XX_RCC_DRIVER_H_
#define INC_STM32F407XX_RCC_DRIVER_H_

#include "stm32f407xx.h"
//uint32_t RCC_GetPCLKValue(void);
uint32_t RCC_GetPCLK1Value(void);
uint32_t RCC_GetPCLK2Value(void);

#endif /* INC_STM32F407XX_RCC_DRIVER_H_ */
