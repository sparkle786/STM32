/*
 * stm32f407xx_gpio_driver.h
 *
 *  Created on: May 22, 2025
 *      Author: Shifa
 */

#ifndef INC_STM32F407XX_GPIO_DRIVER_H_
#define INC_STM32F407XX_GPIO_DRIVER_H_

#include "stm32f407xx.h"

typedef struct
{
	uint8_t GPIO_PinNumber;
	uint8_t GPIO_PinMode;  				//Possible values from @GPIO_PIN_MODES
	uint8_t GPIO_PinSpeed;				//Possible values from @GPIO_PIN_SPEED
	uint8_t GPIO_PinPuPdControl;		//Possible values from @GPIO_PIN_PUPD
	uint8_t GPIO_PinOPType;				//Possible values from @GPIO_PIN_
	uint8_t GPIO_PinAltFunMode;			//Possible values from @GPIO_PIN_MODES
}GPIO_PinConfig_t;

typedef struct
{
	GPIO_RegDef_t *pGPIOx; //This holds the base addr of gpio port to which the pin belongs
	GPIO_PinConfig_t GPIO_PinConfig;
}GPIO_Handle_t;

/*
 * @GPIO_PIN_NUMBERS
 * Gpio pin numbers
 */
#define GPIO_PIN_NO_0     0
#define GPIO_PIN_NO_1     1
#define GPIO_PIN_NO_2     2
#define GPIO_PIN_NO_3     3
#define GPIO_PIN_NO_4     4
#define GPIO_PIN_NO_5     5
#define GPIO_PIN_NO_6     6
#define GPIO_PIN_NO_7     7
#define GPIO_PIN_NO_8     8
#define GPIO_PIN_NO_9     9
#define GPIO_PIN_NO_10    10
#define GPIO_PIN_NO_11    11
#define GPIO_PIN_NO_12    12
#define GPIO_PIN_NO_13    13
#define GPIO_PIN_NO_14    14
#define GPIO_PIN_NO_15    15
/*@GPIO_PIN_MODES
 * GPIO pin possible modes
 * refer GPIOx_MODER Reg
 */
#define GPIO_MODE_IN            0  //input
#define GPIO_MODE_OUT           1  //output
#define GPIO_MODE_ALTFN         2  //alternate function
#define GPIO_MODE_ANALOG        3  //analog
#define GPIO_MODE_IT_FT         4  //interupt falling trigger
#define GPIO_MODE_IT_RT         5  //interupt rising trigger
#define GPIO_MODE_IT_RFT        6  //interupt rising falling trigger

/*configure output mode
 * refer GPIOx_OTYPER Reg
 */
#define GPIO_OP_TYPE_PP 		0  //push pull
#define GPIO_OP_TYPE_OD 		1  //Open drain

/*configure speed mode
 * refer GPIOx_OSPEEDR Reg
 */
#define GPIO_SPEED_LOW 			0
#define GPIO_SPEED_MEDIUM 		1
#define GPIO_SPEED_FAST 		2
#define GPIO_SPEED_HIGH 		3

/*configure pin pull up pull down
 * refer GPIOx_PUPDR Reg
 */
#define GPIO_NO_PUPD 				0
#define GPIO_PIN_PU 				1
#define GPIO_PIN_PD 				2


//APIs supported by this driver
//Peri Clk setup
void GPIO_PeriClockControl(GPIO_RegDef_t *pGPIOx,uint8_t EnorDi);

void GPIO_Init(GPIO_Handle_t *pGPIOHandle);
void GPIO_DeInit(GPIO_RegDef_t *pGPIOx);                   //Reset al1 Reg

uint8_t GPIO_ReadFromInputPin(GPIO_RegDef_t *pGPIOx,uint8_t PinNumber);
uint16_t ReadFromInputPort(GPIO_RegDef_t *pGPIOx); //return uint16 bcz 16 pins
void GPIO_WriteToOutputPin(GPIO_RegDef_t *pGPIOx,uint8_t PinNumber,uint16_t Value);
void GPIO_WriteToOutputPort(GPIO_RegDef_t *pGPIOx,uint8_t Value);
void GPIO_ToggleOutputPort(GPIO_RegDef_t *pGPIOx,uint8_t PinNumber);
void GPIO_ToggleOutputPin(GPIO_RegDef_t *pGPIOx,uint8_t PinNumber);
void GPIO_IRQInterruptConfig(uint8_t IRQNumber,uint8_t EnorDi);
void GPIO_IRQPriorityConfig(uint8_t IRQNumber,uint32_t IRQ_Priority);
void GPIO_IRQHandling(uint8_t PinNumber);

#endif /* INC_STM32F407XX_GPIO_DRIVER_H_ */


