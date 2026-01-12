/*
 * 001LEDToggle.c
 *
 *  Created on: May 26, 2025
 *      Author: Shifa
 */
//small change for testing Git
#include "stm32f407xx.h"
void delay(uint32_t nDelayParam)
{
	for(uint32_t i=0; i<nDelayParam;i++);
}
int main(void)
{
	GPIO_Handle_t GpioLed1,GpioLed2,GpioLed3,GpioLed4; //Refer User Manual for LED connection(Already present on board see what GPIO,Pin number to use)
	GpioLed1.pGPIOx=GPIOD;
	GpioLed1.GPIO_PinConfig.GPIO_PinNumber=GPIO_PIN_NO_12;
	GpioLed1.GPIO_PinConfig.GPIO_PinMode=GPIO_MODE_OUT;
	GpioLed1.GPIO_PinConfig.GPIO_PinSpeed=GPIO_SPEED_LOW;
	GpioLed1.GPIO_PinConfig.GPIO_PinOPType=GPIO_OP_TYPE_PP ;//GPIO_OP_TYPE_OD ;OPEN_DRAIN  GPIO_OP_TYPE_PP; //PUSH_PULL
	GpioLed1.GPIO_PinConfig.GPIO_PinPuPdControl=GPIO_PIN_PU;//GPIO_PIN_PU->Activates internal pull up resistor(40kohm) GPIO_NO_PUPD;
	GPIO_PeriClockControl(GPIOD, ENABLE);

	GpioLed2.pGPIOx=GPIOD;
	GpioLed2.GPIO_PinConfig.GPIO_PinNumber=GPIO_PIN_NO_13;
	GpioLed2.GPIO_PinConfig.GPIO_PinMode=GPIO_MODE_OUT;
	GpioLed2.GPIO_PinConfig.GPIO_PinSpeed=GPIO_SPEED_FAST;
	GpioLed2.GPIO_PinConfig.GPIO_PinOPType=GPIO_OP_TYPE_PP ;//GPIO_OP_TYPE_OD ;OPEN_DRAIN  GPIO_OP_TYPE_PP; //PUSH_PULL
	GpioLed2.GPIO_PinConfig.GPIO_PinPuPdControl=GPIO_PIN_PU ;//GPIO_PIN_PU->Activates internal pull up resistor(40kohm) GPIO_NO_PUPD;
	GPIO_PeriClockControl(GPIOD, ENABLE);

	GpioLed3.pGPIOx=GPIOD;
	GpioLed3.GPIO_PinConfig.GPIO_PinNumber=GPIO_PIN_NO_14;
	GpioLed3.GPIO_PinConfig.GPIO_PinMode=GPIO_MODE_OUT;
	GpioLed3.GPIO_PinConfig.GPIO_PinSpeed=GPIO_SPEED_FAST;
	GpioLed3.GPIO_PinConfig.GPIO_PinOPType=GPIO_OP_TYPE_PP ;//GPIO_OP_TYPE_OD ;OPEN_DRAIN  GPIO_OP_TYPE_PP; //PUSH_PULL
	GpioLed3.GPIO_PinConfig.GPIO_PinPuPdControl=GPIO_PIN_PU ;//GPIO_PIN_PU->Activates internal pull up resistor(40kohm) GPIO_NO_PUPD;
	GPIO_PeriClockControl(GPIOD, ENABLE);

	GpioLed4.pGPIOx=GPIOD;
	GpioLed4.GPIO_PinConfig.GPIO_PinNumber=GPIO_PIN_NO_15;
	GpioLed4.GPIO_PinConfig.GPIO_PinMode=GPIO_MODE_OUT;
	GpioLed4.GPIO_PinConfig.GPIO_PinSpeed=GPIO_SPEED_FAST;
	GpioLed4.GPIO_PinConfig.GPIO_PinOPType=GPIO_OP_TYPE_PP ;//GPIO_OP_TYPE_OD ;OPEN_DRAIN  GPIO_OP_TYPE_PP; //PUSH_PULL
	GpioLed4.GPIO_PinConfig.GPIO_PinPuPdControl=GPIO_NO_PUPD ;//GPIO_PIN_PU->Activates internal pull up resistor(40kohm) GPIO_NO_PUPD;
	GPIO_PeriClockControl(GPIOD, ENABLE);

	GPIO_Init(&GpioLed1);
	GPIO_Init(&GpioLed2);
	GPIO_Init(&GpioLed3);
	GPIO_Init(&GpioLed4);
	while(1)
	{
		delay(500000);
		GPIO_ToggleOutputPin(GPIOD,GPIO_PIN_NO_12);
		delay(500000);
		GPIO_ToggleOutputPin(GPIOD,GPIO_PIN_NO_13);
		delay(500000);
		GPIO_ToggleOutputPin(GPIOD,GPIO_PIN_NO_14);
		delay(500000);
		GPIO_ToggleOutputPin(GPIOD,GPIO_PIN_NO_15);
	}
	return 0;

}
