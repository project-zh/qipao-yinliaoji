#include "main.h"
#include "water_level.h"
#include "beep.h"
#include "wifi.h"
#include "communication.h"
uint8_t high1;
uint8_t high2;
uint8_t low1=0;
uint8_t low2=0;
uint8_t water_low_flag = 0; // 水位不足标志
uint8_t water_pump1_flag = 0; // 水泵工作标志
uint8_t water_pump2_flag = 0; 
uint8_t pump_running = 0; // 水泵运行标志
uint8_t pump_protection_enabled = 0; // 水泵保护标志
uint8_t pump_timeout_flag = 0; // 水泵超时标志
uint32_t pump_timer=0;
//extern uint8_t cleanover_state;
extern unsigned char Clean_flag;
#define PUMP_TIMEOUT_MS  300
void water_level_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStruct = {0};

	// 使能GPIO时钟
	__HAL_RCC_GPIOD_CLK_ENABLE();
	__HAL_RCC_GPIOB_CLK_ENABLE();


	// 输入初始化 PD9, PD8
	GPIO_InitStruct.Pin = GPIO_PIN_9 | GPIO_PIN_8|GPIO_PIN_10|GPIO_PIN_11 ;
	GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
	GPIO_InitStruct.Pull = GPIO_PULLUP;
	HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);
	
	// 输入初始化 PB15，PB14
	GPIO_InitStruct.Pin = GPIO_PIN_14| GPIO_PIN_15 ;
	GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
	GPIO_InitStruct.Pull = GPIO_PULLUP;
	HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
	//PC13 PE10 PE11 PE2
	GPIO_InitStruct.Pin =  GPIO_PIN_2 | GPIO_PIN_11|GPIO_PIN_10;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_PULLUP;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
	HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);
	// 默认关闭所有泵
	HAL_GPIO_WritePin(GPIOE, GPIO_PIN_2 | GPIO_PIN_11|GPIO_PIN_10, GPIO_PIN_RESET);
	// 输出初始化 PC13
	GPIO_InitStruct.Pin = GPIO_PIN_13 ;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_PULLUP;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
	HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);
	HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13,GPIO_PIN_RESET);
}

void water_level_control(void)
{
	// 读取引脚电平（HAL库方式）
	high1 = HAL_GPIO_ReadPin(GPIOD, GPIO_PIN_9);
	high2 = HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_15);
	low1  = HAL_GPIO_ReadPin(GPIOD, GPIO_PIN_8);
	low2  = HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_14);
	if(pump_protection_enabled || pump_timeout_flag)
	{
		//StopWaterPump(); // 如果保护已启用或超时，停止水泵
		water_pump1_flag = 0; // 重置水泵工作标志
		water_pump2_flag = 0; // 重置水泵工作标志
		return; // 如果保护已启用或超时，直接返回
	}
	if (low1 == 0 && low2 == 0) //// 低水位，需补水
	{
	//	WATER_PUMP0(1);
    water_pump1_flag = 1; // 设置水泵工作标志
		water_pump2_flag = 1; // 设置水泵工作标志
	}
	else if (low1 == 0 && high2 == 0)//1低 2高
	{
	//	WATER_PUMP0(1);
		water_pump1_flag = 1; // 设置水泵工作标志
		water_pump2_flag = 0; // 设置水泵工作标志
	}
	else if (low1 == 0 && low2 != 0 && high2 != 0)//一低二中
	{
	//	WATER_PUMP0(1);
		water_pump1_flag = 1; // 设置水泵工作标志
		water_pump2_flag = 1; // 设置水泵工作标志
	}
	else if (low1 != 0 && high1 != 0 && low2 == 0)//一中二低
	{
	//	WATER_PUMP0(1);
		water_pump1_flag = 1; // 设置水泵工作标志
		water_pump2_flag = 1; // 设置水泵工作标志
	}
	else if (low1 != 0 && high1 != 0 && low2 != 0 && high2 != 0)//一中二中
	{
	//	WATER_PUMP0(1);
		water_pump1_flag = 1; // 设置水泵工作标志
		water_pump2_flag = 1; // 设置水泵工作标志
	}
	else if (low1 != 0 && high1 != 0 && high2 == 0)//一中二高
	{
	//	WATER_PUMP0(1);
		water_pump1_flag = 1; // 设置水泵工作标志
		water_pump2_flag = 0; // 设置水泵工作标志

	}
	else if (high1 == 0 && low2 == 0)//一高二低
	{
	//	WATER_PUMP0(1);
		water_pump1_flag = 0; // 设置水泵工作标志
		water_pump2_flag = 1; // 设置水泵工作标志
	 
	}
	else if (high1 == 0 && low2 != 0 && high2 != 0)//一高二中
	{
	//	WATER_PUMP0(1);
		water_pump1_flag = 0; // 设置水泵工作标志
		water_pump2_flag = 1; // 设置水泵工作标志
	}
	else if (high1 == 0 && high2 == 0)//一高二高
	{
		//WATER_PUMP0(0);
		water_pump1_flag = 0; // 设置水泵工作标志
		water_pump2_flag = 0; // 设置水泵工作标志
		
	}
	if(Clean_flag ==0)
	{
	if(low2!=0)
	{
		CPUMP_6(1); 
	}
	else
	{
		CPUMP_6 (0); 
	}
//	if (high1 == 0) 
//	{
//		WATER_PUMP1(0);
//	}
//	else
//	{
//		WATER_PUMP1(1);
//	}
	if (high2 == 0) 
	{
		WATER_PUMP2(0);
		StopWaterPump(); // 停止水泵
	}
	else
	{
		WATER_PUMP2(1);
		StartWaterPump(); // 启动水泵
	}
//	if(water_pump1_flag == 1||water_pump2_flag == 1)
//	{
//		StartWaterPump(); // 启动水泵
//		//WATER_PUMP0(1);
//	}
//	if(water_pump1_flag == 0 && water_pump2_flag == 0)
//	{
//		//WATER_PUMP0(0);
//		StopWaterPump(); // 停止水泵
//	
//	}
if(low1==0||low2==0)
	{
		beep_Alarm();
		water_low_flag=1;
	}
	else{
		if(	water_low_flag==1)
		{
			BEEP(0);
		}
		water_low_flag=0;
	}
	
}
}
void PumpProtect(void)
{
    // 如果抽水泵正在运行
    if(pump_running) 
    {

        pump_timer += 1; // 假设每100ms调用一次，根据实际定时器间隔调整


        // 检查是否超时
        if(pump_timer >= PUMP_TIMEOUT_MS) 
        {

            WATER_PUMP0(0);
						WATER_PUMP1(0);
						WATER_PUMP2(0);
            pump_running = 0;
            pump_timeout_flag = 1;
            pump_protection_enabled = 1;
            pump_timer = 0;
        }
    }
    else 
    {
        // 如果泵没有运行，重置计时器
        if(!pump_protection_enabled) 
        {
            pump_timer = 0;
        }
    }
}

/**
* @fn void ResetPumpProtection(void)
* @brief 重置抽水泵保护状态，允许重新启动抽水泵
* @param 无
* @retval 无
*/
void ResetPumpProtection(void)
{
    pump_timeout_flag = 0;
    pump_protection_enabled = 0;
    pump_timer = 0;
}

/**
* @fn void StartWaterPump(void)
* @brief 安全启动抽水泵，会检查保护状态
* @param 无
* @retval 无
*/
void StartWaterPump(void)
{
    if(!pump_protection_enabled && !pump_timeout_flag)
    {
        WATER_PUMP0(1);
        pump_running = 1;
        // pump_timer = 0;
    }
}

/**
* @fn void StopWaterPump(void)
* @brief 停止抽水泵
* @param 无
* @retval 无
*/
void StopWaterPump(void)
{
  	WATER_PUMP0(0);
    pump_running = 0;
    pump_timer = 0;
}
