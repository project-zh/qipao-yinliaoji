#ifndef _IIC_H_
#define _IIC_H_

#include "Config.h"

/********************* IIC ö *********************/
// IIC 豸ַ
#define IIC_SLAVE_ADDR     0x78

// IIC Ŷ
#define IIC_SDA_PIN        PC0
#define IIC_SCL_PIN        PB5

/********************* IIC ˿ڲ *********************/
// SDA 
#define IIC_SDA_SET()      SET_PC0_H
#define IIC_SDA_CLR()      SET_PC0_L
#define IIC_SDA_READ()     (GET_PC0 ? 1 : 0)
#define IIC_SDA_IN()       SET_PC0_IO_IN
#define IIC_SDA_OUT()      SET_PC0_IO_OUT

// SCL 
#define IIC_SCL_SET()      SET_PB5_H
#define IIC_SCL_CLR()      SET_PB5_L

/********************* IIC ʱӳ *********************/
#define IIC_DELAY_US       5      // IIC ʱӳ΢

/********************* IIC  *********************/
void IIC_Init(void);
extern void IIC_Start_Transmission(void);
extern void IIC_Stop_Transmission(void);
extern uint8_t IIC_Wait_Ack(void);
extern void IIC_Send_Ack(void);
extern void IIC_Send_Nack(void);
extern void IIC_Send_Byte(uint8_t dat);
uint8_t IIC_Read_Byte(uint8_t ack);

// OLEDרú
void IIC_Write_Command(uint8_t cmd);
void IIC_Write_Data(uint8_t dat);
void IIC_Write_MultiData(uint8_t dat, uint16_t count);

#endif