/*
 * 001LEDToggle.c
 *
 *  Created on: May 26, 2025
 *      Author: Shifa
 */

#include "stm32f407xx.h"
void delay(uint32_t nDelayParam)
{
	for(uint32_t i=0; i<nDelayParam;i++);
}
int main(void)
{
	GPIO_Handle_t GpioLed , GPIOBtn; //Refer User Manual for LED connection(Already present on board see what GPIO,Pin number to use)
	GpioLed.pGPIOx=GPIOD;
	GpioLed.GPIO_PinConfig.GPIO_PinNumber=GPIO_PIN_NO_12;
	GpioLed.GPIO_PinConfig.GPIO_PinMode=GPIO_MODE_OUT;
	GpioLed.GPIO_PinConfig.GPIO_PinSpeed=GPIO_SPEED_FAST;
	GpioLed.GPIO_PinConfig.GPIO_PinOPType=GPIO_OP_TYPE_PP ;//GPIO_OP_TYPE_OD ;OPEN_DRAIN  GPIO_OP_TYPE_PP; //PUSH_PULL
	GpioLed.GPIO_PinConfig.GPIO_PinPuPdControl=GPIO_NO_PUPD ;//GPIO_PIN_PU->Activates internal pull up resistor(40kohm) GPIO_NO_PUPD;
	GPIO_PeriClockControl(GPIOD, ENABLE);
	GPIO_Init(&GpioLed);

	GPIOBtn.pGPIOx=GPIOA;
	GPIOBtn.GPIO_PinConfig.GPIO_PinNumber=GPIO_PIN_NO_0;
	GPIOBtn.GPIO_PinConfig.GPIO_PinMode=GPIO_MODE_IN;
	GPIOBtn.GPIO_PinConfig.GPIO_PinSpeed=GPIO_SPEED_FAST;
	GPIOBtn.GPIO_PinConfig.GPIO_PinPuPdControl=GPIO_NO_PUPD ;//GPIO_PIN_PU->Activates internal pull up resistor(40kohm) GPIO_NO_PUPD;
	GPIO_PeriClockControl(GPIOA, ENABLE);
	GPIO_Init(&GPIOBtn);
	while(1)
	{   if(GPIO_ReadFromInputPin(GPIOA, GPIO_PIN_NO_0))
		{
			GPIO_ToggleOutputPin(GPIOD,GPIO_PIN_NO_12);
			delay(50000/2);
		}
	}


	return 0;

}
