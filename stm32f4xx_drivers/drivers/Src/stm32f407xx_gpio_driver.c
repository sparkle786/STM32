/*
 * stm32f407xx_gpio_driver.c
 *
 *  Created on: May 22, 2025
 *      Author: Shifa
 */
#include "stm32f407xx_gpio_driver.h"

/************************************************************************
 * @fn              -    GPIO_PeriClockControl
 * @breif           -    This Function enables or disables peripheral clock for given GPIO port
 * @param[in]       -    base address of the gpio peripheral
 * @param[in]       -    ENABLE or DISABLE macors
 * @param[in]       -
 *
 *
 * @return          -   none
 *
 * @Note            -   none
 */
void GPIO_PeriClockControl(GPIO_RegDef_t *pGPIOx,uint8_t EnorDi)
{
	if(EnorDi == ENABLE)
	{
		if(GPIOA == pGPIOx)
		{
			GPIOA_PCLK_EN();
		}
		else if(GPIOB == pGPIOx)
		{
			GPIOB_PCLK_EN();
		}
		else if(GPIOC == pGPIOx)
		{
			GPIOC_PCLK_EN();
		}
		else if(GPIOD == pGPIOx)
		{
			GPIOD_PCLK_EN();
		}
		else if(GPIOE == pGPIOx)
		{
			GPIOE_PCLK_EN();
		}
		else if(GPIOF == pGPIOx)
		{
			GPIOF_PCLK_EN();
		}
		else if(GPIOG == pGPIOx)
		{
			GPIOG_PCLK_EN();
		}
		else if(GPIOH == pGPIOx)
		{
			GPIOH_PCLK_EN();
		}
		else if(GPIOI == pGPIOx)
		{
			GPIOI_PCLK_EN();
		}
	}
	else
	{
		if(GPIOA == pGPIOx)
		{
			GPIOA_PCLK_DI();
		}
		else if(GPIOB == pGPIOx)
		{
			GPIOB_PCLK_DI();
		}
		else if(GPIOC == pGPIOx)
		{
			GPIOC_PCLK_DI();
		}
		else if(GPIOD == pGPIOx)
		{
			GPIOD_PCLK_DI();
		}
		else if(GPIOE == pGPIOx)
		{
			GPIOE_PCLK_DI();
		}
		else if(GPIOF == pGPIOx)
		{
			GPIOF_PCLK_DI();
		}
		else if(GPIOG == pGPIOx)
		{
			GPIOG_PCLK_DI();
		}
		else if(GPIOH == pGPIOx)
		{
			GPIOH_PCLK_DI();
		}
		else if(GPIOI == pGPIOx)
		{
			GPIOI_PCLK_DI();
		}
	}
}
/************************************************************************
 * @fn              -    GPIO_Init
 * @breif           -    Init GPIO pins and set config modes, Pull-up pull-Down modes.
 * @param[in]       -
 * @param[in]       -
 * @param[in]       -
 *
 *
 * @return          -
 *
 * @Note            -
 */
void GPIO_Init(GPIO_Handle_t *pGPIOHandle)
{
	GPIO_PeriClockControl(pGPIOHandle->pGPIOx,ENABLE);
	uint32_t temp=0;
	//1. Configure the mode os GPIO pin
	if(pGPIOHandle->GPIO_PinConfig.GPIO_PinMode<=GPIO_MODE_ANALOG)//Non intreupt
	{
		temp=pGPIOHandle->GPIO_PinConfig.GPIO_PinMode<<(2*pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber); //GPIO_MODEX_Reg
		pGPIOHandle->pGPIOx->MODER &=~(0x3<<pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
		pGPIOHandle->pGPIOx->MODER|=temp;
		temp=0;
	}
	else
	{
		//Intrupt
		if(pGPIOHandle->GPIO_PinConfig.GPIO_PinMode==GPIO_MODE_IT_FT)
		{
			//Configure FTSR Falling trigger
			EXTI->FTSR|=(1<<pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
			//clear corresponding rtsr bit
			EXTI->RTSR &= ~(1<<pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
		}
		else if(pGPIOHandle->GPIO_PinConfig.GPIO_PinMode==GPIO_MODE_IT_RT)
		{
			//Configure RTSR Rising trigger
			EXTI->RTSR|=(1<<pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
			//clear corresponding FTSR bit
			EXTI->FTSR &= ~(1<<pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
		}
		else if(pGPIOHandle->GPIO_PinConfig.GPIO_PinMode==GPIO_MODE_IT_RFT)
		{
			//Configure both
			EXTI->FTSR|=(1<<pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
			EXTI->RTSR|=(1<<pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
		}
		//2.Configure gpio port selection in SYSCFG_EXTICR
		uint8_t temp1 = pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber/4;
		uint8_t temp2 = pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber%4;
		uint8_t portcode = GPIO_BASEADDR_TO_CODE(pGPIOHandle->pGPIOx);

		SYSCFG_PCLK_EN();
		SYSCFG->EXTICR[temp1] = portcode << (temp2 * 4);

		//3.enable the exti interrupt delivery using IMR(intruppt mask reg)
		EXTI->IMR |= (1<<pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
	}
	temp=0;
	//2. Configure the speed as GPIO pin

	temp=pGPIOHandle->GPIO_PinConfig.GPIO_PinSpeed<<(2*pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber); //GPIO_MODEX_Reg
	pGPIOHandle->pGPIOx->OSPEEDR &=~(0x3<<pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
	pGPIOHandle->pGPIOx->OSPEEDR|=temp;
	temp=0;
	//3. Configure the PuPd as GPIO pin

	temp=pGPIOHandle->GPIO_PinConfig.GPIO_PinPuPdControl<<(2*pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber); //GPIO_MODEX_Reg
		pGPIOHandle->pGPIOx->PUPDR &=~(0x3<<pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
	pGPIOHandle->pGPIOx->PUPDR|=temp;
	temp=0;

	//4. Configure the o/p type GPIO pin

	temp=pGPIOHandle->GPIO_PinConfig.GPIO_PinOPType<<pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber; //GPIO_MODEX_Reg
	pGPIOHandle->pGPIOx->OTYPER &=~(0x3<<pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
	pGPIOHandle->pGPIOx->OTYPER|=temp;
	temp=0;
	//5.Configure the alt functionality
	if(pGPIOHandle->GPIO_PinConfig.GPIO_PinMode==GPIO_MODE_ALTFN)
	{
		//configure alt func reg
		uint8_t temp1,temp2;
		temp1=pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber/8;
		temp2=pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber%8;
		pGPIOHandle->pGPIOx->AFR[temp1]&=~(0x15<<(4*temp2));
		pGPIOHandle->pGPIOx->AFR[temp1]|=(pGPIOHandle->GPIO_PinConfig.GPIO_PinAltFunMode<<(4*temp2));
	}
}
void GPIO_DeInit(GPIO_RegDef_t *pGPIOx)
{
	if(GPIOA == pGPIOx)
	{
		GPIOA_REG_RESET();
	}
	else if(GPIOB == pGPIOx)
	{
		GPIOB_REG_RESET();
	}
	else if(GPIOC == pGPIOx)
	{
		GPIOC_REG_RESET();
	}
	else if(GPIOD == pGPIOx)
	{
		GPIOD_REG_RESET();
	}
	else if(GPIOE == pGPIOx)
	{
		GPIOE_REG_RESET();
	}
	else if(GPIOF == pGPIOx)
	{
		GPIOF_REG_RESET();
	}
	else if(GPIOG == pGPIOx)
	{
		GPIOG_REG_RESET();
	}
	else if(GPIOH == pGPIOx)
	{
		GPIOH_REG_RESET();
	}
	else if(GPIOI == pGPIOx)
	{
		GPIOI_REG_RESET();
	}
}//Reset al1 Reg

uint8_t GPIO_ReadFromInputPin(GPIO_RegDef_t *pGPIOx,uint8_t PinNumber)
{
	uint8_t value;
	value=(uint8_t)((pGPIOx->IDR>>PinNumber)&0x00000001); //Ryt shift IDR(inputdataReg) value to pinnumber given,
	//move it untill LSB,Hence make every position zero except LSB
	return value;
}
uint16_t GPIO_ReadFromInputPort(GPIO_RegDef_t *pGPIOx)//return uint16 bcz 16 pins
{
	uint16_t value;
	value=(uint16_t)(pGPIOx->IDR); //Don't make Shift we need entire port
	return value;
}
/************************************************************************
 * @fn              -    WriteToOutputPin
 * @breif           -    write to output pin
 * @param[in]       -    GPIOx
 * @param[in]       -    pin number
 * @param[in]       -    value->0,1
 *
 *
 * @return          -
 *
 * @Note            -
 */
void GPIO_WriteToOutputPin(GPIO_RegDef_t *pGPIOx,uint8_t PinNumber,uint16_t Value)
{
	if(Value==GPIO_PIN_SET)
	{
		//Write 1 to o/p data reg at the bit filed corresponding to the pin number
		pGPIOx->ODR|=(1<<PinNumber);
	}
	else
		pGPIOx->ODR&=~(1<<PinNumber);
}
void GPIO_WriteToOutputPort(GPIO_RegDef_t *pGPIOx,uint8_t Value)
{
	pGPIOx->ODR=Value;
}
/*void GPIO_ToggleOutputPort(GPIO_RegDef_t *pGPIOx,uint8_t PinNumber)
{
	pGPIOx->ODR^=(1<<PinNumber);
}*/
void GPIO_ToggleOutputPin(GPIO_RegDef_t *pGPIOx,uint8_t PinNumber)
{
	pGPIOx->ODR^=(1<<PinNumber);
}
void GPIO_IRQInterruptConfig(uint8_t IRQNumber,uint8_t EnorDi)
{
	//Configuring NVIC from MCU side(refer Cortex m4 reference)
	if(EnorDi==ENABLE)
	{
		if(IRQNumber<=31)
		{
			//PROG ISER0 REG
			*NVIC_ISER0 |= (1<<IRQNumber);
		}
		else if(IRQNumber>31 && IRQNumber<64)
		{
			//PROG ISER1 REG(32->0 32 to 63)
			*NVIC_ISER1 |= (1<<(IRQNumber%32));
		}
		else if(IRQNumber>=64 && IRQNumber<96)
		{
			//PROG ISER1 REG(64 to 95)
			*NVIC_ISER1 |= (1<<(IRQNumber%64));
		}
	}
	else
	{
		if(IRQNumber<=31)
		{
			//PROG ISER0 REG
			*NVIC_ICER0 |= (1<<IRQNumber);
		}
		else if(IRQNumber>31 && IRQNumber<64)
		{
			//PROG ISER1 REG(32->0 32 to 63)
			*NVIC_ICER1 |= (1<<(IRQNumber%32));
		}
		else if(IRQNumber>=64 && IRQNumber<96)
		{
			//PROG ISER1 REG(64 to 95)
			*NVIC_ICER1 |= (1<<(IRQNumber%64));
		}
	}
}
void GPIO_IRQPriorityConfig(uint8_t IRQNumber,uint32_t IRQ_Priority)
{
	uint8_t iprx =IRQNumber/4;
	uint8_t iprx_section =IRQNumber%4;
	uint8_t Shift_amount =(8*iprx_section)+(8-NO_PR_BITS_IMPLEMENTED);
	*(NVIC_PR_BASE_ADDR+iprx)|=(IRQ_Priority<<Shift_amount);
}
void GPIO_IRQHandling(uint8_t PinNumber)
{
	//Clear the exti pr Reg corresponding to the pinnumber
	if(EXTI->PR&(1<<PinNumber))
	{
		//clear
		EXTI->PR |=(1<<PinNumber);
	}
	else
		EXTI->PR |=(1<<PinNumber);
}
