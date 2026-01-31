/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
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
#include "main.h"
#include "adc.h"
#include "dma.h"
#include "tim.h"
#include "gpio.h"
#include "beep.h"
#include "communication.h"
#include "water_level.h"
#include "fan.h"
#include "adc_m.h"
#include "usart.h"
#include "wifi.h"
/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "adc_m.h"
#include "stmflash.h"
#include "device.h"
#include "Make.h"
#include "SCREEN_MAKE.h"
#include "cmsis_armcc.h"
/* USER CODE END PV */
/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
uint16_t Clean_channel=0;
extern uint8_t cold1_flag;
extern uint8_t cold_flag;
extern uint8_t led_enabled;
extern uint8_t send_on;
/** 
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{
  HAL_Init();
  SystemClock_Config();
  MX_GPIO_Init();
  MX_DMA_Init();
  MX_ADC1_Init();
  MX_TIM2_Init();
	MX_TIM3_Init();
  /* USER CODE BEGIN 2 */
	uart_init(9600);              //?????USART1
	uart2_init(9600);             //?????USART2
	water_level_Init();
	fan_gpio_init();
	beep_init();
	device_init();
	powder_pwm_init();
  mixer_pwm_init();  // 新增搅拌电机PWM初始化
  //DMA ADC???
  ADC_Sample_Start();
	cold1_flag=1;
	cold_flag=1;
	send_on=1;   
	InitMixedDrinkConfig();
  while (1)
  {
    PowerOnInit();
		//open_clean();
		water_level_control();
		TempControl();
    compressor_control();
		FanProcess();
		Keyboard_Frame_Handle();
		Flash_WriteChangedData();
		DealReciveData(Clean_channel);
//    Screen_Make_Task();
//		Screen_Make_Test();
		
		if(Cmd_rst)
		{
			Stm32_SoftReset();
		}
		if(led_enabled){HAL_GPIO_WritePin(GPIOC,GPIO_PIN_8,GPIO_PIN_SET);}else{HAL_GPIO_WritePin(GPIOC,GPIO_PIN_8,GPIO_PIN_RESET);}
		if(HAL_GPIO_ReadPin(GPIOD, GPIO_PIN_10)==0&&HAL_GPIO_ReadPin(GPIOD, GPIO_PIN_11)==0)
		{
			save_mode[0]=0;
			save_mode[1]=0;
			save_mode[2]=0;
			save_mode[3]=0;
			save_mode[4]=0;
			save_mode[5]=0;
			save_mode[6]=0;
			save_mode[7]=0;
		}else if(HAL_GPIO_ReadPin(GPIOD, GPIO_PIN_10)==1&&HAL_GPIO_ReadPin(GPIOD, GPIO_PIN_11)==0)
		{
			save_mode[0]=1;
			save_mode[1]=1;
			save_mode[2]=1;
			save_mode[3]=1;
			save_mode[4]=1;
			save_mode[5]=1;
			save_mode[6]=1;
			save_mode[7]=1;
		}else if(HAL_GPIO_ReadPin(GPIOD, GPIO_PIN_10)==0&&HAL_GPIO_ReadPin(GPIOD, GPIO_PIN_11)==1)
		{
			save_mode[0]=2;
			save_mode[1]=2;
			save_mode[2]=2;
			save_mode[3]=2;
			save_mode[4]=2;
			save_mode[5]=2;
			save_mode[6]=2;
			save_mode[7]=2;
		}
		//风扇
		SET_NUM();
  }
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 8;
  RCC_OscInitStruct.PLL.PLLN = 168;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 4;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_5) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
 void Stm32_SoftReset(void)
 {
   __set_FAULTMASK(1);//禁止所有的可屏蔽中断
   HAL_NVIC_SystemReset();//软件复位
 }
