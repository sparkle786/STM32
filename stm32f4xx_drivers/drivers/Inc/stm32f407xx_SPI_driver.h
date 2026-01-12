/*
 * stm32f407xx_SPI_driver.h
 *
 *  Created on: Sep 30, 2025
 *      Author: Shifa
 */
#ifndef INC_STM32F407XX_SPI_DRIVER_H_
#define INC_STM32F407XX_SPI_DRIVER_H_
#include "stm32f407xx.h"
typedef struct
{
	uint8_t SPI_DeviceMode;
	uint8_t SPI_BusConfig;
	uint8_t SPI_SclkSpeed;
	uint8_t SPI_DFF;
	uint8_t SPI_CPOL;
	uint8_t SPI_CPHA;
	uint8_t SPI_SSM;
}SPI_Config_t;
typedef struct
{
	uint8_t SPI_SR_RXNE;
	uint8_t SPI_SR_TXE;
	uint8_t SPI_SR_CHSIDE;
	uint8_t SPI_SR_UDR;
	uint8_t SPI_SR_CRCERR;
	uint8_t SPI_SR_MODF;
	uint8_t SPI_SR_OVR;
	uint8_t SPI_SR_BSY;
	uint8_t SPI_SR_FRE;
	uint8_t SPI_SR_RESERVED[6];
}SPI_SR_Config_t;
typedef struct
{
	SPI_RegDef_t *pSPIx;
	SPI_SR_Config_t SPIConfig;
}SPI_SR_Handle_t;
typedef struct
{
	SPI_RegDef_t *pSPIx;
	SPI_Config_t SPIConfig;
}SPI_Handle_t;
/*

 * @SPI_DEVICEMODE

 */
#define SPI_DEVICEMODE_MASTER 1
#define SPI_DEVICEMODE_SLAVE  0
#define SPI_DEVICEMODE_MASTER_POS 2
/*

 * @SPI_BUSCONFIG

 */

#define SPI_BUSCONFIG_FD	 		1
#define SPI_BUSCONFIG_HD	 		2
#define SPI_BUSCONFIG_SIMPLEX_RXONLY 3
/*
 * @SPI_SCLKSPEED
 */

//Refer RefManual Chk CR Reg BR(Baud Rate) bits

#define SPI_SCLK_SPEED_DIV2          0

#define SPI_SCLK_SPEED_DIV4          1

#define SPI_SCLK_SPEED_DIV8          2

#define SPI_SCLK_SPEED_DIV16         3

#define SPI_SCLK_SPEED_DIV32         4

#define SPI_SCLK_SPEED_DIV64         5

#define SPI_SCLK_SPEED_DIV128        6

#define SPI_SCLK_SPEED_DIV256        7

/*

 * @SPI_DFF

 */

#define SPI_DFF_8BITS  0

#define SPI_DFF_16BITS  1

/*

 * CPOL

 */

#define SPI_CPOL_HIGH 1

#define SPI_CPOL_LOW  0



/*

 * CPHA

 */

#define SPI_CPHA_HIGH 1

#define SPI_CPHA_LOW  0



/*

 * @SPI_SSM

 */

#define SPI_SSM_EN 1
#define SPI_SSM_DI 0
#define SPI_SSI_EN 1
#define SPI_SSI_DI 0
#define SPI_CR1_SSM_Pos 9
#define SPI_CR1_SSI_Pos 8
/////////////////////////////////////////////////

	//Headers->Set,Clear Bits

////////////////////////////////////////////

/*

 * @SET CLK SPEED

 */

#define SPI_CR1_BR_Pos     3U
#define SPI_CR1_BR_Msk     (0x7U << SPI_CR1_BR_Pos)

/*

 * @DFF(data frame)

 */

#define SPI_CR1_DFF_Pos    11U

#define SPI_CR1_DFF_Msk    (1U << SPI_CR1_DFF_Pos)  // Mask for bit 11

/*

 * @CPOL

 */

#define SPI_CR1_CPOL_Pos    1U

#define SPI_CR1_CPOL_Msk    (1U << SPI_CR1_CPOL_Pos)

/*

 * @CPHA

 */
//SPI related flags
#define SPI_SR_TXE_POS 1
#define SPI_TXE_FLAG (1<<SPI_SR_TXE_POS)
#define SPI_CR1_DFF 11

#define SPI_CR1_CPHA_Pos    0U

#define SPI_CR1_CPHA_Msk    (1U << SPI_CR1_CPHA_Pos)

#define  SPI_CR1_SPE_POS     6U

void SPI_PeriClockControl(SPI_RegDef_t *pSPIx,uint8_t EnorDi);



void SPI_Init(SPI_Handle_t *pSPIHandle);

void SPI_DeInit(SPI_Handle_t *pSPIx);



//Data send and Recieve



void SPI_SendData(SPI_RegDef_t *pSPIx,uint8_t *pTxBuffer,uint32_t Len); //pTxBuffer->ptr point to data to send
void SendData(SPI_Handle_t *pSPIHandle,uint8_t *pTxBuffer,uint32_t Len);
void SPI_ReceiveData(SPI_RegDef_t *pSPIx,uint8_t *pRxBuffer,uint32_t Len);



//IRQ

void SPI_IRQPriorityConfig(uint8_t IRQNumber,uint32_t IRQ_Priority);

void SPI_IRQInterruptConfig(uint8_t IRQNumber,uint8_t EnorDi);

void SPI_IRQHandling(SPI_Handle_t *pHandle);

#endif /* INC_STM32F407XX_SPI_DRIVER_H_ */
