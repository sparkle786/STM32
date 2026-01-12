/*
 * stm32f407xx_SPI_driver.c
 *
 *  Created on: Sep 30, 2025
 *      Author: Shifa
 */
#include "stm32f407xx_spi_driver.h"
void SPI_PeriClockControl(SPI_RegDef_t *pSPIx,uint8_t EnorDi)
{
	if(EnorDi == ENABLE)
	{
		if(pSPIx == SPI1)
		{
			SPI1_PCLK_EN();
		}
		else if(pSPIx == SPI2)
		{
			SPI2_PCLK_EN();
		}
		else if(pSPIx == SPI3)
		{
			SPI3_PCLK_EN();
		}
	}
	else
	{
		if(pSPIx == SPI1)
		{
			SPI1_PCLK_DI();
		}
		else if(pSPIx == SPI2)
		{
			SPI2_PCLK_DI();
		}
		else if(pSPIx == SPI3)
		{
			SPI3_PCLK_DI();
		}
	}
}

/*uint32_t InitBusConfig(SPI_Handle_t *pSPIHandle)
{
	uint32_t tempreg = pSPIHandle->pSPIx->CR1;
	//BusConfig

	return tempreg;
}
uint32_t InitDataFrameFormat(SPI_Handle_t *pSPIHandle)
{
	uint32_t tempreg = pSPIHandle->pSPIx->CR1;

	return tempreg;
}
uint32_t InitCPOL(SPI_Handle_t *pSPIHandle)
{
	uint32_t tempreg = pSPIHandle->pSPIx->CR1;

	return tempreg;
}
uint32_t InitCPHA(SPI_Handle_t *pSPIHandle)
{
	uint32_t tempreg = pSPIHandle->pSPIx->CR1;

	return tempreg;
}*/
/*void SPI_Init(SPI_Handle_t *pSPIHandle)
{
	uint32_t tempreg=0;
	SPI_PeriClockControl(pSPIHandle->pSPIx,ENABLE);
	SPI_EnableOrDisable(pSPIHandle->pSPIx,DISABLE);
	tempreg=InitDeviceMode(pSPIHandle);
	tempreg=InitBusConfig(pSPIHandle);
	tempreg=InitCPOL(pSPIHandle);
	tempreg=InitCPHA(pSPIHandle);
	tempreg=InitDataFrameFormat(pSPIHandle);
	tempreg=Init_BR(pSPIHandle);
	pSPIHandle->pSPIx->CR1=tempreg;
}*/
void SPI_Init(SPI_Handle_t *pSPIHandle)
{
	if (pSPIHandle == NULL)
		return;  // Null check
	SPI_PeriClockControl(pSPIHandle->pSPIx,ENABLE);
	//SPI_EnableOrDisable(pSPIHandle->pSPIx,DISABLE);
	uint32_t tempreg = pSPIHandle->pSPIx->CR1;  // Load register
	tempreg &= ~SPI_CR1_BR_Msk;					// Clear the existing BR bits to avoid overlap
	tempreg |= (pSPIHandle->SPIConfig.SPI_SclkSpeed << SPI_CR1_BR_Pos);	// Set the new clock speed (shift by BR_Pos=1)
	tempreg|=pSPIHandle->SPIConfig.SPI_DeviceMode<<SPI_DEVICEMODE_MASTER_POS;
	if(pSPIHandle->SPIConfig.SPI_BusConfig==SPI_BUSCONFIG_FD)
	{
		//Clear BIDI Mode (Bidirectional)
		tempreg&=~(1<<15);
	}
	else if(pSPIHandle->SPIConfig.SPI_BusConfig==SPI_BUSCONFIG_HD)
	{
		//Set BIDI Mode (Bidirectional)
		tempreg|=(1<<15);
	}
	else if(pSPIHandle->SPIConfig.SPI_BusConfig==SPI_BUSCONFIG_SIMPLEX_RXONLY)
	{
		//clear BIDI Mode (Bidirectional)
		//Set RXONLY
		tempreg&=~(1<<15);
		tempreg|=(1<<10);
	}
	//DFF
	if (pSPIHandle->SPIConfig.SPI_DFF == SPI_DFF_8BITS)
	{
		tempreg &= ~SPI_CR1_DFF_Msk;									// Clear DFF: 8-bit frames
	}
	else if (pSPIHandle->SPIConfig.SPI_DFF == SPI_DFF_16BITS)
	{
		tempreg |= SPI_CR1_DFF_Msk;		// Set DFF: 16-bit frames
	} else
	{
		// Handle invalid DFF value (e.g., default to 8-bit or return error)
		tempreg &= ~SPI_CR1_DFF_Msk;  // Default to 8-bit
		// Optional: return SPI_ERROR_INVALID_PARAMETER; or log warning
	}
	//CPOL
	if (pSPIHandle->SPIConfig.SPI_CPOL == SPI_CPOL_LOW)
	{
		tempreg &= ~SPI_CR1_CPOL_Msk;   									// Clear CPOL: Idle clock low
	}
	else if (pSPIHandle->SPIConfig.SPI_CPOL == SPI_CPOL_HIGH)
	{
		tempreg |= SPI_CR1_CPOL_Msk;																	// Set CPOL: Idle clock high
	}
	else
	{
		// Invalid CPOL: Default to LOW and handle error
		tempreg &= ~SPI_CR1_CPOL_Msk;
		// Optional: return SPI_ERROR_INVALID_PARAMETER; (if non-void)
	}
	//CPHA
	if(pSPIHandle->SPIConfig.SPI_CPHA==SPI_CPHA_LOW)
	{
		tempreg &= ~SPI_CR1_CPHA_Msk;
	}
	else if(pSPIHandle->SPIConfig.SPI_CPHA==SPI_CPHA_HIGH)
	{
		//Set CPOL
		tempreg |= SPI_CR1_CPHA_Msk;
	}
	else
	{
		tempreg &= ~SPI_CR1_CPHA_Msk;                // Invalid CPOL: Default to LOW and handle error
		// Optional: return SPI_ERROR_INVALID_PARAMETER; (if non-void)
	}

	// Enable Software Slave Management
	if(pSPIHandle->SPIConfig.SPI_SSM==SPI_SSM_EN)
	{
		tempreg |= (1 << SPI_CR1_SSM_Pos);
		tempreg |= (1 << SPI_CR1_SSI_Pos);
	}
	else
	{
		tempreg &= ~(1 << SPI_CR1_SSM_Pos);
		tempreg &= ~(1 << SPI_CR1_SSI_Pos);
	}
	pSPIHandle->pSPIx->CR1=tempreg;
}
void SPI_DeInit(SPI_Handle_t *pSPIx)
{
//To Do
}
uint8_t TestBit(SPI_RegDef_t *pSPIx,uint8_t FlagName)
{
	if(pSPIx->SR & FlagName)
	{
		return FLAGSET;
	}
	return FLAGRESET;
}
void SPI_SendData(SPI_RegDef_t *pSPIx,uint8_t *pTxBuffer,uint32_t Len)
{
	SPI_EnableOrDisable(pSPIx,ENABLE);
	while(Len>0)
	{
		//1.Wait until TXE is set
		//while(!(pSPIx->SR & (1<<1)))  //SR is 16 bit reg, bitwise & with 0b00000010, if result is 0 then buffer not empty
        while(TestBit( pSPIx, SPI_TXE_FLAG)==FLAGRESET);
        //Check DFF is 8 bit or 16 bit
        if(pSPIx->CR1 & ( 1 << SPI_CR1_DFF))
        {
        	// 16 bit data
        	// Load data
        	pSPIx->DR = *((uint16_t*)pTxBuffer);
        	pTxBuffer += 2;
        	Len--;
        	Len--;
        }
        else
        {
        	//Load data
           pSPIx->DR = *pTxBuffer;
           Len--;
           pTxBuffer++;
        }
     }
	SPI_EnableOrDisable(pSPIx,DISABLE);
}
void SPI_EnableOrDisable(SPI_RegDef_t *pSPIx,uint8_t EnorDi)
{
	if(EnorDi==ENABLE)
	{
		pSPIx->CR1 |= (1<<SPI_CR1_SPE_POS);
	}
	else
		pSPIx->CR1 &= ~(1<<SPI_CR1_SPE_POS);
}
void SendData(SPI_Handle_t *pSPIHandle,uint8_t *pTxBuffer,uint32_t Len)
{
	SPI_EnableOrDisable(pSPIHandle->pSPIx,ENABLE);
	while(Len>0)
	{
		while(((pSPIHandle->pSPIx->SR&(1<<1U))==0)); // chk TxE is empty
		if((pSPIHandle->pSPIx->CR1&(1<<11))==0) //8 bit Transmission
		{
			pSPIHandle->pSPIx->DR=*pTxBuffer;
			pTxBuffer++;
			Len--;
		}
		else if(pSPIHandle->pSPIx->CR1&(1<<11)) //16 bit Transmission
		{
			pSPIHandle->pSPIx->DR=*((uint16_t*)pTxBuffer);
			pTxBuffer += 2;
			Len -= 2;
		}
		else
			return;
	}
	while(pSPIHandle->pSPIx->SR&(1<<7U));

}
