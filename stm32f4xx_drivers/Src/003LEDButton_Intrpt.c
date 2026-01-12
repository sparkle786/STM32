/*
 * 001LEDToggle.c
 *
 *  Created on: May 26, 2025
 *      Author: Shifa
 */

#include "stm32f407xx.h"
#include <string.h>
void delay(uint32_t nDelayParam)
{
	for(uint32_t i=0; i<nDelayParam;i++);
}
int main(void)
{
	GPIO_Handle_t GpioLed1,GPIOBtn; //Refer User Manual for LED connection(Already present on board see what GPIO,Pin number to use)
	memset(&GpioLed1,0,sizeof(GpioLed1));
	memset(&GPIOBtn,0,sizeof(GPIOBtn));
	GpioLed1.pGPIOx=GPIOD;
	GpioLed1.GPIO_PinConfig.GPIO_PinNumber=GPIO_PIN_NO_12;
	GpioLed1.GPIO_PinConfig.GPIO_PinMode=GPIO_MODE_OUT;
	GpioLed1.GPIO_PinConfig.GPIO_PinSpeed=GPIO_SPEED_LOW;
	GpioLed1.GPIO_PinConfig.GPIO_PinOPType=GPIO_OP_TYPE_PP ;//GPIO_OP_TYPE_OD ;OPEN_DRAIN  GPIO_OP_TYPE_PP; //PUSH_PULL
	GpioLed1.GPIO_PinConfig.GPIO_PinPuPdControl=GPIO_NO_PUPD;//GPIO_PIN_PU->Activates internal pull up resistor(40kohm) GPIO_NO_PUPD;
	GPIO_PeriClockControl(GPIOD, ENABLE);
	GPIO_Init(&GpioLed1);
	GPIOBtn.pGPIOx=GPIOA;
	GPIOBtn.GPIO_PinConfig.GPIO_PinNumber=GPIO_PIN_NO_0;
	GPIOBtn.GPIO_PinConfig.GPIO_PinMode=GPIO_MODE_IT_RT;
	GPIOBtn.GPIO_PinConfig.GPIO_PinSpeed=GPIO_SPEED_FAST;
	GPIOBtn.GPIO_PinConfig.GPIO_PinPuPdControl=GPIO_PIN_PU ;//GPIO_PIN_PU->Activates internal pull up resistor(40kohm) GPIO_NO_PUPD;
	GPIO_PeriClockControl(GPIOA, ENABLE);
	GPIO_Init(&GPIOBtn);


	//IRQ CONFIGURTIONS
	GPIO_IRQPriorityConfig(IRQ_NO_EXTI0, 15);
	GPIO_IRQInterruptConfig(IRQ_NO_EXTI0, ENABLE);
	while(1);
	return 0;
}
void EXTI0_IRQHandler(void)
{
	GPIO_IRQHandling(GPIO_PIN_NO_0);
	delay(500000);
	GPIO_ToggleOutputPin(GPIOD,GPIO_PIN_NO_12);
}
