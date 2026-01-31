#include "iic.h"

/********************* IIC ʱ *********************/

/**
 * @brief IIC ʼ
 */
void IIC_Init(void)
{
    IIC_SDA_OUT();
    IIC_SCL_SET();
    IIC_SDA_SET();
}


void IIC_Start_Transmission(void)
{
    IIC_SDA_OUT();
    IIC_SDA_SET();
    IIC_SCL_SET();
    Delay_us(IIC_DELAY_US);
    IIC_SDA_CLR();
    Delay_us(IIC_DELAY_US);
    IIC_SCL_CLR();
}

void IIC_Stop_Transmission(void)
{
    IIC_SDA_OUT();
    IIC_SCL_CLR();
    IIC_SDA_CLR();
    Delay_us(IIC_DELAY_US);
    IIC_SCL_SET();
    Delay_us(IIC_DELAY_US);
    IIC_SDA_SET();
    Delay_us(IIC_DELAY_US);
}


uint8_t IIC_Wait_Ack(void)
{
    uint8_t ack = 1;
    
    IIC_SDA_IN();
    IIC_SCL_SET();
    Delay_us(IIC_DELAY_US);
    
    if (IIC_SDA_READ() == 0) {
        ack = 0;  // �յ�Ӧ��
    }
    
    IIC_SCL_CLR();
    IIC_SDA_OUT();
    
    return ack;
}


void IIC_Send_Ack(void)
{
    IIC_SDA_OUT();
    IIC_SDA_CLR();
    Delay_us(IIC_DELAY_US);
    IIC_SCL_SET();
    Delay_us(IIC_DELAY_US);
    IIC_SCL_CLR();
}


void IIC_Send_Nack(void)
{
    IIC_SDA_OUT();
    IIC_SDA_SET();
    Delay_us(IIC_DELAY_US);
    IIC_SCL_SET();
    Delay_us(IIC_DELAY_US);
    IIC_SCL_CLR();
}


void IIC_Send_Byte(uint8_t dat)
{
    uint8_t i;    
    IIC_SDA_OUT();
    
    for (i = 0; i < 8; i++) {
        IIC_SCL_CLR();
        Delay_us(IIC_DELAY_US);
        
        if (dat & 0x80) {
            IIC_SDA_SET();
        } else {
            IIC_SDA_CLR();
        }
        
        dat <<= 1;
        Delay_us(IIC_DELAY_US);
        IIC_SCL_SET();
        Delay_us(IIC_DELAY_US);
    }
    
    IIC_SCL_CLR();
}


uint8_t IIC_Read_Byte(uint8_t ack)
{
    uint8_t i, dat = 0;
    
    IIC_SDA_IN();
    
    for (i = 0; i < 8; i++) {
        IIC_SCL_CLR();
        Delay_us(IIC_DELAY_US);
        IIC_SCL_SET();
        Delay_us(IIC_DELAY_US);
        
        dat <<= 1;
        if (IIC_SDA_READ()) {
            dat |= 0x01;
        }
    }
    
    if (ack) {
        IIC_Send_Ack();
    } else {
        IIC_Send_Nack();
    }
    
    IIC_SDA_OUT();
    
    return dat;
}




void IIC_Write_Command(uint8_t cmd)
{
    IIC_Start_Transmission();
    IIC_Send_Byte(IIC_SLAVE_ADDR);
    IIC_Wait_Ack();
    IIC_Send_Byte(0x00);        
    IIC_Wait_Ack();
    IIC_Send_Byte(cmd);
    IIC_Wait_Ack();
    IIC_Stop_Transmission();
}


void IIC_Write_Data(uint8_t dat)
{
    IIC_Start_Transmission();
    IIC_Send_Byte(IIC_SLAVE_ADDR);
    IIC_Wait_Ack();
    IIC_Send_Byte(0x40);       
    IIC_Wait_Ack();
    IIC_Send_Byte(dat);
    IIC_Wait_Ack();
    IIC_Stop_Transmission();
}

/**
 * @brief  OLED д
 * @param data 
 * @param count 
 */
void IIC_Write_MultiData(uint8_t dat, uint16_t count)
{
    uint16_t i;
    
    IIC_Start_Transmission();
    IIC_Send_Byte(IIC_SLAVE_ADDR);
    IIC_Wait_Ack();
    IIC_Send_Byte(0x40);        // д
    IIC_Wait_Ack();
    
    for (i = 0; i < count; i++) {
        IIC_Send_Byte(dat);
        IIC_Wait_Ack();
    }
    
    IIC_Stop_Transmission();
}