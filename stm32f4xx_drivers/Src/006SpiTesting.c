/*
 * 006SpiTesting.c
 *
 *  Created on: Oct 2, 2025
 *      Author: Shifa
 */

/*
 * PB14 --> SPI2_MISO
 * PB15 --> SPI2_MOSI
 * PB13 --> SPI2_SCLK
 * PB12 --> SPI2_NSS
 * ALT function mode : 5
 */

#include "stm32f407xx_gpio_driver.h"

void SPI2_GPIOInit()
{
	GPIO_Handle_t SPIpins;
	SPIpins.pGPIOx = GPIOB;
	SPIpins.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_ALTFN;
	SPIpins.GPIO_PinConfig.GPIO_PinAltFunMode = 5;
	SPIpins.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP;
	SPIpins.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;
	SPIpins.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;

	//SCLK
	SPIpins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_13;
	GPIO_Init(&SPIpins);

	//MOSI
	SPIpins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_15;
	GPIO_Init(&SPIpins);

	//MISO
	//SPIpins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_14;
	//GPIO_Init(&SPIpins);

}
void SPI2_Inits()
{
	SPI_Handle_t  SPI2handle;
	SPI2handle.pSPIx=SPI2;
	SPI2handle.SPIConfig.SPI_DeviceMode=SPI_DEVICEMODE_MASTER;
	SPI2handle.SPIConfig.SPI_BusConfig=SPI_BUSCONFIG_FD;
	SPI2handle.SPIConfig.SPI_CPHA=SPI_CPHA_LOW;
	SPI2handle.SPIConfig.SPI_CPOL=SPI_CPOL_LOW;
	SPI2handle.SPIConfig.SPI_DFF=SPI_DFF_8BITS;
	SPI2handle.SPIConfig.SPI_SclkSpeed=SPI_SCLK_SPEED_DIV2; //8MHZ
	SPI2handle.SPIConfig.SPI_SSM=SPI_SSM_EN;
	SPI_Init(&SPI2handle);

}
int main()
{

	char userdata[]="Hello World";
	SPI2_GPIOInit();
	SPI2_Inits();
	//enable SPI
	SPI_SendData(SPI2,(uint8_t*)userdata,strlen(userdata));
	for(;;);
	return 0;
}
