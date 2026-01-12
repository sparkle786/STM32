/*
 * it.c
 *
 *  Created on: Jan 10, 2026
 *      Author: Abdal Hussain
 */

#include "main_app.h"
void SysTick_Handler()
{
	HAL_IncTick();
	HAL_SYSTICK_IRQHandler();
}

