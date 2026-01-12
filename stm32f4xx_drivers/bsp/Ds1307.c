/*
 * Ds1307.c
 *
 *  Created on: Jan 7, 2026
 *      Author: hussaina
 */
#include "Ds1307.h"
I2C_Handle_t pDs1307Handle;
static uint8_t Bin_To_Bcd(uint8_t Value)
{
	uint8_t temp=0;
	uint8_t shift=0;
	while(Value>0)
	{
		temp|=((Value%10)<<(shift*4));
		Value=Value/10;
		shift++;
	}
	return temp;
}
static uint8_t Bcd_To_Bin(uint8_t bcd) {
	 uint8_t binaryNumber = 0;
	uint8_t multiplier = 1; // Tracks the decimal position

	while (bcd != 0) {
		uint8_t digit = bcd & 0xF; //00010010&0xf->0010

		binaryNumber += digit * multiplier;//0010->2,10
//6
		bcd >>= 4;        // Move to the next digit
		multiplier *= 10; // Increase the place value (1, 10, 100, ...)
	}
	return binaryNumber;
}
static void ds1307_i2c_pin_config()
{
	GPIO_Handle_t I2c_SDA,I2c_SCL;
	memset(&I2c_SDA,0,sizeof(I2c_SDA));
	memset(&I2c_SCL,0,sizeof(I2c_SCL));

	I2c_SDA.pGPIOx=DS1307_I2C_GPIO_PORT;
	I2c_SDA.GPIO_PinConfig.GPIO_PinMode=GPIO_MODE_ALTFN;
	I2c_SDA.GPIO_PinConfig.GPIO_PinNumber=DS1307_I2C_SDA_PIN;
	I2c_SDA.GPIO_PinConfig.GPIO_PinAltFunMode=4;
	I2c_SDA.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_OD;
	I2c_SDA.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_PIN_PU;
	I2c_SDA.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;

	I2c_SCL.pGPIOx=DS1307_I2C_GPIO_PORT;
	I2c_SCL.GPIO_PinConfig.GPIO_PinMode=GPIO_MODE_ALTFN;
	I2c_SCL.GPIO_PinConfig.GPIO_PinNumber=DS1307_I2C_SCL_PIN;
	I2c_SCL.GPIO_PinConfig.GPIO_PinAltFunMode=4;
	I2c_SCL.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_OD;
	I2c_SCL.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_PIN_PU;
	I2c_SCL.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;

	GPIO_Init(&I2c_SDA);
	GPIO_Init(&I2c_SCL);

}
static void ds1307_i2c_config()
{
	pDs1307Handle.pI2Cx=I2C1;
	pDs1307Handle.I2C_Config.I2C_ACKControl=I2C_ACK_ENABLE;
	pDs1307Handle.I2C_Config.I2C_DeviceAddress=DS1307_I2C_ADDRESS;
	pDs1307Handle.I2C_Config.I2C_SCLSpeed=DS1307_I2C_SPEED;
	I2C_Init(&pDs1307Handle);
}
static void ds1307_write(uint8_t value,uint8_t reg_addr)
{
	uint8_t Tx[2];
	Tx[0]=reg_addr;
	Tx[1]=value;
	I2C_MasterSendData(&pDs1307Handle, Tx, 2, DS1307_I2C_ADDRESS);

}
static uint8_t ds1307_Read(uint8_t reg_addr)
{
	uint8_t data=0;
	I2C_MasterSendData(&pDs1307Handle, &reg_addr, 1, DS1307_I2C_ADDRESS);
	I2C_MasterReceiveData(&pDs1307Handle, &data, 1, DS1307_I2C_ADDRESS);
	return data;
}
//if 1->CH is set(Init success)
uint8_t ds1307_init(void)
{
	//1. Init I2c Pins
	ds1307_i2c_pin_config();
	//2. Init I2c Peri
	ds1307_i2c_config();

	//3.make clock halt=0
	ds1307_write(0x00,DS1307_ADDR_SEC);

	uint8_t ClkState=ds1307_Read(DS1307_ADDR_SEC);
	return ((ClkState>>7)&0x1);
}
void ds1307_set_current_time(RTC_time_t *pTimeConfig)
{
	uint8_t seconds,hrs;
	seconds=Bin_To_Bcd(pTimeConfig->seconds);
	seconds&=~(1<<7U);
	ds1307_write(seconds,DS1307_ADDR_SEC);

	ds1307_write(Bin_To_Bcd(pTimeConfig->minutes),DS1307_ADDR_MIN);

	hrs=Bin_To_Bcd(pTimeConfig->hours);
	if(pTimeConfig->time_format==TIME_FORMAT_24HRS)
	{
		hrs&=~(1<<6);
	}
	else
	{
		hrs|=(1<<6);
		if(pTimeConfig->time_format==TIME_FORMAT_12HRS_PM)
		{
			hrs|=(1<<5);
		}
		else
			hrs&=~(1<<5);
	}
	ds1307_write(hrs,DS1307_ADDR_HRS);
}
void ds1307_get_current_time(RTC_time_t *pTimeConfig)
{
	uint8_t seconds,hrs;
	seconds=ds1307_Read(DS1307_ADDR_SEC);
	seconds&=~(1<<7U);
	pTimeConfig->seconds=Bcd_To_Bin(seconds);

	pTimeConfig->minutes=ds1307_Read(Bcd_To_Bin(DS1307_ADDR_MIN));

	hrs=ds1307_Read(Bcd_To_Bin(DS1307_ADDR_HRS));
	if(hrs&(1<<6))
	{
		//12 hrs->1,24hrs->0 (6 bit)
		//AM->0,PM->1 (5 bit)

		//TIME_FORMAT_12HRS
		if(hrs&(1<<5))
			pTimeConfig->time_format=TIME_FORMAT_12HRS_PM;
		else
			pTimeConfig->time_format=TIME_FORMAT_12HRS_AM;
		hrs&=~(0x3<<5); //clears 5,6
	}
	else
	{
		pTimeConfig->time_format=TIME_FORMAT_24HRS;
	}
	pTimeConfig->hours=Bcd_To_Bin(hrs);
}

void ds1307_set_current_date(RTC_date_t *pDateConfig)
{
	ds1307_write(Bin_To_Bcd(pDateConfig->date),DS1307_ADDR_DATE);
	ds1307_write(Bin_To_Bcd(pDateConfig->day),DS1307_ADDR_DAY);
	ds1307_write(Bin_To_Bcd(pDateConfig->month),DS1307_ADDR_MONTH);
	ds1307_write(Bin_To_Bcd(pDateConfig->year),DS1307_ADDR_YEAR);
}
void ds1307_get_current_date(RTC_date_t *pDateConfig)
{
	pDateConfig->date=Bcd_To_Bin(ds1307_Read(DS1307_ADDR_DATE));
	pDateConfig->day=Bcd_To_Bin(ds1307_Read(DS1307_ADDR_DAY));
	pDateConfig->month=Bcd_To_Bin(ds1307_Read(DS1307_ADDR_MONTH));
	pDateConfig->year=Bcd_To_Bin(ds1307_Read(DS1307_ADDR_YEAR));
}


