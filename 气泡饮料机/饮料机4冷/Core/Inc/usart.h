#ifndef __USART_H
#define __USART_H
#include "stm32f4xx_hal.h"
#include <stdint.h>
#include <sys.h>

// 定义常用的类型别名
typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;

#define USART_REC_LEN  			200  	//定义最大接收字节数 200
#define EN_USART1_RX 			1		//使能串口1接收
#define EN_USART2_RX 			1		//使能串口2接收
#define UART2_RXBUF_SIZE		128

	  	

typedef struct {
	uint8_t FRecOk :1 ;
	uint16_t NumRx;
  uint16_t NumRxMax;
	uint16_t NumTx;
  uint16_t TimErrCnt;
} St_UartRec;
extern St_UartRec Uart1Rec; /* 协议帧接收相关结构体 */

extern u8  USART_RX_BUF[USART_REC_LEN]; //接收缓冲,最大USART_REC_LEN个字节.末字节为换行符 
extern u16 USART_RX_STA;         		//接收状态标记	
extern UART_HandleTypeDef UART1_Handler; //UART1句柄
extern UART_HandleTypeDef UART2_Handler; //UART2句柄

#define RXBUFFERSIZE   1 //一次接收的数据量
extern u8 aRxBuffer[RXBUFFERSIZE];//HAL库使用的串口1接收缓冲
extern u8 aRxBuffer2[RXBUFFERSIZE];//HAL库使用的串口2接收缓冲

//串口相关函数声明
void uart_init(u32 bound);
void uart2_init(u32 bound);

// 协议处理相关函数
void Uart1RecCb(uint8_t dat);
uint8_t Uart1_GetRecFlag(void);
void Uart1_ClearRecFlag(void);
uint16_t Uart1_GetRecLen(void);
void UART1_Send_Byte(uint8_t willSendByte);
void UART2_Send_Byte(uint8_t willSendByte);
void Screen_Send_reset(void);
extern uint8_t Uart1RxData[]; /* 协议帧接收数据 */
extern uint8_t Uart1RxBuff[]; // 接收缓冲

extern uint8_t UART2_RxBuff[UART2_RXBUF_SIZE];
extern uint8_t UART2_FrameOk;
extern uint8_t UART2_RecCnt;
void Keyboard_Frame_Handle(void);
void Make_Keyboard_Send(void);
void Keyboard_tempSend(void);
void Save_Keydata(void);
void Keyboard_init(void);
void SET_NUM(void);
#endif 


