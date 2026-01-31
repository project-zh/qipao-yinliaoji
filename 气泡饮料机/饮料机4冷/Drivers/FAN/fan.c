
#include "main.h"
#include "fan.h"
#include "Make.h"
// 风扇状态变量
uint8_t fan1,fan2,fan3,fan4,fan5,fan6;
uint8_t C_fan_1=1, C_fan_2=1, C_fan_3=1, C_fan_4=1, C_fan_5=1, C_fan_6=1;
uint8_t fan_standby_flag = 0;
uint32_t fan_timer1 = 0;
uint32_t fan_timer2 = 0;
uint32_t standby_timer = 0;
int MakeCupFlag;
	
uint32_t t_1s = 1000; // 1秒定时基准（可根据实际定时器调整）

// 风扇GPIO初始化
void fan_gpio_init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    __HAL_RCC_GPIOB_CLK_ENABLE();

    GPIO_InitStruct.Pin = GPIO_PIN_6|GPIO_PIN_7|GPIO_PIN_8|GPIO_PIN_9;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_PULLDOWN;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;    
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    // 默认全部关闭
		FAN1(0);
		FAN2(1);
		FAN3(1);
		FAN4(1);
}

// 风扇处理函数
void FanProcess(void)
{
    static uint8_t last_make_flag = 0;
		MakeCupFlag=GetMakingCupCount();
    // 待机时长到达1小时，风扇自动开启1分钟
    if(!MakeCupFlag)
    {
        if(standby_timer >= 3600) // 1小时
        {
            fan1=1;
           // fan2=1;
            fan_standby_flag = 1;
            fan_timer1 = 300;
           // fan_timer2 = 300;
            standby_timer = 0;
        }
    }

    // 制杯动作刚发生时，风扇立即开启1分钟
    if(MakeCupFlag && !last_make_flag)
    {
			if(making_flag & 0x01==1)
			{
				fan1=1;
			  fan_timer1 = 90;
			}  
				//fan2=1;
        //fan_timer2 = 90;
        standby_timer = 0;
    }
    last_make_flag = MakeCupFlag;

    // 定时关闭风扇


  
		
			if(fan1==1&&(making_flag&0x01)==1)
			{
				FAN1(1);
				fan_timer1=90;
				standby_timer=0;
			}
			if(making_flag!=0&&(making_flag&0x01)==0&&fan1==1)
			{
				FAN1(0);
			}

		
			
//风扇控制开关	
//    if(C_fan_2==1){FAN2(1);}else{
//        FAN2(0);
//    }   
//    if(C_fan_3==1){FAN3(1);}else{
//        FAN3(0);
//    }
//    if(C_fan_4==1){FAN4(1);}else{
//        FAN4(0);
//    }

    
    
    
}


