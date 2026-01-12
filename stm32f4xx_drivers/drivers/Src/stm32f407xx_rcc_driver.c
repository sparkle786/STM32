/*
 * stm32f407xx_rcc_driver.c
 *
 *  Created on: Jan 5, 2026
 *      Author: Abdal Hussain
 */


#include "stm32f407xx_rcc_driver.h"
uint16_t AHB_PreScaler[8]={2,4,8,16,64,128,256,512};
uint8_t APB1_PreScaler[4]={2,4,8,16};
uint8_t APB2_PreScaler[4]={2,4,8,16};
uint8_t RCC_GetPLLOutputClk()
{
	return 0;
}

uint32_t RCC_GetPCLK1Value(void)
{
	//Check what is source of clk
	//RCC_CFGR SWS(System clock switch status) 2,3 bit (HSI->00,HSE->01,PLL->10)
	//Find AHB Prescaler value (RCC_CFGR) HPRE 7:4
	//then APB Prescaler  (RCC_CFGR) PPRE1 12:10
	uint32_t Pclk,SystemClk;
	uint8_t PclkSrc,nAHBPreScaler,nAPB1PreScaler,temp;
	PclkSrc=(RCC->CFGR>>2)&0x3;
    if(PclkSrc==0) SystemClk=16000000;
    else if(PclkSrc==1) SystemClk=8000000;
    else if(PclkSrc==2) SystemClk=RCC_GetPLLOutputClk();

    /*AHB
     * 0xxx: system clock not divided
	1000: system clock divided by 2
	1001: system clock divided by 4
	1010: system clock divided by 8
	1011: system clock divided by 16
	1100: system clock divided by 64
	1101: system clock divided by 128
	1110: system clock divided by 256
	1111: system clock divided by 512
     */
    temp=(RCC->CFGR>>4 & 0xF); //Ryt shift by 4 all values comes to MSB & 15
    if(temp<8) {nAHBPreScaler=1;}
    else {nAHBPreScaler=AHB_PreScaler[temp-8];}
    /*
     *  100: AHB clock divided by 2
		101: AHB clock divided by 4
		110: AHB clock divided by 8
		111: AHB clock divided by 16
     */
    temp=(RCC->CFGR>>10 & 0x7); //Ryt shift by 10 all values comes to MSB & 0x7
	if(temp<4){ nAPB1PreScaler=1;}
	else nAPB1PreScaler=APB1_PreScaler[temp-4];
	Pclk=(SystemClk/nAHBPreScaler)/nAPB1PreScaler;
	return Pclk;
}
uint32_t RCC_GetPCLK2Value(void)
{
	//Check what is source of clk
	//RCC_CFGR SWS(System clock switch status) 2,3 bit (HSI->00,HSE->01,PLL->10)
	//Find AHB Prescaler value (RCC_CFGR) HPRE 7:4
	//then APB2 Prescaler  (RCC_CFGR) PPRE2 15:13
	uint32_t Pclk,SystemClk;
	uint8_t PclkSrc,nAHBPreScaler,nAPB2PreScaler,temp;
	PclkSrc=(RCC->CFGR>>2)&0x3;
    if(PclkSrc==0) SystemClk=16000000;
    else if(PclkSrc==1) SystemClk=8000000;
    else if(PclkSrc==2) SystemClk=RCC_GetPLLOutputClk();

    /*AHB
     * 0xxx: system clock not divided
	1000: system clock divided by 2
	1001: system clock divided by 4
	1010: system clock divided by 8
	1011: system clock divided by 16
	1100: system clock divided by 64
	1101: system clock divided by 128
	1110: system clock divided by 256
	1111: system clock divided by 512
     */
    temp=(RCC->CFGR>>4 & 0xF); //Ryt shift by 4 all values comes to MSB & 15
    if(temp<8) {nAHBPreScaler=1;}
    else {nAHBPreScaler=AHB_PreScaler[temp-8];}
    /*
     *  100: AHB clock divided by 2
		101: AHB clock divided by 4
		110: AHB clock divided by 8
		111: AHB clock divided by 16
     */
    temp=(RCC->CFGR>>13 & 0x7); //Ryt shift by 13 all values comes to MSB & 0x7
	if(temp<4){ nAPB2PreScaler=1;}
	else nAPB2PreScaler=APB2_PreScaler[temp-4];
	Pclk=(SystemClk/nAHBPreScaler)/nAPB2PreScaler;
	return Pclk;
}
