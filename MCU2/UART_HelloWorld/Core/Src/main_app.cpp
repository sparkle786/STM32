/*
 * main_app.cpp
 *
 *  Created on: Jan 10, 2026
 *      Author: Abdal Hussain
 */



#include<iostream>
#include "main_app.h"
#include"string.h"
#include "stm32f407xx.h"
using namespace std;
UART_HandleTypeDef huart2;
void ErrorHandler()
{while(1);}
void SystemClockConfig()
{
}
void UART2_Init()
{
	huart2.Instance=USART2;
	huart2.Init.BaudRate=9600;
	huart2.Init.Mode=UART_MODE_TX_RX;
	huart2.Init.OverSampling=UART_OVERSAMPLING_16;
	huart2.Init.Parity=UART_PARITY_NONE;
	huart2.Init.StopBits=UART_STOPBITS_1;
	huart2.Init.WordLength=UART_WORDLENGTH_8B;
	huart2.Init.HwFlowCtl=UART_HWCONTROL_NONE;

	if(HAL_UART_Init(&huart2)!=HAL_OK)
	{
		ErrorHandler();
	}

}
int main()
{
	HAL_Init();
	SystemClockConfig();
	UART2_Init();
	const char *msg = "Water\r\n";
	if(HAL_UART_Transmit(&huart2,(uint8_t*)msg,strlen(msg),HAL_MAX_DELAY)!=HAL_OK)
	{
		ErrorHandler();
	}
	while(1);
	return 0;
}
