/*
 * I2C_MasterSendDataMainIT.c
 *
 *  Created on: Jan 2, 2026
 *      Author: Abdal Hussain
 */

#include "stm32f407xx.h"
/*
 * External Pull Up resistor Calc
 * Rp(Max)=Tr/0.8473*Cb)
 * =(1000*10-9)/(0.8473*400*10^12)=3Kohm
 */
#define SLAVE_ADDR   0x28
//Flag variable
uint8_t rxComplt = RESET;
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
	I2Chandle.I2C_Config.I2C_DeviceAddress=0x6;
	I2Chandle.I2C_Config.I2C_FmDutyCycle=I2C_FM_DUTY_2;
	I2Chandle.I2C_Config.I2C_SCLSpeed=I2C_SCL_SPEED_SM;

	I2C_Init(&I2Chandle);

}
uint8_t some_data=0;
void I2C1_EV_IRQHandler(void) //Taken from Startup.s
{
	I2C_EV_IRQHandling(&I2Chandle);
}
void I2C1_ER_IRQHandler(void) //Taken from Startup.s
{
	I2C_ER_IRQHandling(&I2Chandle);
}
void I2C_ApplicationEventCallBack(I2C_Handle_t *pI2CHandle,uint8_t AppEv)
{
     if(AppEv == I2C_EV_TX_CMPLT)
     {
    	 printf("Tx is completed\n");
     }else if (AppEv == I2C_EV_RX_CMPLT)
     {
    	 printf("Rx is completed\n");
    	 rxComplt = SET;
     }else if (AppEv == I2C_ERROR_AF)
     {
    	 printf("Error : Ack failure\n");
    	 //in master ack failure happens when slave fails to send ack for the byte
    	 //sent from the master.
    	 I2C_CloseSendData(pI2CHandle);
    	 //generate the stop condition to release the bus
    	 I2C_StopControl(I2C1,ENABLE);
    	 //Hang in infinite loop
    	 while(1);
     }
}
int main(void)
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

	I2C_IRQInterruptConfig(IRQ_NO_I2C1_EV, ENABLE);
	I2C_IRQInterruptConfig(IRQ_NO_I2C1_ER, ENABLE);
	while(1)
	{   if(GPIO_ReadFromInputPin(GPIOA, GPIO_PIN_NO_0))
		{
		    some_data=0x51;
			while(I2C_MasterSendDataIT(&I2Chandle, &some_data, 1, SLAVE_ADDR,I2C_ENABLE_SR)!=I2C_READY);
			//while(I2C_MasterReceiveDataIT(&I2Chandle, &len, 1, SLAVE_ADDR,I2C_ENABLE_SR)!=I2C_READY);
			/*some_data=0x52;
			while(I2C_MasterSendDataIT(&I2Chandle, &some_data, 1, SLAVE_ADDR,I2C_ENABLE_SR)!=I2C_READY);*/
			//while(I2C_MasterReceiveDataIT(&I2Chandle, &len, 1, SLAVE_ADDR,I2C_DISABLE_SR)!=I2C_READY);
			delay(50000/2);
		}
	}
}
