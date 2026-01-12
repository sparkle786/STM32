/*
 * USART_TestAppMain.c
 *
 *  Created on: Jan 6, 2026
 *      Author: Abdal Hussain
 */

#include "stm32f407xx.h"
#define MASTER_SEND   0
extern void initialise_monitor_handles(void);
void delay(void)
{
	for(uint32_t i = 0 ; i < 500000/2 ; i ++);
}
void USART_GPIOInit()
{
	GPIO_Handle_t USARTpins;
	USARTpins.pGPIOx = GPIOB;
	USARTpins.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_ALTFN;
	USARTpins.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP;
	USARTpins.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_PIN_PU;
	USARTpins.GPIO_PinConfig.GPIO_PinAltFunMode = 7;
	USARTpins.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_HIGH;

	//TX
	USARTpins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_10;
	GPIO_Init(&USARTpins);

	//RX
	USARTpins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_11;
	GPIO_Init(&USARTpins);

}
USART_Handle_t  pUSARThandle;

void USART_Inits()
{
	pUSARThandle.pUSARTx=USART3;
	pUSARThandle.USART_Config.USART_Baud=USART_STD_BAUD_9600;
	pUSARThandle.USART_Config.USART_Mode=USART_MODE_TXRX;
	pUSARThandle.USART_Config.USART_NoOfStopBits=USART_STOPBITS_1;
	pUSARThandle.USART_Config.USART_ParityControl=USART_PARITY_DISABLE;
	pUSARThandle.USART_Config.USART_WordLength=USART_WORDLEN_8BITS;
	pUSARThandle.USART_Config.USART_HWFlowControl=USART_HW_FLOW_CTRL_NONE;
	USART_Init(&pUSARThandle);
}
int main()
{
	USART_GPIOInit();
	USART_Inits();
	uint8_t some_Rxdata[13]="0";
	initialise_monitor_handles();
	printf("USART Waiting\r\n");
	USART_ReceiveData(&pUSARThandle,&some_Rxdata,sizeof(some_Rxdata));
	for(;;);
}
