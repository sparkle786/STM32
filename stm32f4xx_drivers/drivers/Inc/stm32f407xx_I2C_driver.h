/*
 * stm32f407xx_I2C_driver.h
 *
 *  Created on: 16-Dec-2025
 *      Author: Abdal Hussain
 */

#ifndef INC_STM32F407XX_I2C_DRIVER_H_
#define INC_STM32F407XX_I2C_DRIVER_H_
#include "stm32f407xx.h"
typedef struct
{
	uint32_t I2C_SCLSpeed;
	uint8_t I2C_DeviceAddress;
	uint8_t I2C_ACKControl;
	uint8_t I2C_FmDutyCycle;
}I2C_Config_t;

typedef struct
{
	I2C_RegDef_t *pI2Cx;
	I2C_Config_t I2C_Config;
	uint8_t *pTxBuffer;     /*To store the App.Tx Buffer Addr*/
	uint8_t *pRxBuffer;      /*To store the App.Rx Buffer Addr*/
	uint32_t TxLen;/*To store Tx len*/
	uint32_t RxLen;/*To store Rx len*/
	uint8_t TxRxState;/*To store Comm state*/
	uint8_t DevAddr;/*To store slave/device Addr*/
	uint8_t RxSize;/*To store Rx size*/
	uint8_t Sr;/*To store repeated start value*/
}I2C_Handle_t;


#define I2C_READY 0
#define I2C_BUSY_IN_RX 1
#define I2C_BUSY_IN_TX 2

#define I2C_SCL_SPEED_SM 100000
#define I2C_SCL_SPEED_FM4K 400000
#define I2C_SCL_SPEED_FM2K 200000

#define I2C_ACK_ENABLE   1
#define I2C_ACK_DISABLE  0

#define I2C_FM_DUTY_2    0
#define I2C_FM_DUTY_16_2 1

#define I2C_CR2_ITBUFEN          10
#define I2C_CR2_ITEVTEN          9
#define I2C_CR2_ITERREN          8


#define I2C_SR1_SB       0
#define I2C_SR1_ADDR     1
#define I2C_SR1_BTF      2
#define I2C_SR1_STOPF    4
#define I2C_SR1_RXNE     6
#define I2C_SR1_TXE      7
#define I2C_SR1_BERR     8
#define I2C_SR1_ARLO     9
#define I2C_SR1_AF       10
#define I2C_SR1_OVR      11
#define I2C_SR1_PECERR   12
#define I2C_SR1_TIMEOUT  13
#define I2C_SR1_SMBALERT 14






#define I2C_SR2_MSL     0


#define I2C_DISABLE_SR  	RESET
#define I2C_ENABLE_SR   	SET
/*
 * I2C App events Macros
 */
/*
 * Application callback
 */
void I2C_ApplicationEventCallBack(I2C_Handle_t *pI2CHandle,uint8_t AppEv);
#define I2C_EV_TX_CMPLT 0
#define I2C_EV_RX_CMPLT 1
#define I2C_EV_STOP     2
#define I2C_ERROR_BERR  3
#define I2C_ERROR_ARLO  4
#define I2C_ERROR_AF    5
#define I2C_ERROR_OVR   6
#define I2C_ERROR_TIMEOUT 7

void I2C_PeriClockControl(I2C_RegDef_t *pI2Cx,uint8_t EnorDi);
void I2C_PeriControl(I2C_RegDef_t *pI2Cx,uint8_t EnorDi);
void I2C_StopControl(I2C_RegDef_t *pI2Cx,uint8_t EnorDi);
void I2C_Init(I2C_Handle_t *pI2CHandle);

void I2C_DeInit(I2C_Handle_t *pI2Cx);

void I2C_MasterSendData(I2C_Handle_t *pI2CHandle,uint8_t *TxBuffer,uint32_t Len,uint8_t SlaveAddr);
void I2C_MasterReceiveData(I2C_Handle_t *pI2CHandle,uint8_t *RxBuffer,uint32_t Len,uint8_t SlaveAddr);
uint8_t I2C_MasterSendDataIT(I2C_Handle_t *pI2CHandle,uint8_t *pTxBuffer, uint32_t Len,uint8_t SlaveAddr,uint8_t Sr);
uint8_t I2C_MasterReceiveDataIT(I2C_Handle_t *pI2CHandle,uint8_t *pRxBuffer, uint32_t Len, uint8_t SlaveAddr,uint8_t Sr);
void I2C_MasterHandleRXNEInterrupt(I2C_Handle_t *pI2CHandle);
void I2C_MasterHandleTXEInterrupt(I2C_Handle_t *pI2CHandle);

void I2C_CloseReceiveData(I2C_Handle_t *pI2CHandle);
void I2C_CloseSendData(I2C_Handle_t *pI2CHandle);

void I2C_SlaveSendData(I2C_RegDef_t *pI2Cx,uint8_t data);
uint8_t I2C_SlaveReceiveData(I2C_RegDef_t *pI2Cx);

void I2C_IRQPriorityConfig(uint8_t IRQNumber,uint32_t IRQ_Priority);

void I2C_IRQInterruptConfig(uint8_t IRQNumber,uint8_t EnorDi);

void I2C_EV_IRQHandling(I2C_Handle_t *pI2CHanndle);
void I2C_ER_IRQHandling(I2C_Handle_t *pI2CHanndle);

void I2C_ClearADDRFlag(I2C_Handle_t *pI2CHandle);
#endif /* INC_STM32F407XX_I2C_DRIVER_H_ */
