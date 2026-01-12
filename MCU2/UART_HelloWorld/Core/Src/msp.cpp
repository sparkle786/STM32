/*
 * msp.cpp
 *
 *  Created on: Jan 10, 2026
 *      Author: Abdal Hussain
 */

#include "main_app.h"
#include "stm32f407xx.h"
void HAL_UART_MspInit(UART_HandleTypeDef *huart)
{
	//Low level inits
	GPIO_InitTypeDef gpio_uart;
	//1.enablr the clock
	__HAL_RCC_USART2_CLK_ENABLE();
	__HAL_RCC_GPIOA_CLK_ENABLE();

	//2.Do the pin Muxing

	gpio_uart.Pin=GPIO_PIN_2;
	gpio_uart.Mode=GPIO_MODE_AF_PP;
	gpio_uart.Pull=GPIO_PULLUP;
	gpio_uart.Speed=GPIO_SPEED_FREQ_HIGH;
	gpio_uart.Alternate=GPIO_AF7_USART2;
	HAL_GPIO_Init(GPIOA, &gpio_uart); //Tx

	gpio_uart.Pin=GPIO_PIN_3;
	HAL_GPIO_Init(GPIOA, &gpio_uart); //Rx

	//3.Enable the IRQ and Set up the priority (NVIC settings)
	HAL_NVIC_EnableIRQ(USART2_IRQn);
	HAL_NVIC_SetPriority(USART2_IRQn, 15, 0);
}

void HAL_MspInit(void)
{
//Here will do low level processor specific inits
	//1. set up priority grouping of arm cortex mx processor
	HAL_NVIC_SetPriorityGrouping(NVIC_PRIORITYGROUP_4);

	//2.enable the required system exceptions of the arm cortex mx
	SCB->SHCSR|=0x7<<16; //Refer Cortex M4 manual System control block(enabled usage falut,memeory fault and bus fault)

	//3.Configure the priority for the system exceptions
	HAL_NVIC_SetPriority(MemoryManagement_IRQn, 0, 0);
	HAL_NVIC_SetPriority(BusFault_IRQn, 0, 0);
	HAL_NVIC_SetPriority(UsageFault_IRQn, 0, 0);

}

