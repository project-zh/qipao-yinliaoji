/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    tim.c
  * @brief   This file provides code for the configuration
  *          of the TIM instances.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2024 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "tim.h"
#include "communication.h"
#include "beep.h"
#include "water_level.h"
#include "adc_m.h"
#include "usart.h"
#include <string.h>
#include "fan.h"
#include "Make.h"
#include "wifi.h"
#include "device.h"
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

TIM_HandleTypeDef htim2;
TIM_HandleTypeDef htim3;

uint16_t send_time=0;
uint32_t Sterilization_count = 0;
uint32_t Clean_count = 0;
uint32_t WeekClean_count = 0;
uint32_t EverydayClean_count = 0;
uint32_t BeepAlarm_count = 0;
uint32_t BeepAlarm_count1 = 0;
uint32_t cnt_50ms =0;
 uint32_t cnt_1s = 0;
 uint32_t cnt_10s = 0;
 uint32_t cnt_60s = 0;
uint16_t uart1_send_timeout_cnt;
uint8_t uart1_send_flag;
uint8_t powder_end;
 uint16_t Adc_Count=0;
 uint32_t compressor_timer;
 uint16_t cold_waterout_time=0;
 uint32_t cool_valve1_time=0;
uint32_t cool_valve2_time=0;
extern uint32_t fan_timer1;
extern uint32_t fan_timer2;
extern uint32_t standby_timer;
extern uint16_t powder_back_time;
extern uint8_t making_flag;
extern uint32_t channel_time[8];
extern uint8_t powder_num;
extern uint32_t compressor_starttime;
extern unsigned char compressor_flag;
extern uint8_t cold1_flag;
extern uint16_t HEATER_time;
extern uint8_t next_delay;
/* TIM2 init function */
void MX_TIM2_Init(void)
{

  /* USER CODE BEGIN TIM2_Init 0 */

  /* USER CODE END TIM2_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};

  /* USER CODE BEGIN TIM2_Init 1 */

  /* USER CODE END TIM2_Init 1 */
  htim2.Instance = TIM2;
  htim2.Init.Prescaler = 1-1;
  htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim2.Init.Period = 8400-1;
  htim2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim2.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim2) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim2, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_UPDATE;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim2, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM2_Init 2 */

  /* USER CODE END TIM2_Init 2 */
	 //ADC������ʱ��
  HAL_TIM_Base_Start_IT(&htim2); 


}
/* TIM3 init function */
void MX_TIM3_Init(void)
{
  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};

  htim3.Instance = TIM3;
  htim3.Init.Prescaler = 168-1;
  htim3.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim3.Init.Period = 500-1;
  htim3.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim3.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim3) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim3, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim3, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
	HAL_TIM_Base_Start_IT(&htim3);
}
void HAL_TIM_Base_MspInit(TIM_HandleTypeDef* tim_baseHandle)
{

  if(tim_baseHandle->Instance==TIM2)
  {
  /* USER CODE BEGIN TIM2_MspInit 0 */

  /* USER CODE END TIM2_MspInit 0 */
    /* TIM2 clock enable */
    __HAL_RCC_TIM2_CLK_ENABLE();

    /* TIM2 interrupt Init */
    HAL_NVIC_SetPriority(TIM2_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(TIM2_IRQn);
  /* USER CODE BEGIN TIM2_MspInit 1 */

  /* USER CODE END TIM2_MspInit 1 */
  }
	else if(tim_baseHandle->Instance==TIM3)
  {
  /* USER CODE BEGIN TIM3_MspInit 0 */

  /* USER CODE END TIM3_MspInit 0 */
    /* TIM3 clock enable */
    __HAL_RCC_TIM3_CLK_ENABLE();
  /* USER CODE BEGIN TIM3_MspInit 1 */
		HAL_NVIC_SetPriority(TIM3_IRQn, 0, 1);
		HAL_NVIC_EnableIRQ(TIM3_IRQn);
  /* USER CODE END TIM3_MspInit 1 */
  }
}

void HAL_TIM_Base_MspDeInit(TIM_HandleTypeDef* tim_baseHandle)
{

  if(tim_baseHandle->Instance==TIM2)
  {
  /* USER CODE BEGIN TIM2_MspDeInit 0 */

  /* USER CODE END TIM2_MspDeInit 0 */
    /* Peripheral clock disable */
    __HAL_RCC_TIM2_CLK_DISABLE();

    /* TIM2 interrupt Deinit */
    HAL_NVIC_DisableIRQ(TIM2_IRQn);
  /* USER CODE BEGIN TIM2_MspDeInit 1 */

  /* USER CODE END TIM2_MspDeInit 1 */
  }
	 else if(tim_baseHandle->Instance==TIM3)
  {
  /* USER CODE BEGIN TIM3_MspDeInit 0 */

  /* USER CODE END TIM3_MspDeInit 0 */
    /* Peripheral clock disable */
    __HAL_RCC_TIM3_CLK_DISABLE();
  /* USER CODE BEGIN TIM3_MspDeInit 1 */
			HAL_NVIC_DisableIRQ(TIM3_IRQn);
  /* USER CODE END TIM3_MspDeInit 1 */
  }
}

/* USER CODE BEGIN 1 */
// Callback function for timer interrupt handling
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
		int i;

    if(htim==(&htim3))
    {
				cnt_50ms++;
				cnt_1s++;
        cnt_10s++;
        cnt_60s++;
				beep_timer_process();
				next_delay--;
			if (mixed_drink_active) {
				CheckMixedDrinkProgress();
		}
			if(next_delay==0)
			{
				 StartNextCommand();
			}
			/* 新增：送粉电机PWM更新 */
        powder_pwm_update();
				mixer_pwm_update();
				if(cnt_1s >= 1000) // Set time 1ms per interrupt
        {
					send_time++;
					Keyboard_init();
           cnt_1s = 0;
					compressor_timer++;
					FAN_time();
					cold_waterout_time--;
				
					cool_valve1_time++;
					
					
					cool_valve2_time++;
					
					if(cold_waterout_time==0)
					{
						cpump_off(4);///关闭4循环泵
					}
					compressor_starttime--;
					if(compressor_starttime==0&&cold1_flag==0)
					{
						cold1_flag=1;
					}
					PumpProtect();
					Screen_Send_control();
					Clean_Delay();
				}
				if(send_time>=5)
				{
					send_time=0;
					if(making_flag==0)
					{
					Keyboard_tempSend();
					}
				}
					powder_back_time--;
					if(powder_back_time==0)
				{
					
					powder_stop(powder_num+1);
				}
				Sterilization_count++;//Sterilization counter
				Clean_count++;//Cleaning counter
				BeepAlarm_count++;//Buzzer alarm counter
				BeepAlarm_count1++;
				Clean_Control();
				
			
				// 通道制作控制
        for (i = 0; i < 8; i++)
        {
						Stirring_Pwm(i);
            if (making_flag & (1 << i))
            {
                channel_time[i]++;  // 通道计时器每1ms +1
                if(make_type[i]==Make_Int_Water)
                {
                    Int_Water(i);
                }
                else if(make_type[i]==Make_Int_Powder)
                {
                    Int_Powder(i);
                }
                else if(make_type[i]==Make_Same_Water_Powder)
                {
                    Same_Water_Powder(i);
                }
            }
						
        }
				
				Var_Protection();
    }
}


void  Clean_Delay(void)
{
		WeekClean_count++;
		EverydayClean_count++;

		if(EverydayClean_count >EverydayCleanFlag.delay)
		{
			EverydayClean();
			EverydayClean_count=0;
		}
		if(WeekClean_count >WeekCleanFlag.delay)
		{
			WeekClean();
			WeekClean_count=0;
		}
}


void  Var_Protection(void)
{
		if(compressor_timer==0xFFFFFFFF)
		{
			compressor_timer =0;
		}
		if(Clean_count ==0xFFFFFFFF)
		{
			Clean_count=0;
		}
		if(Sterilization_count ==0xFFFFFFFF)
		{
			Sterilization_count=0;
		}
		if(BeepAlarm_count ==0xFFFFFFFF)
		{
			BeepAlarm_count=0;
		}
		if(BeepAlarm_count1 ==0xFFFFFFFF)
		{
			BeepAlarm_count1=0;
		}
			if(WeekClean_count ==0xFFFFFFFF)
		{
			WeekClean_count=0;
		}
			if(EverydayClean_count ==0xFFFFFFFF)
		{
			EverydayClean_count=0;
		}
			if(cold_waterout_time==0xFFFF)
			{
				cold_waterout_time=0;
			}
//			if(cool_valve1_time==0xFFFF)
//		{
//			cool_valve1_time=0;
//		}
//			if(cool_valve2_time==0xFFFF)
//		{
//			cool_valve2_time=0;
//		}
}
/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
void FAN_time(void)
{
	

             
        if(fan_timer1 > 0) fan_timer1--;
//        if(fan_timer2 > 0) fan_timer2--;
        if(standby_timer < 0xFFFFFFFF) standby_timer++;
				if(fan_timer1 == 0)
				{
						FAN1(0);
						fan1=0;
				}
//				if(fan_timer2 == 0)
//				{
//					FAN2(0);
//					fan2=0;
//				}
			
			
}

void Screen_Send_control(void)
{

    if(uart1_send_flag)
    {
        uart1_send_timeout_cnt = 0;
        uart1_send_flag = 0;
    }
    else
    {
        uart1_send_timeout_cnt++;
        if(uart1_send_timeout_cnt >= 5)
        {
            Uart1Rec.FRecOk = 0;
            Uart1Rec.NumRx = 0;
            Uart1Rec.NumRxMax = 0;
            memset(Uart1RxData, 0, 300);
            uart1_send_timeout_cnt = 0;
            // �ص㣺��������1���գ�HAL�⣩
            HAL_UART_Receive_IT(&UART1_Handler, (uint8_t *)aRxBuffer, RXBUFFERSIZE);
        }
    }
}
/* USER CODE END 1 */
