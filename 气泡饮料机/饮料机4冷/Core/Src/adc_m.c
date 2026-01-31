#include "adc_m.h"
#include "fan.h"
#include "gpio.h"
#include "communication.h"
//ADC_DMA
uint16_t dma_i;
uint16_t adc1_val_buf[ADC1_CHANNEL_CNT*ADC1_CHANNEL_FRE]; //传递给DMA存放多通道采样值的数组
uint32_t adc1_aver_val[ADC1_CHANNEL_CNT] = {0}; //计算多通道的平均采样值的过程数组
uint16_t value[ADC1_CHANNEL_CNT] = {0};//多通道的平均采样值的数组
uint16_t value_max[ADC1_CHANNEL_CNT] = {0};
extern uint8_t making_flag;
uint16_t HEATER_time;
//////////////////////// ADC测量值
uint16_t AD_hot = 0;     // 热探 AD值(PC4)
uint16_t AD_cold1 = 0;   // 冷藏1 AD值(PC5)
uint16_t AD_cold2 = 0;   // 冷藏2 AD值(PB0)
uint16_t AD_cold3 = 0;   // 冷探 AD值(PB1)

// 实际温度值
int temp_hot = 0;    // 热探温度
int temp_cold1 = 0;  // 冷藏1温度
int temp_cold2 = 0;  // 冷藏2温度
int temp_cold = 0;   // 冷探温度
extern uint8_t cold1_flag;
extern uint8_t cold_flag;
// 热敏电阻查找表 (0-100°C)
const float RT[101] = {
    32660,31040,29500,28060,26680,25400,24180,23020,21920,20880,19900,18970,18090,17260,16460,
    15710,15000,14320,13680,13070,12490,11940,11420,10920,10450,10000,9574,9166,8778,8408,8058,
    7722,7404,7098,6808,6532,6268,6016,5776,5546,5326,5118,4918,4726,4544,4368,4202,4042,3888,3742,
    3602,3468,3340,3216,3098,2986,2878,2774,2674,2580,2488,2400,2316,2234,2158,2082,2012,1942,1876,
    1813,1751,1693,1637,1582,1530,1480,1432,1385,1341,1298,1256,1216,1178,1141,1105,1071,1038,1006,
    975,945.2,916.4,888.8,862,836.4,811.4,787.4,764.2,741.8,720.2,699.4,679.2
};
///////////////////


uint16_t adcValues[4];  // 锟芥储 4 锟斤拷通锟斤拷锟斤拷值
// 锟铰度匡拷锟斤拷状态锟斤拷锟斤拷
uint16_t hot_temp_state = 0;     // 锟饺匡拷状态
uint16_t cold_temp_state = 0;    // 锟斤拷锟斤拷状态

// 锟铰讹拷锟斤拷值锟斤拷锟斤拷
uint8_t hot_temp_max = 30;
uint8_t hot_temp_min = 10;
uint8_t cold_temp_max = 5;
uint8_t cold_temp_min = 1;
uint8_t cold_temp_max1 = 8;
uint8_t cold_temp_min1 = 2;


uint8_t flag_hot_high = 0;
uint8_t flag_hot_low = 0;
uint8_t flag_cold1_high = 0;
uint8_t flag_cold1_low = 0;
uint8_t flag_cold2_high = 0;
uint8_t flag_cold2_low = 0;
uint8_t flag_cold3_high = 0;
uint8_t flag_cold3_low = 0;
uint8_t hot_water_allow=0;
uint8_t cold_water_allow=0;
uint8_t hot_temp_low;
uint8_t cold_temp_high;
extern uint8_t low1;
extern uint8_t low2;
extern uint8_t high1;
extern uint8_t high2;
extern uint16_t adcBuffer[10];
extern unsigned char Clean_flag ;//0不清洗
//extern uint8_t cleanover_state;
extern uint32_t cool_valve2_time;
extern uint32_t cool_valve1_time;
int compressor_on = 1;
uint16_t cool_valve2_state=0;
uint16_t cool_valve1_state=0;
uint16_t last_cool_valve1_state=0;
uint16_t last_cool_valve2_state=0;
uint8_t last_compressor_on=0;
// 锟斤拷锟斤拷状态
uint8_t current_hot_control_state = 0;
uint8_t current_cold_control_state = 0;
uint8_t current_cold1_control_state = 0;
uint8_t current_compressor1_request = 0;
uint8_t current_compressor2_request = 0;
//////////////////////////
void ADC_Sample_Start(void){
  if(HAL_ADC_Start_DMA(&hadc1, (uint32_t*)&adc1_val_buf, (ADC1_CHANNEL_CNT * ADC1_CHANNEL_FRE)) != HAL_OK)
  {
    Error_Handler(); 
  }
}

void ADC_Process(void)
{
  //处理DMA数据
  for(dma_i = 0; dma_i < ADC1_CHANNEL_CNT; dma_i++)
  {
    adc1_aver_val[dma_i] = 0;
  }
  /* 在采样值数组中分别取出每个通道的采样值并求和 */
  for(dma_i = 0; dma_i < ADC1_CHANNEL_FRE; dma_i++)
  {
    adc1_aver_val[0] +=  adc1_val_buf[dma_i*ADC1_CHANNEL_CNT+0];
    adc1_aver_val[1] +=  adc1_val_buf[dma_i*ADC1_CHANNEL_CNT+1];
    adc1_aver_val[2] +=  adc1_val_buf[dma_i*ADC1_CHANNEL_CNT+2];
		adc1_aver_val[3] +=  adc1_val_buf[dma_i*ADC1_CHANNEL_CNT+3];
  }
  /* 依次对每个通道采样值求平均值 */
  for(dma_i = 0; dma_i < ADC1_CHANNEL_CNT; dma_i++)
  {
    value[dma_i] = adc1_aver_val[dma_i] / ADC1_CHANNEL_FRE;
  }
}


void TempControl(void)
{
		int j;
		uint16_t temp_calc;
		
		for(j = 0; j < 100; j++) 
	{
        temp_calc = (uint16_t)(4.7 * 6206 / (4.7 + 3+RT[j]/1000));
        
        if (value[0] > temp_calc)
				{
					temp_hot = j;
				}					
        if (value[1] > temp_calc) 
				{
					temp_cold = j;
				}
        if (value[2] > temp_calc)
				{
				 temp_cold1= j;
				}

        if (value[3] > temp_calc)
				{
					temp_cold2= j;
				}				
    }
	    // 4. 处理无效值
    if(value[0] == 0) temp_hot = 0;
    if(value[1] == 0) temp_cold = 0;
    if(value[2] == 0) temp_cold1= 0;
    if(value[3] == 0) temp_cold2= 0;
    
    // 5. 更新传感器状态
    hot_temp_state = (temp_hot == 0) ? 1 : 0;
    cold_temp_state = (value[1] <= 0x000F) ? 1 : 0;
		// 6. 热控逻辑
    if(temp_hot <= hot_temp_min) 
			{
				current_hot_control_state = 1;  // 启动加热
				flag_hot_low = 1;
        flag_hot_high = 0;
				hot_water_allow	=	0	;
				hot_temp_low=1;
       // HAL_GPIO_WritePin(GPIOC, GPIO_PIN_3, GPIO_PIN_SET);
    } 
    else if(temp_hot > hot_temp_max) {
        current_hot_control_state = 2; // 停止加热
        //HAL_GPIO_WritePin(GPIOC, GPIO_PIN_3, GPIO_PIN_RESET);
			 flag_hot_high = 1;
       flag_hot_low = 0;
			 hot_water_allow	=	1;
			 hot_temp_low=0;
    }
    else {
        current_hot_control_state = 0;  // 保持状态
				flag_hot_high = 0;
        flag_hot_low = 0;
				hot_water_allow	=	1;
				hot_temp_low=0;
    }
		
		if(low1==0&&CleanState_flag==STOPWISH)
		{
			//关闭加热器
//			HEATER(0);
		}
		else
		{
			if(current_hot_control_state == 1 && Clean_flag ==0)
			{
				//cl
//				HEATER(1);
				current_hot_control_state=0;
			}
			if(current_hot_control_state == 2)
			{
				//HEATER(0);
				if(making_flag == 0)//制作标志位
				{
					//关闭加热器
//					HEATER(0);
				}
				current_hot_control_state=0;
			}	
	}
		
		
		
    
    // 7. 冷控逻辑
    if(temp_cold >= cold_temp_max) {
        current_cold_control_state = 1;
				current_compressor1_request = 1;
         flag_cold1_high = 1;
         flag_cold1_low = 0;
				 cold_water_allow=0;
				cold_temp_high=1;
        //HAL_GPIO_WritePin(GPIOF, GPIO_PIN_14, GPIO_PIN_SET);
    } 
    else if(temp_cold <= cold_temp_min) {	
        current_cold_control_state = 2;
					current_compressor1_request = 0;
					flag_cold1_high = 0;
          flag_cold1_low = 1;
					cold_water_allow=1;
					cold_temp_high=0;
      
    }
    else {
        current_cold_control_state = 0;
				current_compressor1_request = 2;
            flag_cold1_high = 0;
            flag_cold1_low = 0;
						cold_water_allow=1;
						cold_temp_high=0;
    }
     if(current_cold_control_state == 1)
    {
       if(cold_flag){
        cool_valve1_state = 0;
			//last_cool_valve1_state=0;
         HAL_GPIO_WritePin(GPIOE, GPIO_PIN_1, GPIO_PIN_SET);
			 }
			 else
			{
				HAL_GPIO_WritePin(GPIOE, GPIO_PIN_1, GPIO_PIN_RESET);
				cool_valve1_state = 1;
			}
    }
    if(current_cold_control_state == 2)
    {
        if(making_flag == 0)
        {
            cool_valve1_state = 1;
           // HAL_GPIO_WritePin(GPIOC, GPIO_PIN_14, GPIO_PIN_RESET);
        }
    }
    // 8. 冷藏1控制逻辑
    if(temp_cold1 >= cold_temp_max1)
		{
        current_cold1_control_state = 1;
			  current_compressor2_request = 1;
         flag_cold2_high = 1;
         flag_cold2_low = 0;
    
    } 
    if(temp_cold1 <= cold_temp_min1) 
		{
        current_cold1_control_state = 2;
				current_compressor2_request = 0;
            flag_cold2_high = 0;
            flag_cold2_low = 1;
        
    }
    if(temp_cold1 <cold_temp_max1&&temp_cold1 >cold_temp_min1)
		{
				current_cold1_control_state = 0;
				current_compressor2_request = 2;
            flag_cold2_high = 0;
            flag_cold2_low = 0;
    }
		if(current_cold1_control_state == 1)
    {
			if(cold1_flag)
			{
				HAL_GPIO_WritePin(GPIOE, GPIO_PIN_0,GPIO_PIN_SET);
			cool_valve2_state=0;
			}
			else
			{
				HAL_GPIO_WritePin(GPIOE, GPIO_PIN_0,GPIO_PIN_RESET);
				cool_valve2_state=1;
			}
			

			//last_cool_valve2_state=0;
		}
		if(current_cold1_control_state == 2)
    {
			cool_valve2_state=1;
			
//				HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13,GPIO_PIN_RESET);
//					fan3=0;
//					fan4=0;
			
		}
		
	
			if(last_cool_valve2_state  != cool_valve2_state)
		{
			cool_valve2_time=0;
		}
				if(cool_valve2_state==1)
			{
					if(cool_valve2_time>=180)
					{
					HAL_GPIO_WritePin(GPIOE, GPIO_PIN_0,GPIO_PIN_RESET);
//					fan3=0;
//					fan4=0;
					}
			}			
			last_cool_valve2_state=cool_valve2_state;

			
			
			
		if(last_cool_valve1_state  != cool_valve1_state)
		{
			cool_valve1_time=0;
		}
				if(cool_valve1_state==1)
			{
		
				if(cool_valve1_time>=180)
					{
						HAL_GPIO_WritePin(GPIOE, GPIO_PIN_1,GPIO_PIN_RESET);
					}
			}			
			last_cool_valve1_state=cool_valve1_state;
		
	
		
	
		
       
				
					if(current_compressor1_request ==1 || current_compressor2_request ==1)
						{
							if(low2!=0)
							{
							compressor_on = 1;
						}else
							{
							compressor_on =0;
								COMPRESSOR(0);
							}
					}
					if(current_compressor1_request ==0 && current_compressor2_request ==0)
						{
							compressor_on = 0;
						}
			
    
}
