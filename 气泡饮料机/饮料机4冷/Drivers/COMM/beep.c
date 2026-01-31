/**
 ****************************************************************************************************
 * @file        beep.c
 * @author      正点原子团队(ALIENTEK)
 * @version     V1.0
 * @date        2020-04-20
 * @brief       蜂鸣器 驱动代码
 * @license     Copyright (c) 2020-2032, 广州市星翼电子科技有限公司
 ****************************************************************************************************
 * @attention
 *
 * 实验平台:正点原子 STM32F103开发板
 * 在线视频:www.yuanzige.com
 * 技术论坛:www.openedv.com
 * 公司网址:www.alientek.com
 * 购买地址:openedv.taobao.com
 *
 * 修改说明
 * V1.0 20200420
 * 第一次发布
 *
 ****************************************************************************************************
 */
#include "communication.h"
#include "beep.h"
#include "adc_m.h"
#include "fan.h"
#include "stmflash.h"
#include "water_level.h"
extern unsigned char compressor_flag;
extern uint32_t BeepAlarm_count;
extern uint32_t BeepAlarm_count1;
extern uint32_t compressor_timer;
extern uint32_t fan_timer1;
extern uint32_t fan_timer2;
extern int compressor_on;
extern uint8_t changed;
extern unsigned char AUTO_Clean_flag;
extern unsigned char Clean_flag ;
extern uint16_t Clean_channel;
extern uint8_t flag_hot_high;
extern uint8_t flag_cold1_low;
int compressor=0;
uint8_t is_first_power_on = 1;
uint8_t first_clean=1;
/**
 * @brief       初始化BEEP相关IO口, 并使能时钟
 * @param       无
 * @retval      无
 */
void beep_init(void)
{
    GPIO_InitTypeDef gpio_init_struct;
    BEEP_GPIO_CLK_ENABLE();                             /* BEEP时钟使能 */

    gpio_init_struct.Pin = BEEP_GPIO_PIN;               /* 蜂鸣器引脚 */
    gpio_init_struct.Mode = GPIO_MODE_OUTPUT_PP;        /* 推挽输出 */
    gpio_init_struct.Pull = GPIO_PULLUP;                /* 上拉 */
    gpio_init_struct.Speed = GPIO_SPEED_FREQ_HIGH;      /* 高速 */
    HAL_GPIO_Init(BEEP_GPIO_PORT, &gpio_init_struct);   /* 初始化蜂鸣器引脚 */

    BEEP(0);                                            /* 关闭蜂鸣器 */
}

static uint16_t beep_timer_cnt = 0; // 蜂鸣器定时计数
/**
 * @brief 蜂鸣器响一次，响300ms后自动关闭
 */
void beep_once(void)
{
    BEEP(1);                // 打开蜂鸣器
		beep_timer_cnt = 500;   // 计数300ms
}
void beep_timer_process(void)
{
    if(beep_timer_cnt > 0)
    {
        beep_timer_cnt--;
        if(beep_timer_cnt == 0)
        {
            BEEP(0); // 关闭蜂鸣器
        }
    }
}
/**
 * @brief 蜂鸣器报警函数
 */
void beep_Alarm(void)
{
    if(BeepAlarm_count > 1000)
    {
				BEEP(0);
    }
		if(BeepAlarm_count > 3000)
		{
			BeepAlarm_count=0;
		}
		if(BeepAlarm_count > 0 &&BeepAlarm_count < 1000)
		{
			if(BeepAlarm_count1 >200)
			{
				BeepAlarm_count1=0;
				BEEP_TOGGLE();
			}
		}
		
}
extern uint8_t last_compressor_on;
void compressor_control(void)
{		
		if(last_compressor_on  != compressor_on)
		{
							compressor_timer = 0;
		}
		if(compressor_flag==1)
		{
			if(compressor_on==1)
			{ 	
					
					if(compressor_timer >= 90 )
					{
							
						//HAL_GPIO_WritePin(GPIOC,GPIO_PIN_15,GPIO_PIN_SET);
						COMPRESSOR(1);

							compressor_timer = 0;
					}
			
			}
			else if(compressor_on==0)
			{
					
				 if(compressor_timer >= 180 )
					{
							COMPRESSOR(0);
							//HAL_GPIO_WritePin(GPIOC,GPIO_PIN_15,GPIO_PIN_RESET);
							compressor_timer = 0;
					}
			}
		}
		else
			{
				HAL_GPIO_WritePin(GPIOC,GPIO_PIN_15,GPIO_PIN_RESET);
				last_compressor_on=compressor_flag;
			}
			
			last_compressor_on  = compressor_on;
}
 
//extern uint8_t cleanover_state;
void PowerOnInit(void)
{
	uint32_t data;
	uint32_t  Re_Flashflag;
	
    if(is_first_power_on)
    {
				Re_Flashflag= FLASH_ReadWord(FLASH_FIRSTFLAG);
//				cleanover_state=0;
        beep_once(); 
				FAN1(1);
				//FAN2(1);
				EverydayCleanFlag.delay=0;
				EverydayCleanFlag.step=STATE_COMPLETE;//已完成无清洗
				WeekCleanFlag.delay=0;
				WeekCleanFlag.step=STATE_COMPLETE;//已完成无清洗
       fan_timer1 = 600; 
       //fan_timer2 = 600;
       is_first_power_on = 0;
			compressor_on=1;
			if(Re_Flashflag !=0xffffffff &&Re_Flashflag !=1)//保护
			{
				data =0xffffffff;
				FLASH_WriteWord(FLASH_FIRSTFLAG,data);
			}
			if(Re_Flashflag !=0xffffffff)
			{
				Flash_Init();
			}
			else
			{	
				data=1;
				FLASH_WriteWord(FLASH_FIRSTFLAG,data);
				changed =1;
			}
		 

    }
}
//开机清洗
void open_clean(void)
{
	if(first_clean)
	{
		if(AUTO_Clean_flag)
			{
					Clean_flag = 1;
					Clean_channel =0;
					CleanState_flag=ORDALLWISH;//普通全通道清洗
					first_clean=0;
				
			}
		}
}



