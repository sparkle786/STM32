/*
 * stm32f407xx_I2C_driver.c
 *
 *  Created on: 16-Dec-2025
 *      Author: Abdal Hussain
 */

#include "stm32f407xx_I2C_driver.h"
uint8_t sda=0;
uint8_t scl=0;
void I2C_PeriClockControl(I2C_RegDef_t *pI2Cx,uint8_t EnorDi)
{
	if(EnorDi == ENABLE)
	{
		if(pI2Cx == I2C1)
		{
			I2C1_PCLK_EN();
		}
		else if(pI2Cx == I2C2)
		{
			I2C2_PCLK_EN();
		}
		else if(pI2Cx == I2C3)
		{
			I2C3_PCLK_EN();
		}
	}
	else
	{
		if(pI2Cx == I2C1)
		{
			I2C1_PCLK_DI();
		}
		else if(pI2Cx == I2C2)
		{
			I2C2_PCLK_DI();
		}
		else if(pI2Cx == I2C3)
		{
			I2C3_PCLK_DI();
		}
	}
}
void I2C_PeriControl(I2C_RegDef_t *pI2Cx,uint8_t EnorDi)
{
	if(EnorDi == ENABLE)
	{
		pI2Cx->CR1|=(1<<CR1_PE);
	}
	else
		pI2Cx->CR1&=~(1<<CR1_PE);
}
void I2C_StopControl(I2C_RegDef_t *pI2Cx,uint8_t EnorDi)
{
	if(EnorDi == ENABLE)
	{
		pI2Cx->CR1|=CR1_STOP;
	}
	else
		pI2Cx->CR1&=~CR1_STOP;
}
/*
 * configure the mode (stadard or fast)
 * configure the speed of the seriel clock (scl)
 * configure the device addr (applicable when device is slave)
 * abale acking
 * configure the rise time for i2c pins
 * config must be done whenthe peripheral is disabled in the control reg
 */
/*
 * In Standard mode(SM),generate a 100 khz SCL frequency APB1 clock (PCLK1) =16mhz
 * 	1)configure the mode CCR reg(15bit)
 * 	2)program FREQ field of CR2 with the value of PCLK1
 * 	3)calculate and program CCR value in CCR field of CCR reg
 * 		SM mode:
 * 		THigh(Scl) = CCR*TPCLK1
 * 		TLow(Scl)-CCR*TPCLK1
 * 	Ex1:
 * 		SCL:  __/‾‾\__/‾‾\__/‾‾\__/‾‾\__/‾‾\__ (Considering 50% duty cycle for 100khz clk 1 cycle would be 10us and each pulse is 5us->5*10^-6
 * 												TPCLK1->Speed of APB1 bus i.e 16Mhz in T=1/16Mhz)
 				<-------->
 	 	 	 	   10us
 	 	 	 Thigh +Tlow= (CCR * TPCLK1)+(CCR * TPCLK1 )=2*CCR * TPCLK1
 	 	 	 10*10^-6=2*CCR*62.5*10^-9
 	 	 	 CCR=80(0x50 in Hex)
 	 	 	 Therefore we would need prog CCR =0x50 for 100khz and FREQ=16

 	 DUTYCYCLE
 	 	  ______        ______        ______        ______
	_____|      |______|      |______|      |______|      |_____ For SM Tlow may be equal to THigh(50% duty cycle)

	      _______	       _______          _______           _______
	 _____|      |_________|      |_________|      |_________|      |_____  for FM use this or below one (Check User manual table 10)
	        tHigh tLow=2tHigh

	  	   _______	       _______          _______           _______
	 _____|      |_________|      |_________|      |_________|      |_____  for FM
	       tHigh tLow=1.8tHigh
	 Fm mode:
		If DUTY = 0:
		Thigh = CCR * TPCLK1
		Tlow = 2 * CCR * TPCLK1
		If DUTY = 1:
		Thigh = 9 * CCR * TPCLK1
		Tlow = 16 * CCR * TPCLK1

Ex2: In Fm Mode,Generate a 200khz SCL frequency APB1 clock (PCLK1)=16Mhz
	1)Configure the mode in CCR register (15th bit)
	2)Select the duty cycle of fast mode scl in CCR register (14th bit)
	3)Program FREQ fiel of CR2 with th value of PCLK1
	4)Calculate and program CCR field of CCR register
Sol->
			DUTY=0:
				Thigh +Tlow= (CCR * TPCLK1)+(2 * CCR * TPCLK1 )=3*CCR * TPCLK1
		 	 	1/200Khz=3CCR*62.5*10^-9
		 	 	CCR=26
	        DUTY=1:
				Thigh +Tlow= (9*CCR * TPCLK1)+(16 * CCR * TPCLK1 )=3*CCR * TPCLK1
		 	 	1/200Khz=25CCR*62.5*10^-9
		 	 	CCR=3.2->0x3

	I2C CLOCK STRETCHING
	        ->Clock stretching means that holiding the clock to 0 or ground level,this pauses
	          i2c interface untill clock is given up to its normal operation level
	        ->This feature slows down the comm by streching SCL to Low,which prevents the clock to Rise Again and comm stops for while
	        ->
 */

uint8_t GetFlagStatus(uint32_t nValue,uint32_t nBitPos)
{
	return ((nValue&(1<<nBitPos))>>nBitPos);
}

void I2C_BusRecovery(void)
{
    // Disable I2C
    I2C1->CR1 &= ~CR1_PE;

    // PB6 = SCL output, PB7 = SDA input
    GPIOB->MODER &= ~((3<<12)|(3<<14));
    GPIOB->MODER |=  (1<<12);   // PB6 output

    // Clock SCL 9 times
    for(int i=0;i<9;i++)
    {
        GPIOB->ODR |=  (1<<6);
        for(volatile int d=0; d<1000; d++);
        GPIOB->ODR &= ~(1<<6);
        for(volatile int d=0; d<1000; d++);
    }

    // Generate STOP
    GPIOB->MODER |= (1<<14);    // SDA output
    GPIOB->ODR &= ~(1<<7);      // SDA low
    GPIOB->ODR |=  (1<<6);      // SCL high
    for(volatile int d=0; d<1000; d++);
    GPIOB->ODR |=  (1<<7);      // SDA high

    // Restore AF mode
    GPIOB->MODER &= ~((3<<12)|(3<<14));
    GPIOB->MODER |=  ((2<<12)|(2<<14));
}
void I2C_ACKControl(I2C_RegDef_t *pI2Cx,uint8_t EnorDi)
{
	if(EnorDi == ENABLE)
	{
		pI2Cx->CR1|=(1<<CR1_ACK);
	}
	else
		pI2Cx->CR1&=~(1<<CR1_ACK);
}
void I2C_Init(I2C_Handle_t *pI2CHandle)
{
	/*I2C1_RST_EN();
	for(uint32_t i=0;i<50000;i++);
	I2C1_RST_DI();*/
	/*I2C_PeriClockControl(pI2CHandle->pI2Cx,ENABLE);
    GPIOB_PCLK_EN();


	// 2. Configure PB6=SCL, PB9=SDA for AF4 Open-Drain
	GPIOB->MODER &= ~((3<<14) | (3<<18));   // clear mode
	GPIOB->MODER |=  ((2<<14) | (2<<18));   // AF mode

	GPIOB->OTYPER |= (1<<6) | (1<<7);       // open-drain
	GPIOB->OSPEEDR |= (3<<12) | (3<<18);    // high speed
	GPIOB->PUPDR &= ~((3<<12) | (3<<18));   // no pull
	GPIOB->AFR[0] |= (4<<28);               // PB6 AF4
	GPIOB->AFR[1] |= (4<<4);                // PB9 AF4

	// 3. Disable I2C before configuration
	I2C1->CR1 &= ~CR1_PE;

	// 4. Configure clock for 100 kHz standard mode (assuming 16 MHz PCLK1)
	I2C1->CR2 &= ~0x3F;   // clear FREQ[5:0]
	I2C1->CR2 |= 16;     // set PCLK1 = 16 MHz
	I2C1->CCR = 80;        // Thigh + Tlow = 80
	I2C1->TRISE = 17;      // Maximum rise time*/

	// 5. Enable I2C peripheral
	//I2C1->CR1 |= CR1_PE;

	I2C1_RST_EN();
	for(uint32_t i=0;i<50000;i++);
	I2C1_RST_DI();

	if(pI2CHandle->pI2Cx->SR2 & SR2_BUSY)
	{
		pI2CHandle->pI2Cx->CR1 |= (1<<15U);
		for(uint32_t i=0;i<50000;i++);
		pI2CHandle->pI2Cx->CR1 &= ~(1<<15U);
	}
	I2C_PeriClockControl(pI2CHandle->pI2Cx,ENABLE);
	I2C_ACKControl(pI2CHandle->pI2Cx,DISABLE);
	I2C_PeriControl(pI2CHandle->pI2Cx,DISABLE);

	I2C_BusRecovery();
	uint32_t tempreg=0;
	//ack cr bit


	//configure the Freq
	tempreg=0;
	tempreg|=RCC_GetPCLK1Value()/1000000U;
	pI2CHandle->pI2Cx->CR2=(tempreg&0x3F);  //mask other bits (we need only 5 FREQ bits)

	tempreg=0;
	//Device Own Addr(If Device is active as salve)
	tempreg|=pI2CHandle->I2C_Config.I2C_DeviceAddress<<1;
	tempreg|=(1<<14); //Set 14bit always 1 (Don;t know the reason)
	pI2CHandle->pI2Cx->OAR1=tempreg;

	//pI2CHandle->pI2Cx->OAR1 |= (1 << 14);   // REQUIRED


	//CCR calculation
	uint16_t ccr_value=0;
	tempreg=0;
	if(pI2CHandle->I2C_Config.I2C_SCLSpeed<=I2C_SCL_SPEED_SM)
	{
		//satndard mode
		ccr_value=RCC_GetPCLK1Value()/(2 * pI2CHandle->I2C_Config.I2C_SCLSpeed);
		tempreg|=(ccr_value&0xFFF); //only 12 bits are required
	}
	else
	{
		tempreg|=(1<<15);
		tempreg|=(pI2CHandle->I2C_Config.I2C_FmDutyCycle<<15);
		if(pI2CHandle->I2C_Config.I2C_FmDutyCycle==I2C_FM_DUTY_2)
		{
			ccr_value=RCC_GetPCLK1Value()/(3 * pI2CHandle->I2C_Config.I2C_SCLSpeed);
		}
		else
		{
			ccr_value=RCC_GetPCLK1Value()/(25 * pI2CHandle->I2C_Config.I2C_SCLSpeed);
		}
		tempreg|=(ccr_value&0xFFF);
	}
	pI2CHandle->pI2Cx->CCR=tempreg;

	 /* Calclution of Pull-Up resistor(Rp)
	 * Rp(Min) (Vcc-Vol(Max))/Iol
	 * Rp(Max) = tr/(0.8473*Cb)
	 * Vol->Low Level Output Voltage
	 * Iol=Low Level output voltage
	 * tr=Rise time of bothg SDA and SCL signals
	 * Cb=Capacitive load for each bus line
	 * Ex: For Fast mode I2C communication with the following paramters calculate the pullup resister value .Cb=150pF,Vcc=3.3v
	 * Rp(min)=(3.3-0.4)/3*10-3   0.4v is (Volate is never zero) but 0.4 is still consider as 0.4
	 * Rp(Max) =300*10^-9/0.8473*150*10^-12 300*10^-9 is T rise for Fast mode check in I2c Spec
	 * Hence 966<Rp<=2.3KOhm*/

	if(pI2CHandle->I2C_Config.I2C_SCLSpeed<=I2C_SCL_SPEED_SM)
	{
		//satndard mode

		 /* Trise(max)/TPclk1
		 * ->[Fpclk*Trise(max)]+1
		 * 1000ns=1000×10−9s=10−6s=1𝜇s
		 * 1/1Us=1Mhz\
		 * 300ns=300×10−9s=3×10−7s
		 * Rate=1/3×10−7s​
		 * 3.33×10^6*/

		tempreg=(RCC_GetPCLK1Value()* 1000000)+1;
	}
	else
		tempreg=(RCC_GetPCLK1Value()* 333000000)+1;

	pI2CHandle->pI2Cx->CR1|=(1<<10);
	tempreg|=(pI2CHandle->I2C_Config.I2C_ACKControl<<10);
	pI2CHandle->pI2Cx->CR1=tempreg;

	I2C_ACKControl(pI2CHandle->pI2Cx,ENABLE);
    I2C_PeriControl(pI2CHandle->pI2Cx,ENABLE);
}
static void I2C_ExecuteAddressPhaseWrite(I2C_RegDef_t *pI2Cx,uint8_t SlaveAddr)
{
	SlaveAddr=SlaveAddr<<1;//make space for R/W bit
	SlaveAddr&=~(1); //Clear zeroth bit,SlaveAddr+R/w
	pI2Cx->DR=SlaveAddr;
}
static void I2C_ExecuteAddressPhaseRead(I2C_RegDef_t *pI2Cx, uint8_t SlaveAddr)
{
	SlaveAddr = SlaveAddr << 1;
	SlaveAddr |= 1; //SlaveAddr is Slave address + r/nw bit=1
	pI2Cx->DR = SlaveAddr;
}
void I2C_ClearADDRFlag(I2C_Handle_t *pI2CHandle)
{
	uint32_t dummyread=0;
	//check in Master mode
	if(pI2CHandle->pI2Cx->SR2&(1<<I2C_SR2_MSL))
	{
		if(pI2CHandle->TxRxState==I2C_BUSY_IN_RX)
		{
			if(pI2CHandle->RxSize==1)
			{
				//first disable the ACK
				I2C_ACKControl(pI2CHandle->pI2Cx,DISABLE);
				//clear ADDR Flag(read SR1,SR2)
				dummyread=pI2CHandle->pI2Cx->SR1;
				dummyread=pI2CHandle->pI2Cx->SR2;
				(void)dummyread;
			}
		}
		else
		{
			dummyread=pI2CHandle->pI2Cx->SR1;
			dummyread=pI2CHandle->pI2Cx->SR2;
			(void)dummyread;
		}
	}
	else
	{
		dummyread=pI2CHandle->pI2Cx->SR1;
		dummyread=pI2CHandle->pI2Cx->SR2;
		(void)dummyread;
	}
}

/*
 * Legend :s=start ,SR=Repeated start ,P=Stop ,A=Ack
 * EWvx: Event
 * Ev5:SB=1,cleared by reading SR1 register SR1 Reister followed by writing DR Register with address
 * EV6:ADDR=1,cleared by reading SR1 register followed by reading SR2.
 * EV8_1 : Txe=1,shift reg empty,DR empty ,write dqata1 in DR
 * EV8:Txe=1.shift reg not empty ,Dta register empty ,cleared by writing DR register.
 * EV_2:Txe1,BTF=1(Byte transfer finished),Program stop request ,TXE and BTF are cleared by hardware by stop condition
 * 1.
 */
void I2C_MasterSendData(I2C_Handle_t *pI2CHandle,uint8_t *TxBuffer,uint32_t Len,uint8_t SlaveAddr)
{
uint32_t scl = (GPIOB->IDR >> 6) & 1;
	uint32_t sda = (GPIOB->IDR >> 7) & 1;
	//Used for debugging
	(void)scl;
	(void)sda;
	// Wait until bus is free
	//while(pI2CHandle->pI2Cx->SR2 & SR2_BUSY);

	// Generate START
	pI2CHandle->pI2Cx->CR1 |= (1<<CR1_START);
	for(uint32_t i=0;i<50000;i++);
	// Wait for SB flag
	while(!(pI2CHandle->pI2Cx->SR1 & 1));

	// Send slave address (write = 0)
	pI2CHandle->pI2Cx->DR = (SlaveAddr << 1) & ~1;

	for(uint32_t i=0;i<5000000;i++);
	// Wait for ADDR flag
	while(!(pI2CHandle->pI2Cx->SR1 & SR1_ADDR));
	volatile uint32_t temp = pI2CHandle->pI2Cx->SR1 | pI2CHandle->pI2Cx->SR2; // clear ADDR
	(void)temp;
	// Send data bytes
	for(uint32_t i = 0; i < Len; i++)
	{
		// Wait until TXE
		while(!(pI2CHandle->pI2Cx->SR1 & SR1_TXE));

		// Write data
		pI2CHandle->pI2Cx->DR = TxBuffer[i];
	}

	// Wait until BTF (Byte Transfer Finished)
	while(!(pI2CHandle->pI2Cx->SR1 & SR1_BTF));

	// Generate STOP
	pI2CHandle->pI2Cx->CR1 |= CR1_STOP;
	/*if (pI2CHandle->pI2Cx->SR2 & (1 << 1))
	{
	    while(1);
	}
	//1.Generate the Start condition
	pI2CHandle->pI2Cx->CR1|=(1<<CR1_START);

	//2.Confirm that start generation is completed by checking the SB flag in SR1
	//Untill SB is cleared SCL will be Stretched (Pulled to Low)
	while(!GetFlagStatus(pI2CHandle->pI2Cx->SR1,SR1_SB));//Wait until Start Bit is set

	//3.Send the address of slave with r/nw bit set to w(0) (total 8 bits)
	I2C_ExecuteAddressPhase(pI2CHandle->pI2Cx,SlaveAddr);
	//4.Confirm thet the Address phase iw completed by schecking the Addr Flag in SR1
	while(!GetFlagStatus(pI2CHandle->pI2Cx->SR1,SR1_ADDR));//Wait untill ADDr is 1
	//5.Clear ADDR flag by reading SR1 and SR2 Reg
	//Noter:Uintll ADDR is cleared SCL will be Stretched (Pulled to LOW)
	I2C_ClearADDRFlag(pI2CHandle->pI2Cx);

	//6.Send Data utill Len Becomes 0
	 while(Len>0)
	 {
		 while(!GetFlagStatus(pI2CHandle->pI2Cx->SR1,SR1_TXE));
		 pI2CHandle->pI2Cx->DR=(uint8_t)*TxBuffer;
		 TxBuffer++;
		 Len--;
	 }
	 //7.When Len becomes zero wait for TXE=1 and BTF=1 bfore generaating the stop condition
	 //Note:txe=1,BTF=1, means thatt both SR and DR are empty and Next Transmission should begin
	 //when BTF=1 SCL will be stretched (pulled to LOW)
	 while((!GetFlagStatus(pI2CHandle->pI2Cx->SR1,SR1_TXE))&&(!GetFlagStatus(pI2CHandle->pI2Cx->SR1,SR1_BTF)));


	  * Generate stop condition and master need not to wait for the completion of th stop condition.
	  * Note:generating STOP,Automatically clears the BTF

	 pI2CHandle->pI2Cx->CR1|=(1<<CR1_STOP);*/
}

/*
 * *

	 * Legend: S= Start, Sr = Repeated Start, P= Stop, A= Acknowledge, NA= Non-acknowledge,

EVx= Event (with interrupt if ITEVFEN=1)

EV5: SB=1, cleared by reading SR1 register followed by writing DR register.

EV6: ADDR=1, cleared by reading SR1 register followed by reading SR2. In 10-bit master receiver mode, this sequence should be followed by writing CR2 with START = 1.

EV7: RxNE=1 cleared by reading DR register.

EV7_1: RxNE=1 cleared by reading DR register, program ACK=0 and STOP request

EV9: ADD10=1, cleared by reading SR1 register followed by writing DR register.

S Address A Data1 A(1) Data2 A ..... DataN NA P

EV5 EV6 EV7 EV7 EV7_1 EV7

S Header A Address A

EV5 EV9 EV6

Sr Header A Data1 A(1)

..... EV5 EV6 EV7

Data2 A

EV7

DataN NA P

EV7_1 EV7

In case of the reception of 1 byte, the Acknowledge disable must be performed during EV6 event, i.e. before clearing ADDR flag
*/
void I2C_MasterReceiveData(I2C_Handle_t *pI2CHandle,uint8_t *RxBuffer,uint32_t Len,uint8_t SlaveAddr)
{
	/*if(pI2CHandle->pI2Cx->SR2 & SR2_BUSY)
	{
		I2C_Init(pI2CHandle);
	}
	// Wait until bus is free
	while(pI2CHandle->pI2Cx->SR2 & SR2_BUSY);*/
    // 1. Generate START
    pI2CHandle->pI2Cx->CR1 |= (1 << CR1_START);
    for(uint32_t i=0;i<50000;i++);
    // 2. Wait for SB
    while(!(pI2CHandle->pI2Cx->SR1 &1));
    // 3. Clear SB by reading SR1
    //(void)pI2CHandle->pI2Cx->SR1;
    // 4. Send slave address + read
    I2C_ExecuteAddressPhaseRead(pI2CHandle->pI2Cx, SlaveAddr);
    // 5. Wait for ADDR
	while(!(pI2CHandle->pI2Cx->SR1 & SR1_ADDR));
    // -------- ONE BYTE ----------
    if(Len == 1)
    {
        // Disable ACK
        pI2CHandle->pI2Cx->CR1 &= ~(1 << CR1_ACK);
        // Clear ADDR
        I2C_ClearADDRFlag(pI2CHandle);
        // Generate STOP
        pI2CHandle->pI2Cx->CR1 |= CR1_STOP;
        // Wait for RXNE
        while(!(pI2CHandle->pI2Cx->SR1&SR1_RXNE));

        // Read data
        *RxBuffer = pI2CHandle->pI2Cx->DR;
    }
    // -------- MULTI BYTE ----------
    else
    {
        // Clear ADDR once
        I2C_ClearADDRFlag(pI2CHandle);
        while(Len > 0)
        {
            // If last byte
            if(Len == 1)
            {
                pI2CHandle->pI2Cx->CR1 &= ~(1 << CR1_ACK);
                pI2CHandle->pI2Cx->CR1 |=   CR1_STOP;
            }
            // Wait for RXNE
            while(!(pI2CHandle->pI2Cx->SR1& SR1_RXNE));
            // Read data
            *RxBuffer = pI2CHandle->pI2Cx->DR;
            RxBuffer++;
            Len--;
        }
    }
    // Re-enable ACK for next transfers
    pI2CHandle->pI2Cx->CR1 |= (1 << CR1_ACK);
}
void I2C_SlaveSendData(I2C_RegDef_t *pI2Cx,uint8_t data)
{
	pI2Cx->DR=data;
}
uint8_t I2C_SlaveReceiveData(I2C_RegDef_t *pI2Cx)
{
	return (uint8_t)pI2Cx->DR;
}
//Interuppts
void I2C_EV_IRQHandling(I2C_Handle_t *pI2CHandle)
{

	//Interrupt handling for both master and slave mode of a device
	uint32_t temp1,temp2,temp3;
	temp1=pI2CHandle->pI2Cx->CR2&(1<<I2C_CR2_ITEVTEN);
	/*
	 * I2C_CR2_ITEVFEN->SB,ADDR,STOPF,BTF
	 */
	temp2=pI2CHandle->pI2Cx->CR2&(1<<I2C_CR2_ITBUFEN);


	temp3=pI2CHandle->pI2Cx->SR1&(1<<I2C_SR1_SB);
	//1. Handle For interrupt generated by SB event
	//	Note : SB flag is only applicable in Master mode
	if(temp1&&temp3)
	{
		//SB Flag is set
		//This block will not be executed in slave mode (SB is always 0)
		if(pI2CHandle->TxRxState==I2C_BUSY_IN_TX)
		{
			I2C_ExecuteAddressPhaseWrite(pI2CHandle->pI2Cx,pI2CHandle->DevAddr);
		}
		else if(pI2CHandle->TxRxState==I2C_BUSY_IN_RX)
		{
			I2C_ExecuteAddressPhaseRead(pI2CHandle->pI2Cx,pI2CHandle->DevAddr);
		}
	}
	//2. Handle For interrupt generated by ADDR event
	//Note : When master mode : Address is sent
	//		 When Slave mode   : Address matched with own address
	temp3=pI2CHandle->pI2Cx->SR1&(1<<I2C_SR1_ADDR);
	if(temp1&&temp3)
	{
		I2C_ClearADDRFlag(pI2CHandle);
	}
	//3. Handle For interrupt generated by BTF(Byte Transfer Finished) event
	//Note:If(BTF==1&&TXE==1){ShiftReg->Empty and DR->Empty}
	//Note:If(BTF==1&&RXNE==1){ShiftReg->Full and DR->Full}
	temp3=pI2CHandle->pI2Cx->SR1&(1<<I2C_SR1_BTF);
	if(temp1&&temp3)
	{
		if(pI2CHandle->TxRxState==I2C_BUSY_IN_TX)
		{
			if(pI2CHandle->pI2Cx->SR1&(1<<I2C_SR1_TXE))
			{
				if(pI2CHandle->TxLen==0)
				{
					//1.Generate stop
					if(pI2CHandle->Sr==I2C_DISABLE_SR) //Repeated Start
						pI2CHandle->pI2Cx->CR1 |=  CR1_STOP;
					//2. Reset all the member elemnets of handle structure
					I2C_CloseSendData(pI2CHandle);
					//3.notify the application about transmission
					I2C_ApplicationEventCallBack(pI2CHandle,I2C_EV_TX_CMPLT);
				}
			}
		}
		else if(pI2CHandle->TxRxState==I2C_BUSY_IN_RX)
		{
			I2C_ExecuteAddressPhaseRead(pI2CHandle->pI2Cx,pI2CHandle->DevAddr);
		}
	}
	//4. Handle For interrupt generated by STOPF event
	// Note : Stop detection flag is applicable only slave mode . For master this flag will never be set
	temp3=pI2CHandle->pI2Cx->SR1&(1<<I2C_SR1_STOPF);
	if(temp1&&temp3)
	{
		//clear stopf read SR1,2 write to CR1
		pI2CHandle->pI2Cx->CR1|=0x0000;
		//Notify that stop is detected
		I2C_ApplicationEventCallBack(pI2CHandle,I2C_EV_STOP);

	}
	//5. Handle For interrupt generated by TXE event
	/*
	 * I2C_CR2_ITEVTEN&I2C_CR2_ITBUFEN->RXNE,TXE
	 */
	temp3=pI2CHandle->pI2Cx->SR1&(1<<I2C_SR1_TXE);
	if(temp1&&temp2&&temp3)
	{
		//Do this only in Master Mode
		if(pI2CHandle->pI2Cx->SR2&(1<<I2C_SR2_MSL))
		{
			//Transmit
			if(pI2CHandle->TxRxState==I2C_BUSY_IN_TX)
			{
				I2C_MasterHandleTXEInterrupt(pI2CHandle);
			}
			else if(pI2CHandle->TxRxState==I2C_BUSY_IN_RX)
			{
				I2C_ExecuteAddressPhaseRead(pI2CHandle->pI2Cx,pI2CHandle->DevAddr);
			}
		}
	}
	//6. Handle For interrupt generated by RXNE event
	temp3=pI2CHandle->pI2Cx->SR1&(1<<I2C_SR1_RXNE);
	if(temp1&&temp2&&temp3)
	{
		if(pI2CHandle->pI2Cx->SR2&(1<<I2C_SR2_MSL))
		{
			if(pI2CHandle->TxRxState==I2C_BUSY_IN_RX)
			{
				I2C_MasterHandleRXNEInterrupt(pI2CHandle);
			}
		}
	}
}
void I2C_MasterHandleTXEInterrupt(I2C_Handle_t *pI2CHandle)
{
	if(pI2CHandle->TxLen>0)
	{
		pI2CHandle->pI2Cx->DR=*(pI2CHandle->pTxBuffer);
		pI2CHandle->TxLen--;
		pI2CHandle->pTxBuffer++;
	}
}
void I2C_MasterHandleRXNEInterrupt(I2C_Handle_t *pI2CHandle)
{
	if(pI2CHandle->RxSize==1)
	{
		*(pI2CHandle->pRxBuffer)=pI2CHandle->pI2Cx->DR;
		pI2CHandle->RxLen--;
		pI2CHandle->pRxBuffer++;
	}
	if(pI2CHandle->RxSize>1)
	{
		if(pI2CHandle->RxLen==2)
		{
			I2C_ACKControl(pI2CHandle->pI2Cx,DISABLE);
		}
		pI2CHandle->pI2Cx->DR=*(pI2CHandle->pTxBuffer);
		pI2CHandle->RxLen--;
		pI2CHandle->pRxBuffer++;
	}
	if(pI2CHandle->RxLen==0)
	{
		//Close the I2C data reception and notify the app
		//1.Generate stop
		if(pI2CHandle->Sr==I2C_DISABLE_SR) //Repeated Start
			pI2CHandle->pI2Cx->CR1 |=  CR1_STOP;
		//close the Rx
		I2C_CloseReceiveData(pI2CHandle);
		//Notify the application
		I2C_ApplicationEventCallBack(pI2CHandle,I2C_EV_RX_CMPLT);
	}
}
void I2C_CloseReceiveData(I2C_Handle_t *pI2CHandle)
{
	//Implement the code to disable ITBUFEN Control Bit
	pI2CHandle->pI2Cx->CR2&=~(1<<I2C_CR2_ITBUFEN);
	//implement the code to diable ITEven cr Bit
	pI2CHandle->pI2Cx->CR2&=~(1<<I2C_CR2_ITEVTEN);
	pI2CHandle->RxLen=0;
	pI2CHandle->RxSize=0;
	pI2CHandle->TxRxState=I2C_READY;
	pI2CHandle->pRxBuffer=NULL;
	if(pI2CHandle->I2C_Config.I2C_ACKControl==I2C_ACK_ENABLE)
	{
		I2C_ACKControl(pI2CHandle->pI2Cx, ENABLE);
	}
}
void I2C_CloseSendData(I2C_Handle_t *pI2CHandle)
{
	//Implement the code to disable ITBUFEN Control Bit
	pI2CHandle->pI2Cx->CR2&=~(1<<I2C_CR2_ITBUFEN);
	//implement the code to diable ITEven cr Bit
	pI2CHandle->pI2Cx->CR2&=~(1<<I2C_CR2_ITEVTEN);

	pI2CHandle->TxRxState=I2C_READY;
	pI2CHandle->pTxBuffer=NULL;
}
void I2C_ER_IRQHandling(I2C_Handle_t *pI2CHandle)
{

	uint32_t temp1,temp2;

    //Know the status of  ITERREN control bit in the CR2
	temp2 = (pI2CHandle->pI2Cx->CR2) & ( 1 << I2C_CR2_ITERREN);


/***********************Check for Bus error************************************/
	temp1 = (pI2CHandle->pI2Cx->SR1) & ( 1<< I2C_SR1_BERR);
	if(temp1  && temp2 )
	{
		//This is Bus error

		//Implement the code to clear the buss error flag
		pI2CHandle->pI2Cx->SR1 &= ~( 1 << I2C_SR1_BERR);

		//Implement the code to notify the application about the error
	   I2C_ApplicationEventCallBack(pI2CHandle,I2C_ERROR_BERR);
	}

/***********************Check for arbitration lost error************************************/
	temp1 = (pI2CHandle->pI2Cx->SR1) & ( 1 << I2C_SR1_ARLO );
	if(temp1  && temp2)
	{
		//This is arbitration lost error

		//Implement the code to clear the arbitration lost error flag
		//Implement the code to notify the application about the error
		pI2CHandle->pI2Cx->SR1 &= ~( 1 << I2C_SR1_ARLO);
		I2C_ApplicationEventCallBack(pI2CHandle,I2C_ERROR_ARLO);

	}

/***********************Check for ACK failure  error************************************/

	temp1 = (pI2CHandle->pI2Cx->SR1) & ( 1 << I2C_SR1_AF);
	if(temp1  && temp2)
	{
		//This is ACK failure error

	    //Implement the code to clear the ACK failure error flag
		//Implement the code to notify the application about the error
		pI2CHandle->pI2Cx->SR1 &= ~( 1 << I2C_SR1_AF);
        I2C_ApplicationEventCallBack(pI2CHandle,I2C_ERROR_AF);
	}

/***********************Check for Overrun/underrun error************************************/
	temp1 = (pI2CHandle->pI2Cx->SR1) & ( 1 << I2C_SR1_OVR);
	if(temp1  && temp2)
	{
		//This is Overrun/underrun

	    //Implement the code to clear the Overrun/underrun error flag
		//Implement the code to notify the application about the error
		pI2CHandle->pI2Cx->SR1 &= ~( 1 << I2C_SR1_OVR);
        I2C_ApplicationEventCallBack(pI2CHandle,I2C_ERROR_OVR);
	}

/***********************Check for Time out error************************************/
	temp1 = (pI2CHandle->pI2Cx->SR1) & ( 1 << I2C_SR1_TIMEOUT);
	if(temp1  && temp2)
	{
		//This is Time out error

	    //Implement the code to clear the Time out error flag
		//Implement the code to notify the application about the error
		pI2CHandle->pI2Cx->SR1 &= ~( 1 << I2C_SR1_TIMEOUT);
		I2C_ApplicationEventCallBack(pI2CHandle,I2C_ERROR_TIMEOUT);
	}

}
uint8_t I2C_MasterSendDataIT(I2C_Handle_t *pI2CHandle,uint8_t *pTxBuffer, uint32_t Len,uint8_t SlaveAddr,uint8_t Sr)
{

	uint8_t busystate = pI2CHandle->TxRxState;

	if( (busystate != I2C_BUSY_IN_TX) && (busystate != I2C_BUSY_IN_RX))
	{
		pI2CHandle->pTxBuffer = pTxBuffer;
		pI2CHandle->TxLen = Len;
		pI2CHandle->TxRxState = I2C_BUSY_IN_TX;
		pI2CHandle->DevAddr = SlaveAddr;
		pI2CHandle->Sr =Sr ;

		//Implement code to Generate START Condition
		pI2CHandle->pI2Cx->CR1|= (1<<CR1_START);

		//Implement the code to enable ITBUFEN Control Bit
		pI2CHandle->pI2Cx->CR2 |= ( 1 << I2C_CR2_ITBUFEN);

		//Implement the code to enable ITEVFEN Control Bit
		pI2CHandle->pI2Cx->CR2 |= ( 1 << I2C_CR2_ITEVTEN);

		//Implement the code to enable ITERREN Control Bit
		pI2CHandle->pI2Cx->CR2 |= ( 1 << I2C_CR2_ITERREN);
	}
	return busystate;
}
uint8_t I2C_MasterReceiveDataIT(I2C_Handle_t *pI2CHandle,uint8_t *pRxBuffer, uint32_t Len, uint8_t SlaveAddr,uint8_t Sr)
{

	uint8_t busystate = pI2CHandle->TxRxState;

	if( (busystate != I2C_BUSY_IN_TX) && (busystate != I2C_BUSY_IN_RX))
	{
		pI2CHandle->pRxBuffer =pRxBuffer;
		pI2CHandle->RxLen = Len;
		pI2CHandle->TxRxState =I2C_BUSY_IN_RX;
		pI2CHandle->RxSize = Len; //Rxsize is used in the ISR code to manage the data reception
		pI2CHandle->DevAddr = SlaveAddr;
		pI2CHandle->Sr = Sr;

		//Implement code to Generate START Condition
		pI2CHandle->pI2Cx->CR1|= (1<<CR1_START);

		//Implement the code to enable ITBUFEN Control Bit
		pI2CHandle->pI2Cx->CR2 |= ( 1 << I2C_CR2_ITBUFEN);

		//Implement the code to enable ITEVFEN Control Bit
		pI2CHandle->pI2Cx->CR2 |= ( 1 << I2C_CR2_ITEVTEN);

		//Implement the code to enable ITERREN Control Bit
		pI2CHandle->pI2Cx->CR2 |= ( 1 << I2C_CR2_ITERREN);
	}
	return busystate;
}
void I2C_IRQInterruptConfig(uint8_t IRQNumber, uint8_t EnorDi)
{

	if(EnorDi == ENABLE)
	{
		if(IRQNumber <= 31)
		{
			//program ISER0 register
			*NVIC_ISER0 |= ( 1 << IRQNumber );

		}else if(IRQNumber > 31 && IRQNumber < 64 ) //32 to 63
		{
			//program ISER1 register
			*NVIC_ISER1 |= ( 1 << (IRQNumber % 32) );
		}
		else if(IRQNumber >= 64 && IRQNumber < 96 )
		{
			//program ISER2 register //64 to 95
			*NVIC_ISER3 |= ( 1 << (IRQNumber % 64) );
		}
	}else
	{
		if(IRQNumber <= 31)
		{
			//program ICER0 register
			*NVIC_ICER0 |= ( 1 << IRQNumber );
		}else if(IRQNumber > 31 && IRQNumber < 64 )
		{
			//program ICER1 register
			*NVIC_ICER1 |= ( 1 << (IRQNumber % 32) );
		}
		else if(IRQNumber >= 6 && IRQNumber < 96 )
		{
			//program ICER2 register
			*NVIC_ICER3 |= ( 1 << (IRQNumber % 64) );
		}
	}

}
