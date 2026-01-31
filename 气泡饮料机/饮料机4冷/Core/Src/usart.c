#include "usart.h"
#include "stm32f4xx_hal.h"
#include <stdint.h>
#include <stdio.h>
#include <sys.h>
#include <string.h>
#include "tim.h"
#include "Make.h"
#include "communication.h"
// 协议相关定义
#define UART1_RxBuffMax 300
#define UART1_TxBuffMax 200
#define UART2_RXBUF_SIZE 128
extern uint16_t hot_temp_state,cold_temp_state;
extern uint8_t hot_temp_low;
extern uint8_t cold_temp_high;
extern uint8_t water_low_flag ; // 水位不足标志
extern int temp_hot;    // 热探温度
extern int temp_cold1;  // 冷藏1温度
extern int temp_cold;   // 冷探温度
extern uint8_t cold_temp_min, cold_temp_max, hot_temp_min, hot_temp_max, cold_temp_min1, cold_temp_max1;
extern uint16_t powder_time[12];
extern uint16_t water_time[12];
extern unsigned char powder_onflag[12];//锁粉
extern unsigned char C_fan_1, C_fan_2, C_fan_3 , C_fan_4,C_fan_5, C_fan_6 ;
extern unsigned char AUTO_Clean_flag;
extern uint16_t mixdelay[12]; // 各通道搅拌时间
extern uint16_t mixdelay_block[12]; // 空闲时间
extern uint16_t washdelay[12]; // 各通道冲洗时间
extern unsigned char Clean_flag;
extern uint16_t Clean_channel;
extern unsigned char compressor_flag;
extern unsigned char powder_interflag[12];
extern uint8_t queue_flag;
uint8_t  price[8];
uint8_t  max_cups[8]={30,30,30,30,30,30,30,30};
uint8_t  sold_cups[8]={30,30,30,30,30,30,30,30};
uint8_t set_num[22]={0,0,0,1,1,1,1,1,1,1,0,0,0,0,0,0,0,0,1,1,1,1};
uint8_t led_enabled;
uint8_t send_on=1;
// 全局变量定义
u8  USART_RX_BUF[USART_REC_LEN]; //接收缓冲,最大USART_REC_LEN个字节.末字节为换行符 
u16 USART_RX_STA=0;       //接收状态标记	
UART_HandleTypeDef UART1_Handler; //UART1句柄
UART_HandleTypeDef UART2_Handler; //UART2句柄

u8 aRxBuffer[RXBUFFERSIZE];//HAL库使用的串口1接收缓冲
u8 aRxBuffer2[RXBUFFERSIZE];//HAL库使用的串口2接收缓冲

// 协议相关变量
St_UartRec Uart1Rec = {0};
uint8_t Uart1RxData[UART1_RxBuffMax]; /* 协议帧接收数据 */
uint8_t Uart1RxBuff[UART1_RxBuffMax]; // 接收缓冲
uint8_t Uart1TxBuff[UART1_TxBuffMax]; // 发送缓冲
extern uint8_t uart1_send_flag;


uint8_t UART2_RxBuff[UART2_RXBUF_SIZE];
uint8_t UART2_FrameOk = 0;
uint8_t UART2_RecCnt = 0;
extern unsigned char allow_cup[12];
//串口1初始化函数
void uart_init(u32 bound)
{
    //UART1 配置
    UART1_Handler.Instance=USART1;                         //USART1
    UART1_Handler.Init.BaudRate=bound;                     //波特率
    UART1_Handler.Init.WordLength=UART_WORDLENGTH_8B;      //字长为8位数据格式
    UART1_Handler.Init.StopBits=UART_STOPBITS_1;           //一个停止位
    UART1_Handler.Init.Parity=UART_PARITY_NONE;            //无奇偶校验位
    UART1_Handler.Init.HwFlowCtl=UART_HWCONTROL_NONE;      //无硬件流控
    UART1_Handler.Init.Mode=UART_MODE_TX_RX;               //收发模式
    HAL_UART_Init(&UART1_Handler);                         //HAL_UART_Init()会使能UART1
    
    HAL_UART_Receive_IT(&UART1_Handler,(u8 *)aRxBuffer, RXBUFFERSIZE);//该函数会开启接收中断：标志位UART_IT_RXNE，并且设置接收缓冲以及接收缓冲存储最大量
}

//串口2初始化函数
void uart2_init(u32 bound)
{
    //UART2 配置
    UART2_Handler.Instance=USART2;                         //USART2
    UART2_Handler.Init.BaudRate=bound;                     //波特率
    UART2_Handler.Init.WordLength=UART_WORDLENGTH_8B;      //字长为8位数据格式
    UART2_Handler.Init.StopBits=UART_STOPBITS_1;           //一个停止位
    UART2_Handler.Init.Parity=UART_PARITY_NONE;            //无奇偶校验位
    UART2_Handler.Init.HwFlowCtl=UART_HWCONTROL_NONE;      //无硬件流控
    UART2_Handler.Init.Mode=UART_MODE_TX_RX;               //收发模式
    HAL_UART_Init(&UART2_Handler);                         //HAL_UART_Init()会使能UART2
    
    HAL_UART_Receive_IT(&UART2_Handler,(u8 *)aRxBuffer2, RXBUFFERSIZE);//该函数会开启接收中断：标志位UART_IT_RXNE，并且设置接收缓冲以及接收缓冲存储最大量
}

//UART底层初始化，时钟使能，引脚配置，中断配置
void HAL_UART_MspInit(UART_HandleTypeDef *huart)
{
    GPIO_InitTypeDef GPIO_Initure;
    if(huart->Instance==USART1)//如果是串口1，进行串口1 MSP初始化
    {
        __HAL_RCC_USART1_CLK_ENABLE();                //使能USART1时钟
        __HAL_RCC_GPIOA_CLK_ENABLE();                 //使能GPIOA时钟
        
        GPIO_Initure.Pin=GPIO_PIN_9|GPIO_PIN_10;      //PA9,PA10
        GPIO_Initure.Mode=GPIO_MODE_AF_PP;            //复用推挽输出
        GPIO_Initure.Pull=GPIO_PULLUP;                //上拉
        GPIO_Initure.Speed=GPIO_SPEED_FAST;           //高速
        GPIO_Initure.Alternate=GPIO_AF7_USART1;       //复用为USART1
        HAL_GPIO_Init(GPIOA,&GPIO_Initure);           //初始化PA9,PA10
        
        HAL_NVIC_SetPriority(USART1_IRQn,3,3);       //抢占优先级3，子优先级3
        HAL_NVIC_EnableIRQ(USART1_IRQn);              //使能USART1中断通道
    }
    else if(huart->Instance==USART2)//如果是串口2，进行串口2 MSP初始化
    {
        __HAL_RCC_USART2_CLK_ENABLE();                //使能USART2时钟
        __HAL_RCC_GPIOD_CLK_ENABLE();                 //使能GPIOD时钟
        
        GPIO_Initure.Pin=GPIO_PIN_5|GPIO_PIN_6;       //PD5,PD6
        GPIO_Initure.Mode=GPIO_MODE_AF_PP;            //复用推挽输出
        GPIO_Initure.Pull=GPIO_PULLUP;                //上拉
        GPIO_Initure.Speed=GPIO_SPEED_FAST;           //高速
        GPIO_Initure.Alternate=GPIO_AF7_USART2;       //复用为USART2
        HAL_GPIO_Init(GPIOD,&GPIO_Initure);           //初始化PD5,PD6
        
        HAL_NVIC_SetPriority(USART2_IRQn,3,3);       //抢占优先级3，子优先级3
        HAL_NVIC_EnableIRQ(USART2_IRQn);              //使能USART2中断通道
    }
}

// 单字节发送函数
void UART1_Send_Byte(uint8_t willSendByte)
{
    HAL_UART_Transmit(&UART1_Handler, &willSendByte, 1, 1000);
}

// 协议帧处理函数 - 简化版本，避免卡死
// void Uart1RecCb(uint8_t dat)
// {
//     uint8_t sbuf = dat;
//     uint16_t i;  // 将变量声明移到函数开始处
    
//     // 第一步：只做简单的帧头检测，不做任何复杂操作
//     if (!Uart1Rec.FRecOk) // 接收未完成
//     {
//         if (Uart1Rec.NumRx == 0) // 还没收到帧头
//         {
//             if (sbuf == 0xCC) // 收到帧头0xCC
//             {
//                 Uart1RxData[Uart1Rec.NumRx] = sbuf;
//                 Uart1Rec.NumRx++;
//             }
//         }
//         else // 已经收到帧头，继续接收数据
//         {
//             // 简单的数据存储，不做复杂处理
//             if (Uart1Rec.NumRx < UART1_RxBuffMax)
//             {
//                 Uart1RxData[Uart1Rec.NumRx] = sbuf;
//                 Uart1Rec.NumRx++;
                
//                 // 临时：固定接收22字节就完成（根据您的数据长度）
//                 if (Uart1Rec.NumRx >= 22)
//                 {
//                     // 接收完成，设置标志
//                     Uart1Rec.FRecOk = 1;
//                     Uart1Rec.NumRxMax = 22; // 固定长度
                    
//                     // 不使用memcpy，直接复制
//                     for(i = 0; i < Uart1Rec.NumRx; i++)
//                     {
//                         Uart1RxBuff[i] = Uart1RxData[i];
//                     }
//                     Uart1Rec.NumRx = 0;
//                 }
//             }
//             else
//             {
//                 // 超出最大长度，重新开始
//                 Uart1Rec.NumRx = 0;
//             }
//         }
//     }
// }

// 协议相关辅助函数
uint8_t Uart1_GetRecFlag(void)
{
    return Uart1Rec.FRecOk;
}

void Uart1_ClearRecFlag(void)
{
    Uart1Rec.FRecOk = 0;
}

uint16_t Uart1_GetRecLen(void)
{
    return Uart1Rec.NumRxMax;
}

//串口1中断服务程序
void USART1_IRQHandler(void)                	
{
    u32 timeout;
    // u32 maxDelay=0x1FFFF;
    u32 maxDelay=1000;
    HAL_UART_IRQHandler(&UART1_Handler);	//调用HAL库中断处理公用函数
    timeout=0;
    while (HAL_UART_GetState(&UART1_Handler)!=HAL_UART_STATE_READY)//等待就绪
    {
        timeout++;////超时处理
        if(timeout>maxDelay) break;		
    }
    timeout=0;
    while(HAL_UART_Receive_IT(&UART1_Handler,(u8 *)aRxBuffer, RXBUFFERSIZE)!=HAL_OK)//重新开启中断并设置RxXferCount为1
    {
        timeout++; //超时处理
        if(timeout>maxDelay) break;		
    }
}

//串口2中断服务程序
void USART2_IRQHandler(void)                	
{
    u32 timeout;
    u32 maxDelay=0x1FFFF;
    HAL_UART_IRQHandler(&UART2_Handler);	//调用HAL库中断处理公用函数
    timeout=0;
    while (HAL_UART_GetState(&UART2_Handler)!=HAL_UART_STATE_READY)//等待就绪
    {
        timeout++;////超时处理
        if(timeout>maxDelay) break;		

    }
    timeout=0;
    while(HAL_UART_Receive_IT(&UART2_Handler,(u8 *)aRxBuffer2, RXBUFFERSIZE)!=HAL_OK)//重新开启中断并设置RxXferCount为1
    {
        timeout++; //超时处理
        if(timeout>maxDelay) break;		
    }
}

//UART接收完成回调函数
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if(huart->Instance==USART1)//如果是串口1
    {
        uint8_t sbuf = aRxBuffer[0];
       // uint16_t i;
        
        // 如果接收到0xCC开始保存数据
        if (!Uart1Rec.FRecOk) // 接收未完成
        {
            if (Uart1Rec.NumRx == 0) // 还没收到帧头
            {
                if (sbuf == 0xCC) // 收到帧头0xCC
                {
                    Uart1RxData[Uart1Rec.NumRx] = sbuf;
                    Uart1Rec.NumRx++;
                }
            }
            else // 已经收到帧头，继续接收数据
            {
                if (Uart1Rec.NumRx < UART1_RxBuffMax)
                {
                    Uart1RxData[Uart1Rec.NumRx] = sbuf;
                    Uart1Rec.NumRx++;
                    
                    // 当接收到第7个字节时，可以计算包长度
                    if (Uart1Rec.NumRx >= 7)
                    {
                        // 包的长度是Uart1Rec.NumRxMax = ((uint16_t)Uart1RxData[5] << 8) | Uart1RxData[6];
                        Uart1Rec.NumRxMax = ((uint16_t)Uart1RxData[5] << 8) | Uart1RxData[6];
                        
                        // 检查是否接收完成
                        if (Uart1Rec.NumRx >= Uart1Rec.NumRxMax+9)
                        {
                            // 接收完成，设置标志
                            Uart1Rec.FRecOk = 1;
                            

                            memcpy(Uart1RxBuff, Uart1RxData, Uart1Rec.NumRxMax+9);
                            // HAL_UART_Transmit(&UART1_Handler, Uart1RxBuff, Uart1Rec.NumRxMax+9, 1000);
                            
                            // 重置接收状态
                            Uart1Rec.NumRx = 0;
                        }
                    }
                }
                else
                {
                    // 超出最大长度，重新开始
                    Uart1Rec.NumRx = 0;
                    Uart1Rec.NumRxMax = 0;
                    Uart1Rec.FRecOk = 0;
                    memset(Uart1RxData, 0, UART1_RxBuffMax);
                }
            }
        }
        // if(F10ms)
        // {
        //     if(Uart1Rec.FRecOk)
        //     {
        //         uint16_t i;
        //         uint16_t rec_len = Uart1Rec.NumRxMax;
    
        //         // // 发送接收到的协议数据
        //         // for(i = 0; i < rec_len; i++)
        //         // {
        //         // 	UART1_Send_Byte(Uart1RxBuff[i]);  // 使用Uart1RxBuff而不是Uart1RxData
        //         // 	delay_ms(1); // 短暂延时确保发送完成
        //         // }
        //         UART1_Send_Byte(0x08);
    
        //         uart1_send_flag = 1;

        //         Uart1Rec.FRecOk = 0;
                
        //     }
        // }


        // 串口1简单回显
        // HAL_UART_Transmit(&UART1_Handler, aRxBuffer, 1, 1000);

        // // 调用协议帧处理
        // Uart1RecCb(aRxBuffer[0]);
        
        // 保留原有的接收逻辑（可选）
        if((USART_RX_STA&0x8000)==0)//接收未完成
        {
            if(USART_RX_STA&0x4000)//接收到了0x0d
            {
                if(aRxBuffer[0]!=0x0a)USART_RX_STA=0;//接收错误,重新开始
                else USART_RX_STA|=0x8000;	//接收完成了 
            }
            else //还没收到0X0D
            {	
                if(aRxBuffer[0]==0x0d)USART_RX_STA|=0x4000;
                else
                {
                    USART_RX_BUF[USART_RX_STA&0X3FFF]=aRxBuffer[0] ;
                    USART_RX_STA++;
                    if(USART_RX_STA>(USART_REC_LEN-1))USART_RX_STA=0;//接收数据错误,重新开始接收	  
                }		 
            }
        }
    }
    else if(huart->Instance==USART2)//如果是串口2
    {
        uint8_t d = aRxBuffer2[0];
        static uint8_t rec_state = 0;

        if(rec_state == 0) {
            if(d == 0xBB) { // 帧头
                UART2_RecCnt = 0;
                UART2_RxBuff[UART2_RecCnt++] = d;
                rec_state = 1;
            }
        }
        else if(rec_state == 1) {
            UART2_RxBuff[UART2_RecCnt++] = d;
            if(UART2_RecCnt >= UART2_RXBUF_SIZE) rec_state = 0; // 溢出保护
            if(d == 0xFF) { // 帧尾
                UART2_FrameOk = 1;
                rec_state = 0;
            }
        }
        // 串口2简单回显
        // if (UART2_FrameOk)
        // {
        //     HAL_UART_Transmit(&UART2_Handler, UART2_RxBuff, UART2_RecCnt, 1000);
        // }
        
        // HAL_UART_Transmit(&UART2_Handler, aRxBuffer2, 1, 1000);
        // 重开中断
        // HAL_UART_Receive_IT(&UART2_Handler, aRxBuffer2, 1);

    }
}

//重定向c库函数printf到串口，重定向后可使用printf函数
int fputc(int ch, FILE *f)
{
    while((USART1->SR&0X40)==0);//循环发送,直到发送完毕   
    USART1->DR = (u8) ch;      
    return ch;
}
void Screen_Send_reset(void)
{
	uart1_send_flag = 1;
	HAL_UART_Receive_IT(&UART1_Handler, (uint8_t *)aRxBuffer, RXBUFFERSIZE);
	Uart1Rec.NumRx = 0;
	memset(Uart1RxData, 0, 300);
	memset(Uart1RxBuff, 0, 300);
	
	Uart1Rec.FRecOk = 0;
}


void Keyboard_Frame_Handle(void)
{
    if(UART2_FrameOk)
    {
        UART2_FrameOk = 0;
        // 基础包长检测，例如不少于10字节
        if(UART2_RecCnt >= 5 && UART2_RxBuff[0] == 0xBB && UART2_RxBuff[UART2_RecCnt-1] == 0xFF)
        {
					if(UART2_RxBuff[1]==0xA0)
					{
            uint16_t channel_flag = UART2_RxBuff[10]; // 第10字节
						uint16_t channel_flag1 = UART2_RxBuff[11]; // 第10字节
//						if(making_flag==0)
//						{
//						sold_cups[0]=UART2_RxBuff[2];
//						sold_cups[1]=UART2_RxBuff[3];
//						sold_cups[2]=UART2_RxBuff[4];
//						sold_cups[3]=UART2_RxBuff[5];
//						sold_cups[4]=UART2_RxBuff[6];
//						sold_cups[5]=UART2_RxBuff[7];
//						sold_cups[6]=UART2_RxBuff[8];
//						sold_cups[7]=UART2_RxBuff[9];
//						}
//						if(UART2_RxBuff[11]&0x01){allow_cup[1]=1;}else{allow_cup[1]=0;}
//						if(UART2_RxBuff[11]&0x02){allow_cup[3]=1;}else{allow_cup[3]=0;}
//						if(UART2_RxBuff[11]&0x04){allow_cup[5]=1;}else{allow_cup[5]=0;}
//						if(UART2_RxBuff[11]&0x08){allow_cup[7]=1;}else{allow_cup[7]=0;}
//						if(UART2_RxBuff[12]&0x01){allow_cup[0]=1;}else{allow_cup[0]=0;}
//						if(UART2_RxBuff[12]&0x02){allow_cup[2]=1;}else{allow_cup[2]=0;}
//						if(UART2_RxBuff[12]&0x04){allow_cup[4]=1;}else{allow_cup[4]=0;}
//						if(UART2_RxBuff[12]&0x08){allow_cup[6]=1;}else{allow_cup[6]=0;}
				
            ProcessKeyBoardCommand(channel_flag);
					  ProcessKeyBoardCommand1(channel_flag1);
						Make_Keyboard_Send();
            // HAL_UART_Transmit(&UART2_Handler, UART2_RxBuff, UART2_RecCnt, 1000);
            HAL_UART_Receive_IT(&UART2_Handler, aRxBuffer2, 1);
        }
					if(UART2_RxBuff[1]==0xB0)
					{
						Save_Keydata();
						HAL_UART_Receive_IT(&UART2_Handler, aRxBuffer2, 1);
					}
					if(UART2_RxBuff[1]==0xB1)
					{						
						Clean_flag = 1;
						Clean_channel =0;
						CleanState_flag=ORDALLWISH;//普通全通道清洗
						HAL_UART_Receive_IT(&UART2_Handler, aRxBuffer2, 1);
				//开早清洗	
					}
			}
//				if(UART2_RxBuff[1]==0xC0)
//					{
//						if(UART2_RxBuff[1])
//						{
//							HAL_GPIO_WritePin(GPIOC,GPIO_PIN_8,GPIO_PIN_SET);
//						}else
//						{
//							HAL_GPIO_WritePin(GPIOC,GPIO_PIN_8,GPIO_PIN_RESET);
//						}
//						HAL_UART_Receive_IT(&UART2_Handler, aRxBuffer2, 1);
//					}
        // 处理完毕，清零
        UART2_RecCnt = 0;
    }
}


// 单字节发送函数
void UART2_Send_Byte(uint8_t willSendByte)
{
    HAL_UART_Transmit(&UART2_Handler, &willSendByte, 1, 1000);
}


void Make_Keyboard_Send(void)
{
    UART2_Send_Byte(0xBB);
		UART2_Send_Byte(0xA0);
    UART2_Send_Byte(making_flag);
		UART2_Send_Byte(queue_flag);   // 常亮标志（队列等待）
    UART2_Send_Byte(0xFF);
}
void Keyboard_tempSend(void)
{
	if(send_on==0)
	{
    UART2_Send_Byte(0xBB);
		UART2_Send_Byte(0xB0);
		UART2_Send_Byte(temp_hot);
    UART2_Send_Byte(temp_cold);
		UART2_Send_Byte(temp_cold1);
		if(hot_temp_state)
		{
			UART2_Send_Byte(0x01);
		}else
		{
			UART2_Send_Byte(0x00);
		}
		if(cold_temp_state)
		{
			UART2_Send_Byte(0x01);
		}else
		{
			UART2_Send_Byte(0x00);
		}		
		if(water_low_flag)
		{
			UART2_Send_Byte(0x01);
		}else
		{
			UART2_Send_Byte(0x00);
		}		
		if(hot_temp_low)
		{
			UART2_Send_Byte(0x01);
		}else
		{
			UART2_Send_Byte(0x00);
		}		
		if(cold_temp_high)
		{
			UART2_Send_Byte(0x01);
		}else
		{
			UART2_Send_Byte(0x00);
		}		
    UART2_Send_Byte(0xFF);
	}
}
void Keyboard_init(void)
{
	if(send_on)
	{
	 UART2_Send_Byte(0xBB);
	 UART2_Send_Byte(0xC0);
	 UART2_Send_Byte(hot_temp_max);
	 UART2_Send_Byte(hot_temp_min);
 	 UART2_Send_Byte(cold_temp_max);
	 UART2_Send_Byte(cold_temp_min);
	 UART2_Send_Byte(cold_temp_max1);
	 UART2_Send_Byte(cold_temp_min1);
	 UART2_Send_Byte(powder_time[0]);
	 UART2_Send_Byte(powder_time[1]);
	 UART2_Send_Byte(powder_time[2]);
	 UART2_Send_Byte(powder_time[3]);
	 UART2_Send_Byte(powder_time[4]);
	 UART2_Send_Byte(powder_time[5]);
	 UART2_Send_Byte(powder_time[6]);
	 UART2_Send_Byte(powder_time[7]);
	 UART2_Send_Byte(water_time[0]);
	 UART2_Send_Byte(water_time[1]);
	 UART2_Send_Byte(water_time[2]);
	 UART2_Send_Byte(water_time[3]);
	 UART2_Send_Byte(water_time[4]);
   UART2_Send_Byte(water_time[5]);
	 UART2_Send_Byte(water_time[6]);
	 UART2_Send_Byte(water_time[7]);
	 UART2_Send_Byte(set_num[0]);
	 UART2_Send_Byte(set_num[1]);
	 UART2_Send_Byte(set_num[2]);
	 UART2_Send_Byte(set_num[3]);
	 UART2_Send_Byte(set_num[4]);
	 UART2_Send_Byte(set_num[5]);
	 UART2_Send_Byte(set_num[6]);
	 UART2_Send_Byte(set_num[7]);
	 UART2_Send_Byte(set_num[8]);
	 UART2_Send_Byte(set_num[9]);
	 UART2_Send_Byte(set_num[10]);
	 UART2_Send_Byte(set_num[11]);
	 UART2_Send_Byte(set_num[12]);
	 UART2_Send_Byte(set_num[13]);
	 UART2_Send_Byte(set_num[14]);
	 UART2_Send_Byte(set_num[15]);
	 UART2_Send_Byte(set_num[16]);
	 UART2_Send_Byte(set_num[17]);
	 UART2_Send_Byte(set_num[18]);
	 UART2_Send_Byte(set_num[19]);
	 UART2_Send_Byte(set_num[20]);
//	 UART2_Send_Byte(price[0]);
//	 UART2_Send_Byte(price[1]);
//	 UART2_Send_Byte(price[2]);
//	 UART2_Send_Byte(price[3]);
//	 UART2_Send_Byte(price[4]);
//	 UART2_Send_Byte(price[5]);
//	 UART2_Send_Byte(price[6]);
//	 UART2_Send_Byte(price[7]);
//	 UART2_Send_Byte(max_cups[0]);
//	 UART2_Send_Byte(max_cups[1]);
//	 UART2_Send_Byte(max_cups[2]);
//	 UART2_Send_Byte(max_cups[3]);
//	 UART2_Send_Byte(max_cups[4]);
//	 UART2_Send_Byte(max_cups[5]);
//	 UART2_Send_Byte(max_cups[6]);
//	 UART2_Send_Byte(max_cups[7]);
//	 UART2_Send_Byte(sold_cups[0]);
//	 UART2_Send_Byte(sold_cups[1]);
//	 UART2_Send_Byte(sold_cups[2]);
//	 UART2_Send_Byte(sold_cups[3]);
//	 UART2_Send_Byte(sold_cups[4]);
//	 UART2_Send_Byte(sold_cups[5]);
//	 UART2_Send_Byte(sold_cups[6]);
//	 UART2_Send_Byte(sold_cups[7]);
	 UART2_Send_Byte(set_num[21]);
	 UART2_Send_Byte(mixed_drink_config[0].powder_time[0]);
	 UART2_Send_Byte(mixed_drink_config[0].water_time[0]);
	 UART2_Send_Byte(mixed_drink_config[0].powder_time[1]);
	 UART2_Send_Byte(mixed_drink_config[0].water_time[1]);
	 UART2_Send_Byte(mixed_drink_config[1].powder_time[0]);
	 UART2_Send_Byte(mixed_drink_config[1].water_time[0]);
	 UART2_Send_Byte(mixed_drink_config[1].powder_time[1]);
	 UART2_Send_Byte(mixed_drink_config[1].water_time[1]);
	 UART2_Send_Byte(mixed_drink_config[2].powder_time[0]);
	 UART2_Send_Byte(mixed_drink_config[2].water_time[0]);
	 UART2_Send_Byte(mixed_drink_config[2].powder_time[1]);
	 UART2_Send_Byte(mixed_drink_config[2].water_time[1]);
	 UART2_Send_Byte(mixed_drink_config[3].powder_time[0]);
	 UART2_Send_Byte(mixed_drink_config[3].water_time[0]);
	 UART2_Send_Byte(mixed_drink_config[3].powder_time[1]);
	 UART2_Send_Byte(mixed_drink_config[3].water_time[1]);
	 UART2_Send_Byte(mixed_drink_config[4].powder_time[0]);
	 UART2_Send_Byte(mixed_drink_config[4].water_time[0]);
	 UART2_Send_Byte(mixed_drink_config[4].powder_time[1]);
	 UART2_Send_Byte(mixed_drink_config[4].water_time[1]);
	 UART2_Send_Byte(mixed_drink_config[4].powder_time[2]);
	 UART2_Send_Byte(mixed_drink_config[4].water_time[2]);
	 UART2_Send_Byte(0xFF);
	 send_on=0;
 }
}
void Save_Keydata(void)
{
	hot_temp_max=UART2_RxBuff[2];
	hot_temp_min=UART2_RxBuff[3];
	cold_temp_max=UART2_RxBuff[4];
	cold_temp_min=UART2_RxBuff[5];
	cold_temp_max1=UART2_RxBuff[6];
	cold_temp_min1=UART2_RxBuff[7];
	powder_time[0]=UART2_RxBuff[8];
	powder_time[1]=UART2_RxBuff[9];
	powder_time[2]=UART2_RxBuff[10];
	powder_time[3]=UART2_RxBuff[11];
	powder_time[4]=UART2_RxBuff[12];
	powder_time[5]=UART2_RxBuff[13];
	powder_time[6]=UART2_RxBuff[14];
	powder_time[7]=UART2_RxBuff[15];
	water_time[0]=UART2_RxBuff[16];
	water_time[1]=UART2_RxBuff[17];
	water_time[2]=UART2_RxBuff[18];
	water_time[3]=UART2_RxBuff[19];
	water_time[4]=UART2_RxBuff[20];
	water_time[5]=UART2_RxBuff[21];
	water_time[6]=UART2_RxBuff[22];
	water_time[7]=UART2_RxBuff[23];
	set_num[0]=UART2_RxBuff[24];
	set_num[1]=UART2_RxBuff[25];
	set_num[2]=UART2_RxBuff[26];
	set_num[3]=UART2_RxBuff[27];
	set_num[4]=UART2_RxBuff[28];
	set_num[5]=UART2_RxBuff[29];
	set_num[6]=UART2_RxBuff[30];
	set_num[7]=UART2_RxBuff[31];
	set_num[8]=UART2_RxBuff[32];
	set_num[9]=UART2_RxBuff[33];
	set_num[10]=UART2_RxBuff[34];
	set_num[11]=UART2_RxBuff[35];
	set_num[12]=UART2_RxBuff[36];
	set_num[13]=UART2_RxBuff[37];
	set_num[14]=UART2_RxBuff[38];
	set_num[15]=UART2_RxBuff[39];
	set_num[16]=UART2_RxBuff[40];
	set_num[17]=UART2_RxBuff[41];
	set_num[18]=UART2_RxBuff[42];
	set_num[19]=UART2_RxBuff[43];
	set_num[20]=UART2_RxBuff[44];
//	price[0]=UART2_RxBuff[45];
//	price[1]=UART2_RxBuff[46];
//	price[2]=UART2_RxBuff[47];
//	price[3]=UART2_RxBuff[48];
//	price[4]=UART2_RxBuff[49];
//	price[5]=UART2_RxBuff[50];
//	price[6]=UART2_RxBuff[51];
//	price[7]=UART2_RxBuff[52];
//	max_cups[0]=UART2_RxBuff[53];
//	max_cups[1]=UART2_RxBuff[54];
//	max_cups[2]=UART2_RxBuff[55];
//	max_cups[3]=UART2_RxBuff[56];
//	max_cups[4]=UART2_RxBuff[57];
//	max_cups[5]=UART2_RxBuff[58];
//	max_cups[6]=UART2_RxBuff[59];
//	max_cups[7]=UART2_RxBuff[60];
//	sold_cups[0]=UART2_RxBuff[61];
//	sold_cups[1]=UART2_RxBuff[62];
//	sold_cups[2]=UART2_RxBuff[63];
//	sold_cups[3]=UART2_RxBuff[64];
//	sold_cups[4]=UART2_RxBuff[65];
//	sold_cups[5]=UART2_RxBuff[66];
//	sold_cups[6]=UART2_RxBuff[67];
//	sold_cups[7]=UART2_RxBuff[68];
	set_num[21]=UART2_RxBuff[45];
	mixed_drink_config[0].powder_time[0]=UART2_RxBuff[46];
	mixed_drink_config[0].water_time[0]=UART2_RxBuff[47];
	mixed_drink_config[0].powder_time[1]=UART2_RxBuff[48];
	mixed_drink_config[0].water_time[1]=UART2_RxBuff[49];
	mixed_drink_config[1].powder_time[0]=UART2_RxBuff[50];
	mixed_drink_config[1].water_time[0]=UART2_RxBuff[51];
	mixed_drink_config[1].powder_time[1]=UART2_RxBuff[52];
	mixed_drink_config[1].water_time[1]=UART2_RxBuff[53];
	mixed_drink_config[2].powder_time[0]=UART2_RxBuff[54];
	mixed_drink_config[2].water_time[0]=UART2_RxBuff[55];
	mixed_drink_config[2].powder_time[1]=UART2_RxBuff[56];
	mixed_drink_config[2].water_time[1]=UART2_RxBuff[57];
	mixed_drink_config[3].powder_time[0]=UART2_RxBuff[58];
	mixed_drink_config[3].water_time[0]=UART2_RxBuff[59];
	mixed_drink_config[3].powder_time[1]=UART2_RxBuff[60];
	mixed_drink_config[3].water_time[1]=UART2_RxBuff[61];
	mixed_drink_config[4].powder_time[0]=UART2_RxBuff[62];
	mixed_drink_config[4].water_time[0]=UART2_RxBuff[63];
	mixed_drink_config[4].powder_time[1]=UART2_RxBuff[64];
	mixed_drink_config[4].water_time[1]=UART2_RxBuff[65];
	mixed_drink_config[4].powder_time[2]=UART2_RxBuff[66];
	mixed_drink_config[4].water_time[2]=UART2_RxBuff[67];
}
void SET_NUM(void)
{
	AUTO_Clean_flag=set_num[2];//开机清洗
	compressor_flag=set_num[3];
	led_enabled=set_num[5];
	if(set_num[6])C_fan_1=1;else C_fan_1=0;
	if(set_num[7])C_fan_2=1;else C_fan_2=0;
	if(set_num[8])C_fan_3=1;else C_fan_3=0;
	if(set_num[9])C_fan_4=1;else C_fan_4=0;
	//延迟
//	if(set_num[14]){Delay_enable[0]=1;Delay_enable[1]=1;}else{Delay_enable[0]=0;Delay_enable[1]=0;}
//	if(set_num[15]){Delay_enable[2]=1;Delay_enable[3]=1;}else{Delay_enable[2]=0;Delay_enable[3]=0;}
//	if(set_num[16]){Delay_enable[4]=1;Delay_enable[5]=1;}else{Delay_enable[4]=0;Delay_enable[5]=0;}
//	if(set_num[17]){Delay_enable[6]=1;Delay_enable[7]=1;}else{Delay_enable[6]=0;Delay_enable[7]=0;}
	//锁粉
	if(set_num[10]){ powder_onflag[0]=1;powder_onflag[1]=1;} else{ powder_onflag[0]=0;powder_onflag[1]=0;}
	if(set_num[11]){ powder_onflag[2]=1;powder_onflag[3]=1;} else{ powder_onflag[2]=0;powder_onflag[3]=0;}
	if(set_num[12]){ powder_onflag[4]=1;powder_onflag[5]=1;} else{ powder_onflag[4]=0;powder_onflag[5]=0;}
	if(set_num[13]){ powder_onflag[6]=1;powder_onflag[7]=1;} else{ powder_onflag[6]=0;powder_onflag[7]=0;}
	if(led_enabled){HAL_GPIO_WritePin(GPIOC,GPIO_PIN_8,GPIO_PIN_SET);}else{HAL_GPIO_WritePin(GPIOC,GPIO_PIN_8,GPIO_PIN_RESET);}
	if(set_num[18]){powder_interflag[0]=1;powder_interflag[1]=1;}else{powder_interflag[0]=0;powder_interflag[1]=0;}
	if(set_num[19]){powder_interflag[2]=1;powder_interflag[3]=1;}else{powder_interflag[2]=0;powder_interflag[3]=0;}
	if(set_num[20]){powder_interflag[4]=1;powder_interflag[5]=1;}else{powder_interflag[4]=0;powder_interflag[5]=0;}
	if(set_num[21]){powder_interflag[6]=1;powder_interflag[7]=1;}else{powder_interflag[6]=0;powder_interflag[7]=0;}
}

