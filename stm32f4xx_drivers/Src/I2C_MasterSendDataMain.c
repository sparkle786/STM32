/*
 * I2C_MasterSendDataMain.c
 *
 *  Created on: Dec 28, 2025
 *      Author: Abdal Hussain
 */
#include "stm32f407xx.h"
#define MASTER_SEND   0
/*
 * External Pull Up resistor Calc
 * Rp(Max)=Tr/0.8473*Cb)
 * =(1000*10-9)/(0.8473*400*10^12)=3Kohm
 */
#define SLAVE_ADDR   0x28
void delay(uint32_t nDelayParam)
{
	for(uint32_t i=0; i<nDelayParam;i++);
}
void I2C_GPIOInit()
{
	GPIO_Handle_t I2Cpins;
	I2Cpins.pGPIOx = GPIOB;
	I2Cpins.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_ALTFN;
	I2Cpins.GPIO_PinConfig.GPIO_PinAltFunMode = 4;
	I2Cpins.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_OD;
	I2Cpins.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_PIN_PU;
	I2Cpins.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;

	//SCL
	I2Cpins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_6;
	GPIO_Init(&I2Cpins);


	//SDA
	I2Cpins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_7;
	GPIO_Init(&I2Cpins);

}
I2C_Handle_t  I2Chandle;

void I2C_Inits()
{

	I2Chandle.pI2Cx=I2C1;
	I2Chandle.I2C_Config.I2C_ACKControl=I2C_ACK_ENABLE;
	I2Chandle.I2C_Config.I2C_DeviceAddress=SLAVE_ADDR;
	I2Chandle.I2C_Config.I2C_FmDutyCycle=I2C_FM_DUTY_2;
	I2Chandle.I2C_Config.I2C_SCLSpeed=I2C_SCL_SPEED_SM;
	I2C_Init(&I2Chandle);
}
int main()
{
	I2C_GPIOInit();
	I2C_Inits();
	GPIO_Handle_t GPIOBtn;
	GPIOBtn.pGPIOx=GPIOA;
	GPIOBtn.GPIO_PinConfig.GPIO_PinNumber=GPIO_PIN_NO_0;
	GPIOBtn.GPIO_PinConfig.GPIO_PinMode=GPIO_MODE_IN;
	GPIOBtn.GPIO_PinConfig.GPIO_PinSpeed=GPIO_SPEED_FAST;
	GPIOBtn.GPIO_PinConfig.GPIO_PinPuPdControl=GPIO_NO_PUPD ;//GPIO_PIN_PU->Activates internal pull up resistor(40kohm) GPIO_NO_PUPD;
	GPIO_PeriClockControl(GPIOA, ENABLE);
	GPIO_Init(&GPIOBtn);
	uint8_t some_Txdata[]="Hello Shifa!";
	uint8_t some_Rxdata[20]="";
	if(MASTER_SEND!=1)
		I2C_MasterReceiveData(&I2Chandle,some_Rxdata,strlen((char*)some_Rxdata),(uint8_t)SLAVE_ADDR);
	else
	{
		while(1)
		{   if(GPIO_ReadFromInputPin(GPIOA, GPIO_PIN_NO_0))
			{
				I2C_MasterSendData(&I2Chandle, some_Txdata, strlen((char*)some_Txdata), (uint8_t)SLAVE_ADDR);
				delay(50000/2);
			}
		}
	}
}

