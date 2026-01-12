/*
 * stm32f407xx_usart_driver.c
 *
 *  Created on: Jan 4, 2026
 *      Author: Abdal Hussain
 */
#include "stm32f407xx_USART_driver.h"

/*
 * Tx/Rx baud=fclk/(8*(2-OVER8)*USARTDIV)
 * OVER8=1 ,if oversampling by 8 is used
 * OVER8=0 ,if oversampling by 16 is used
 * Exa:
 * 		Fck=16Mhz,Tx/Rx baud rate=9600bps OVER8=0(oversampling by 16)
 * 		solution:USARTDIV=16M/8*2*9600)=104.17 (per bit duration)
 * 		Configure BRR
 * 		Mantisaa=104 =0x68
 * 		DIV_fraction=0.1875*16=3
 *
 * 		USARTDIV=(16M/(8*2*9600))*100=10416
 * 		Mantisa=10416/100=104
 * 		Frac=10416-(104*100)=16*16=256
 * 		//Rounding off
 * 		Frac=(256+50)/100=3.06=3
 */

void USART_SetBaudRate(USART_RegDef_t *pUSARTx, uint32_t BaudRate)
{
	uint32_t pclk;
	uint32_t usartdiv;
	uint32_t mantissa;
	uint32_t fraction;
	if(pUSARTx==USART1 || pUSARTx==USART6)
		pclk = RCC_GetPCLK1Value(); //APB1
	else
		pclk = RCC_GetPCLK2Value();//APB2
	/*
	 * USARTDIV×100=fCK×100/16×BaudRate​
	 *
	 */
	if ((pUSARTx->CR1 & (1<<USART_CR1_OVER8)))
	{
		// Oversampling by 8
		usartdiv = (25 * pclk) / (2 * BaudRate);
		mantissa = usartdiv / 100;
		fraction = ((usartdiv - (mantissa * 100)) * 8 + 50) / 100;
		if (fraction > 7)
		{
			mantissa += 1;
			fraction = 0;
		}
		pUSARTx->BRR = (mantissa << 4) | (fraction & 0x07);
	}
	else
	{
		// Oversampling by 16
		usartdiv = (25 * pclk) / (4 * BaudRate);
		mantissa = usartdiv / 100;
		fraction = ((usartdiv - (mantissa * 100)) * 16 + 50) / 100;
		if (fraction > 15)
		{
			mantissa += 1;
			fraction = 0;
		}
		pUSARTx->BRR = (mantissa << 4) | (fraction & 0x0F);
	}
}
void USART_periControl(USART_RegDef_t *pRegDef,uint8_t EnorDi)
{
	if(EnorDi==ENABLE)
		pRegDef->CR1|=(1<<USART_CR1_UE);
	else
		pRegDef->CR1&=~(1<<USART_CR1_UE);
}
void USART_Init(USART_Handle_t *pUSARTHandle)
{
	USART_periControl(pUSARTHandle->pUSARTx,DISABLE);
	if(pUSARTHandle->pUSARTx==USART1)
	{
		USART1_PCLK_EN();
	}
	else if(pUSARTHandle->pUSARTx==USART2)
	{
		USART2_PCLK_EN();
	}
	else if(pUSARTHandle->pUSARTx==USART3)
	{
		USART3_PCLK_EN();
	}
	else if(pUSARTHandle->pUSARTx==UART4)
	{
		UART4_PCLK_EN();
	}
	else if(pUSARTHandle->pUSARTx==UART5)
	{
		UART5_PCLK_EN();
	}
	else if(pUSARTHandle->pUSARTx==USART6)
	{
		USART6_PCLK_EN();
	}
	//Tx/Rx Enable or both
	if(pUSARTHandle->USART_Config.USART_Mode==USART_MODE_ONLY_TX)
	{
		pUSARTHandle->pUSARTx->CR1&=~(1<<USART_CR1_RE);
		pUSARTHandle->pUSARTx->CR1|=(1<<USART_CR1_TE);
	}
	else if(pUSARTHandle->USART_Config.USART_Mode==USART_MODE_ONLY_RX)
	{
		pUSARTHandle->pUSARTx->CR1&=~(1<<USART_CR1_TE);
		pUSARTHandle->pUSARTx->CR1|=(1<<USART_CR1_RE);
	}
	else
	{
		pUSARTHandle->pUSARTx->CR1|=(1<<USART_CR1_TE);
		pUSARTHandle->pUSARTx->CR1|=(1<<USART_CR1_RE);
	}
	//Parity ctrl
	if(pUSARTHandle->USART_Config.USART_ParityControl==USART_PARITY_EN_EVEN)
	{
		//Implement the code to enable the parity control
		pUSARTHandle->pUSARTx->CR1 |= ( 1 << USART_CR1_PCE);

		//Implement the code to enable EVEN parity
		//Not required because by default EVEN parity will be selected once you enable the parity control
	}
	else if (pUSARTHandle->USART_Config.USART_ParityControl == USART_PARITY_EN_ODD )
	{
		pUSARTHandle->pUSARTx->CR1|=(1<<USART_CR1_PCE);
		//Implement the code to enable ODD parity
		pUSARTHandle->pUSARTx->CR1|=(1<<USART_CR1_PS);
	}

	//Implement the code to configure the number of stop bits inserted during USART frame transmission
	//Program the CR2 register
	pUSARTHandle->pUSARTx->CR2 |= (pUSARTHandle->USART_Config.USART_NoOfStopBits << USART_CR2_STOP);

	//Configuration of USART hardware flow control
	if ( pUSARTHandle->USART_Config.USART_HWFlowControl == USART_HW_FLOW_CTRL_CTS)
	{
		//Implement the code to enable CTS flow control
		pUSARTHandle->pUSARTx->CR3 |= ( 1 << USART_CR3_CTSE);
	}else if (pUSARTHandle->USART_Config.USART_HWFlowControl == USART_HW_FLOW_CTRL_RTS)
	{
		//Implement the code to enable RTS flow control
		pUSARTHandle->pUSARTx->CR3 |= ( 1 << USART_CR3_RTSE);
	}else if (pUSARTHandle->USART_Config.USART_HWFlowControl == USART_HW_FLOW_CTRL_CTS_RTS)
	{
		//Implement the code to enable both CTS and RTS Flow control
		pUSARTHandle->pUSARTx->CR3 |= ( 1 << USART_CR3_CTSE);
		pUSARTHandle->pUSARTx->CR3 |= ( 1 << USART_CR3_RTSE);
	}
	USART_SetBaudRate(pUSARTHandle->pUSARTx,pUSARTHandle->USART_Config.USART_Baud);
	USART_periControl(pUSARTHandle->pUSARTx,ENABLE);
	//Clears junk data
	volatile uint32_t temp;
	temp = pUSARTHandle->pUSARTx->SR;
	temp = pUSARTHandle->pUSARTx->DR;
	(void)temp;

}
void USART_SendData(USART_Handle_t *pUSARTHandle, uint8_t *pTxBuffer, uint32_t Len)
{

	uint16_t *pdata;
   //Loop over until "Len" number of bytes are transferred
	for(uint32_t i = 0 ; i < Len; i++)
	{
		//Implement the code to wait until TXE flag is set in the SR
		while(!(pUSARTHandle->pUSARTx->SR&(1<<USART_SR_TXE)));

         //Check the USART_WordLength item for 9BIT or 8BIT in a frame
		if(pUSARTHandle->USART_Config.USART_WordLength == USART_WORDLEN_9BITS)
		{
			//if 9BIT, load the DR with 2bytes masking the bits other than first 9 bits
			//check for USART_ParityControl
			if(pUSARTHandle->USART_Config.USART_ParityControl == USART_PARITY_DISABLE)
			{
				pdata = (uint16_t*) pTxBuffer;
				pUSARTHandle->pUSARTx->DR = (*pdata & (uint16_t)0x01FF);
				//No parity is used in this transfer. so, 9bits of user data will be sent
				//Implement the code to increment pTxBuffer twice
				/*
				 * Assume "Hello" is to be sent out
				 * H is now 16 bit instead of 8 bit(9 bit data cant be stored in 8 bit var).
				 * but H has only valid bits of 9 bits but to point 'e' in RAM we increment by twice
				 */
				pTxBuffer++;
				pTxBuffer++;
			}
			else
			{
				//Parity bit is used in this transfer . so , 8bits of user data will be sent
				//The 9th bit will be replaced by parity bit by the hardware
				pUSARTHandle->pUSARTx->DR = (*pTxBuffer  & (uint8_t)0xFF);
				pTxBuffer++;
			}
		}
		else
		{
			//This is 8bit data transfer
			pUSARTHandle->pUSARTx->DR = (*pTxBuffer  & (uint8_t)0xFF);
			//Implement the code to increment the buffer address
			pTxBuffer++;
		}
	}
	//Implement the code to wait till TC flag is set in the SR
	while(!(pUSARTHandle->pUSARTx->SR&(1<<USART_SR_TC)));
}
void USART_ReceiveData(USART_Handle_t *pUSARTHandle, uint8_t *pRxBuffer, uint32_t Len)
{
	uint32_t count=0;
	//Loop over until "Len" number of bytes are transferred
	for(uint32_t i = 0 ; i < Len; i++)
	{
		//Implement the code to wait until RXNE flag is set in the SR
		while(!(pUSARTHandle->pUSARTx->SR&(1<<USART_SR_RXNE)));
		//Check the USART_WordLength to decide whether we are going to receive 9bit of data in a frame or 8 bit
		if(pUSARTHandle->USART_Config.USART_WordLength == USART_WORDLEN_9BITS)
		{
			//We are going to receive 9bit data in a frame
			//check are we using USART_ParityControl control or not
			if(pUSARTHandle->USART_Config.USART_ParityControl == USART_PARITY_DISABLE)
			{
				//No parity is used. so, all 9bits will be of user data
				//read only first 9 bits. so, mask the DR with 0x01FF
				*((uint16_t*)pRxBuffer) = (pUSARTHandle->pUSARTx->DR  & (uint16_t)0x01FF);
				//Now increment the pRxBuffer two times
				pRxBuffer++;
				pRxBuffer++;
			}
			else
			{
				//Parity is used, so, 8bits will be of user data and 1 bit is parity
				 *pRxBuffer = (pUSARTHandle->pUSARTx->DR  & (uint8_t)0xFF);
				 //Increment the pRxBuffer
				 pRxBuffer++;
			}
		}
		else if(pUSARTHandle->USART_Config.USART_WordLength == USART_WORDLEN_8BITS)
		{
			//We are going to receive 8bit data in a frame(word lenght 8)
			//check are we using USART_ParityControl control or not
			if(pUSARTHandle->USART_Config.USART_ParityControl == USART_PARITY_DISABLE)
			{
				//No parity is used , so all 8bits will be of user data
				//read 8 bits from DR
				pRxBuffer[count++] = pUSARTHandle->pUSARTx->DR  & (uint8_t)0xFF;
				if (count >= Len)
					return;
				if (count > 0)
				{
					printf("Received %d bytes: ", count);
					for (uint8_t i = 0; i < count; i++)
					{
						//Letter=printf("%02d", (uint8_t)rxBuf[i]);
						printf("%c\t",pRxBuffer[i]);
						//printf("%s",pRxBuffer[i]);
					}
					printf("\r\n");
				}
			}
			else
			{
				//Parity is used, so , 7 bits will be of user data and 1 bit is parity
				//read only 7 bits , hence mask the DR with 0X7F
				 *pRxBuffer = (uint8_t) pUSARTHandle->pUSARTx->DR  & (uint8_t)0X7F;
			}
			//increment the pRxBuffer
			pRxBuffer++;
		}
	}
}
uint8_t USART_SendDataIT(USART_Handle_t *pUSARTHandle,uint8_t *pTxBuffer, uint32_t Len)
{
	uint8_t txstate = pUSARTHandle->TxBusyState;

	if(txstate != USART_BUSY_IN_TX)
	{
		pUSARTHandle->TxLen = Len;
		pUSARTHandle->pTxBuffer = pTxBuffer;
		pUSARTHandle->TxBusyState = USART_BUSY_IN_TX;

		//Implement the code to enable interrupt for TXE
		pUSARTHandle->pUSARTx->CR1|=(1<<USART_CR1_TXEIE);


		//Implement the code to enable interrupt for TC
		pUSARTHandle->pUSARTx->CR1|=(1<<USART_CR1_TCIE);

	}
	return txstate;

}
uint8_t USART_ReceiveDataIT(USART_Handle_t *pUSARTHandle,uint8_t *pRxBuffer, uint32_t Len)
{
	uint8_t rxstate = pUSARTHandle->RxBusyState;

	if(rxstate != USART_BUSY_IN_RX)
	{
		pUSARTHandle->RxLen = Len;
		pUSARTHandle->pRxBuffer = pRxBuffer;
		pUSARTHandle->RxBusyState = USART_BUSY_IN_RX;

		//Implement the code to enable interrupt for RXNE
		pUSARTHandle->pUSARTx->CR1|=(1<<USART_CR1_RXNEIE);

	}

	return rxstate;
}
