#include "communication.h"
#include "device.h"
#include "beep.h"
#include "water_level.h"
#include "adc_m.h"
extern unsigned char Clean_flag ;
extern uint32_t Clean_count;
extern uint16_t Clean_channel;
extern unsigned char Clean_flag ;
extern unsigned char CleanState_flag;//1为全部清洗，2为单通道清洗
extern uint8_t making_flag;//制作
extern  uint16_t cold_waterout_time;
extern unsigned char clean_state;
extern unsigned char compressor_flag;
CLEANFlAG EverydayCleanFlag;
CLEANFlAG WeekCleanFlag;
uint32_t compressor_starttime=0;
//uint8_t cleanover_state =0;
/***pwm***/
#define PWM_PERIOD 100     
#define BRIGHTNESS_LEVELS 10 
uint8_t Stirring_Flag[12];
uint16_t duty[12];
uint16_t pwmCounter[12]={0,0,0,0,0,0,0,0,0,0,0,0};  
uint8_t cold1_flag;
uint8_t cold_flag;
extern unsigned char speed_mixdelay[12];	//(0-10) static volatile 
/**
 * @brief       全部清洗或者通道清洗
 * @param       Channel_id:通道号
 * @retval      无
 */

void DealReciveData(uint16_t Channel_id)
{
	if(making_flag !=0 && Clean_flag ==1 )//如果在制作的时候不进行清洗
	{
		Clean_flag =0;
	}
	if(Clean_flag ==1 && making_flag ==0)
		{
			switch(Channel_id)
			{
				case ALLWISH:
					
						Reset_Value();//初始化全部关闭
						SetAllValue(VALUE1,0);//送粉
						SetAllValue(VALUE2,1);//搅拌
						SetAllValue(VALUE3,1);//水阀
					break;
				default:
						Reset_Value();//初始化全部关闭
						SetAllValue(VALUE1,0);//送粉
						SetStirValue(Channel_id,1);//搅拌
						SetWaterValue(Channel_id,1);//水阀
					break;
					
			}
			Clean_count=0;
			Clean_flag=2;
		}

}

void Clean_Control(void)
{
		if(Clean_count>5000 &&Clean_flag ==2 &&CleanState_flag ==ORDALLWISH && making_flag ==0)//全部依次清洗
		{
			Reset_Value();//关闭所有
			Clean_count=0;
			Clean_flag =1;
			Clean_channel++;//通道自增
			if(Clean_channel==4)
			{
				Clean_flag =0;//全部清洗完毕清空标志位
				CleanState_flag =STOPWISH;
				Clean_channel=0;//通道清零
				beep_once(); 
			UART2_Send_Byte(0xBB);
			UART2_Send_Byte(0xB1);
			UART2_Send_Byte(0x00);
			UART2_Send_Byte(0x01);
			UART2_Send_Byte(0xFF);
			}
		}
		if(Clean_count>5000 &&Clean_flag ==2 &&CleanState_flag ==ORDSIGLEWISH  && making_flag ==0)//单通道清洗
		{
			Reset_Value();//关闭所有
			Clean_count=0;
			Clean_flag =0;
			CleanState_flag =STOPWISH;
			beep_once(); 
		
		}

}


/**
 * @brief       每周清洗
 * @retval      无
 */
void WeekClean(void)
{
	switch(WeekCleanFlag.step)
	{
		case STATE_STEP0_READY://准备
				HEATER(0);
				cool_valve1(0);
				cool_valve2(0);
				cpump_off(1);
				compressor_flag=0;
				cold1_flag=0;
				cold_flag=0;
				WATER_PUMP1(0);
				WATER_PUMP2(0);
				WeekCleanFlag.step=STATE_STEP1_HOTWRITE;
				WeekCleanFlag.delay =0;
			break;
		case STATE_STEP1_HOTWRITE://热水清洗

				SetWaterValue(VALUE1,1);//打开第一通道的热水
				SetStirValue(VALUE1,1);//打开第一通道的搅拌电机
				cpump_on(3);//打开3循环泵
				cpump_on(4);//冷水
				cold_waterout_time=540;
				start_cleaning_procedure();
//				POWDER6_BWD_OFF();
//        POWDER6_FWD_ON();
				WeekCleanFlag.step=STATE_STEP10_PUMP_1;
				WeekCleanFlag.delay =5;
			break;
		case STATE_STEP10_PUMP_1://排水
			
				SetStirValue(VALUE1,0);//关开第一通道的搅拌电机排除热水
				SetWaterValue(VALUE1,0);//关闭第一通道的热水
				cpump_off(3);
				stop_cleaning_procedure();
//				POWDER6_STOP();
				WeekCleanFlag.step=STATE_STEP2_DESCALING;
				WeekCleanFlag.delay =15;
			break;
		case STATE_STEP2_DESCALING://除垢
				clean_state &= ~0x01;
				clean_state|=0x02;
				cpump_on(5);//打开5循环泵
				start_cleaning_procedure();
//				POWDER6_BWD_OFF();
//        POWDER6_FWD_ON();
				WeekCleanFlag.step=STATE_STEP3_SOAKING_1;
				WeekCleanFlag.delay =15;
			break;
		case STATE_STEP3_SOAKING_1://浸泡不需要任何操作
				clean_state &= ~0x02;
				clean_state|=0x04;
				cpump_off(5);//关闭5循环泵
				stop_cleaning_procedure();
//				POWDER6_STOP();
				WeekCleanFlag.step=STATE_STEP4_CLEANING;
				WeekCleanFlag.delay =120;
			break;
		case STATE_STEP4_CLEANING://清洗
				clean_state &= ~0x04;
				clean_state|=0x08;
				cpump_on(3);//开启3循环泵
				start_cleaning_procedure();
//				POWDER6_BWD_OFF();
//        POWDER6_FWD_ON();
				WeekCleanFlag.step=STATE_STEP5_DISINFECT_1;
				WeekCleanFlag.delay =15;
			break;
		case STATE_STEP5_DISINFECT_1://消毒
				clean_state &= ~0x08;
				clean_state|=0x10;
				cpump_off(3);//关闭3循环泵
				cpump_on(5);//开启5循环泵
				WeekCleanFlag.step=STATE_STEP6_SOAKING_2;
				WeekCleanFlag.delay =15;
			break;
		case STATE_STEP6_SOAKING_2://浸泡
				clean_state &= ~0x10;
				clean_state|=0x04;
				cpump_off(5);//关闭5循环泵
				stop_cleaning_procedure();
//				POWDER6_STOP();
				WeekCleanFlag.step=STATE_STEP7_DISINFECT_2;
				WeekCleanFlag.delay =120;
			break;
		case STATE_STEP7_DISINFECT_2://消毒
				clean_state &= ~0x04;
				clean_state|=0x10;
				cpump_on(5);//开启5循环泵	
				start_cleaning_procedure();
//				POWDER6_BWD_OFF();
//        POWDER6_FWD_ON();
				WeekCleanFlag.step=STATE_STEP8_SOAKING_3;
				WeekCleanFlag.delay =15;
			break;
		case STATE_STEP8_SOAKING_3://浸泡
				clean_state &= ~0x10;
				clean_state|=0x04;
				cpump_off(5);//关闭5循环泵
				stop_cleaning_procedure();
//				POWDER6_STOP();
				WeekCleanFlag.step=STATE_STEP9_CLEANING_2;
				WeekCleanFlag.delay =120;

			break;
		case STATE_STEP9_CLEANING_2://清洗
				clean_state &= ~0x04;
				clean_state|=0x08;
				cpump_on(3);//开启3循环泵
				start_cleaning_procedure();
//				POWDER6_BWD_OFF();
//        POWDER6_FWD_ON();
				WeekCleanFlag.step=STATE_STEP12_END;
				WeekCleanFlag.delay =55;
			break;
		case STATE_STEP12_END://结束关闭所有
				clean_state=0;
				cpump_off(3);//开启3循环泵
				stop_cleaning_procedure();
//				POWDER6_STOP();
				WeekCleanFlag.step=STATE_COMPLETE;
				beep_once(); 
				CleanState_flag =STOPWISH;
				WeekCleanFlag.delay =0;
				Clean_flag =0;
//				cleanover_state=1;
			break;
		case STATE_COMPLETE://完成
			break;
		
	}

}


/**
 * @brief       每天打样清洗
 * @retval      无
 */
void EverydayClean(void)
{
	switch(EverydayCleanFlag.step)
	{
		case STATE_STEP0_READY://准备
				HEATER(0);
				cpump_off(1);
				compressor_flag=1;
				HAL_GPIO_WritePin(GPIOC,GPIO_PIN_2,GPIO_PIN_RESET);//关闭
				cool_valve2(0);
				cold1_flag=0;
				cold_flag=1;
				WATER_PUMP1(0);
				WATER_PUMP2(0);
				EverydayCleanFlag.step=STATE_STEP1_HOTWRITE;
				EverydayCleanFlag.delay =0;
			break;
		case STATE_STEP1_HOTWRITE://热水清洗
				SetWaterValue(VALUE1,1);//打开第一通道的热水
				SetStirValue(VALUE1,1);//打开第一通道的搅拌电机
				cpump_on(3);//打开3循环泵
				cpump_off(4);//冷水
				cold_waterout_time=540;
				start_cleaning_procedure();
//				POWDER6_BWD_OFF();
//        POWDER6_FWD_ON();
				EverydayCleanFlag.step=STATE_STEP10_PUMP_1;
				EverydayCleanFlag.delay =5;
			break;
		case STATE_STEP10_PUMP_1://排水
				SetStirValue(VALUE1,0);//关开第一通道的搅拌电机排除热水
				SetWaterValue(VALUE1,0);//关闭第一通道的热水
				cpump_off(3);
				stop_cleaning_procedure();
//				POWDER6_STOP();
				EverydayCleanFlag.step=STATE_STEP5_DISINFECT_1;
				EverydayCleanFlag.delay =5;
			break;
		case STATE_STEP5_DISINFECT_1://消毒1
				clean_state &= ~0x01;
				clean_state|=0x10;
				cpump_on(5);//消毒进水阀
				start_cleaning_procedure();
//				POWDER6_BWD_OFF();
//        POWDER6_FWD_ON();
				EverydayCleanFlag.step=STATE_STEP3_SOAKING_1;
				EverydayCleanFlag.delay =15;
			break;
		case STATE_STEP3_SOAKING_1://浸泡1
				clean_state &= ~0x10;
				clean_state|=0x04;
				cpump_off(5);//消毒进水阀
				stop_cleaning_procedure();
//				POWDER6_STOP();
				EverydayCleanFlag.step=STATE_STEP7_DISINFECT_2;
				EverydayCleanFlag.delay =120;
			break;
		case STATE_STEP7_DISINFECT_2://消毒2
				clean_state &= ~0x04;
				clean_state|=0x10;
				cpump_on(5);//
				start_cleaning_procedure();
//				POWDER6_BWD_OFF();
//        POWDER6_FWD_ON();
				EverydayCleanFlag.step=STATE_STEP6_SOAKING_2;
				EverydayCleanFlag.delay =15;
			break;
		case STATE_STEP6_SOAKING_2://浸泡2
				clean_state &= ~0x10;
				clean_state|=0x04;
				cpump_off(5);//消毒进水阀
				stop_cleaning_procedure();
//				POWDER6_STOP();
				EverydayCleanFlag.step=STATE_STEP9_CLEANING_2;
				EverydayCleanFlag.delay =120;
			break;
		case STATE_STEP9_CLEANING_2://清洗
				clean_state &= ~0x04;
				clean_state|=0x08;
				start_cleaning_procedure();
//				POWDER6_BWD_OFF();
//        POWDER6_FWD_ON();
				cpump_on(3);//打开3循环泵
				EverydayCleanFlag.step=STATE_STEP12_END;
				EverydayCleanFlag.delay =70;
			break;
		case STATE_STEP12_END://结束关闭所有
				clean_state=0;
				stop_cleaning_procedure();
//				POWDER6_STOP();
				cpump_off(3);//关闭3循环泵
				EverydayCleanFlag.step=STATE_COMPLETE;
				CleanState_flag =STOPWISH;
				beep_once(); 
				EverydayCleanFlag.delay =0;
				Clean_flag =0;
				compressor_flag=1;
				cold1_flag=0;
				cold_flag=1;
				compressor_starttime=1800;
//				cleanover_state=1;
			break;
		case STATE_COMPLETE://完成
			break;
		
	}

}

/**
 * @brief 开始清洗流程(打开4循环泵和所有粉泵)
 */
void start_cleaning_procedure(void)
{
    //cpump_on(8);              //打开4循环泵
    powder_forward1(3);        //打开搅拌蠕动泵2正转送粉
    powder_forward1(4);        //打开搅拌蠕动泵3正转送粉
    powder_forward1(5);        //打开搅拌蠕动泵4正转送粉
    powder_forward1(6);        //打开搅拌蠕动泵5正转送粉
		//powder_forward(7);				//打开搅拌蠕动泵6正转送粉
}

/**
 * @brief 停止清洗流程(关闭4循环泵和所有粉泵)
 */
void stop_cleaning_procedure(void)
{
   // cpump_off(8);             //关闭4循环泵
    powder_stop1(3);           //关闭搅拌蠕动泵2
    powder_stop1(4);           //关闭搅拌蠕动泵3
    powder_stop1(5);           //关闭搅拌蠕动泵4
    powder_stop1(6);           //关闭搅拌蠕动泵5
		//powder_stop(7);           //关闭搅拌蠕动泵6-
}

/**
 * @brief       高温杀毒功能
 * @param       ColdTemp:冷胆温度
* @param       	Opcode:操作码
 * @retval      无
 */
void SetSterilization(float ColdTemp,uint16_t Opcode)
{
	switch(Opcode)
	{
		case 0x0001:
			HAL_GPIO_WritePin(GPIOE, GPIO_PIN_14, GPIO_PIN_SET);//循环泵5启动
			HAL_GPIO_WritePin(GPIOC, GPIO_PIN_3, GPIO_PIN_SET);//加热器PC3启动
			if(ColdTemp >80)
			{
				DealReciveData(ALLWISH);//全部清洗
			}
			break;
		case 0x0000:
			HAL_GPIO_WritePin(GPIOE, GPIO_PIN_14, GPIO_PIN_RESET);//循环泵5关闭
			HAL_GPIO_WritePin(GPIOC, GPIO_PIN_3, GPIO_PIN_RESET);//加热器PC3关闭
			Reset_Value();//全部关闭
			break;
	}
	
}


void Reset_Value(void)
{
	SetAllValue(VALUE1,0);//送粉
	SetAllValue(VALUE2,0);//搅拌
	SetAllValue(VALUE3,0);//水阀
}

void SetPowderValue(uint8_t value,uint8_t state)
{
	switch(value)
	{
		case VALUE1: 
			HAL_GPIO_WritePin(GPIOB, GPIO_PIN_12, (state) ? GPIO_PIN_SET : GPIO_PIN_RESET);
			break;
		case VALUE2: 
			HAL_GPIO_WritePin(GPIOB, GPIO_PIN_10, (state) ? GPIO_PIN_SET : GPIO_PIN_RESET);
			break;
		case VALUE3: 
			HAL_GPIO_WritePin(GPIOE, GPIO_PIN_14, (state) ? GPIO_PIN_SET : GPIO_PIN_RESET);
			break;
		case VALUE4: 
			HAL_GPIO_WritePin(GPIOE, GPIO_PIN_12, (state) ? GPIO_PIN_SET : GPIO_PIN_RESET);
			break;
	}
}	

void SetStirValue(uint8_t value,uint8_t state)//搅拌
{
	switch(value)
	{
		case VALUE1:
			HAL_GPIO_WritePin(GPIOD, GPIO_PIN_3, (state) ? GPIO_PIN_SET : GPIO_PIN_RESET);//1
			HAL_GPIO_WritePin(GPIOE, GPIO_PIN_3, (state) ? GPIO_PIN_SET : GPIO_PIN_RESET);//1
			break;
		case VALUE2:
			HAL_GPIO_WritePin(GPIOD, GPIO_PIN_7, (state) ? GPIO_PIN_SET : GPIO_PIN_RESET);//2
			HAL_GPIO_WritePin(GPIOE, GPIO_PIN_4, (state) ? GPIO_PIN_SET : GPIO_PIN_RESET);//1
			break;
		case VALUE3:
			HAL_GPIO_WritePin(GPIOB, GPIO_PIN_3, (state) ? GPIO_PIN_SET : GPIO_PIN_RESET);//3
			HAL_GPIO_WritePin(GPIOE, GPIO_PIN_5, (state) ? GPIO_PIN_SET : GPIO_PIN_RESET);//1
			break;
		case VALUE4:
			HAL_GPIO_WritePin(GPIOB, GPIO_PIN_4, (state) ? GPIO_PIN_SET : GPIO_PIN_RESET);//4
			HAL_GPIO_WritePin(GPIOE, GPIO_PIN_6, (state) ? GPIO_PIN_SET : GPIO_PIN_RESET);//1
			break;
	}
}	


void SetWaterValue(uint8_t value,uint8_t state)
{
	switch(value)
	{
		case VALUE1:
			HAL_GPIO_WritePin(GPIOE, GPIO_PIN_8, (state) ? GPIO_PIN_SET : GPIO_PIN_RESET);//水阀1
		break;
		case VALUE2:
			HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, (state) ? GPIO_PIN_SET : GPIO_PIN_RESET);//水阀4
		break;
		case VALUE3:
			HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, (state) ? GPIO_PIN_SET : GPIO_PIN_RESET);//水阀6
		break;
		case VALUE4:
			HAL_GPIO_WritePin(GPIOA, GPIO_PIN_2, (state) ? GPIO_PIN_SET : GPIO_PIN_RESET);//水阀8
		break;
	}
}	
void  SetAllValue(uint8_t value,uint8_t state)
{
	switch(value)
	{
		case VALUE1:  //送粉
			HAL_GPIO_WritePin(GPIOE, GPIO_PIN_13, (state) ? GPIO_PIN_SET : GPIO_PIN_RESET);
			HAL_GPIO_WritePin(GPIOE, GPIO_PIN_14, (state) ? GPIO_PIN_SET : GPIO_PIN_RESET);
			HAL_GPIO_WritePin(GPIOE, GPIO_PIN_15, (state) ? GPIO_PIN_SET : GPIO_PIN_RESET);
			HAL_GPIO_WritePin(GPIOE, GPIO_PIN_12, (state) ? GPIO_PIN_SET : GPIO_PIN_RESET);
		
			HAL_GPIO_WritePin(GPIOB, GPIO_PIN_13, (state) ? GPIO_PIN_SET : GPIO_PIN_RESET);
			HAL_GPIO_WritePin(GPIOB, GPIO_PIN_12, (state) ? GPIO_PIN_SET : GPIO_PIN_RESET);
			HAL_GPIO_WritePin(GPIOB, GPIO_PIN_11, (state) ? GPIO_PIN_SET : GPIO_PIN_RESET);
			HAL_GPIO_WritePin(GPIOB, GPIO_PIN_10, (state) ? GPIO_PIN_SET : GPIO_PIN_RESET);
		break;
		case VALUE2://搅拌
			HAL_GPIO_WritePin(GPIOD, GPIO_PIN_3, (state) ? GPIO_PIN_SET : GPIO_PIN_RESET);//1
			HAL_GPIO_WritePin(GPIOD, GPIO_PIN_7, (state) ? GPIO_PIN_SET : GPIO_PIN_RESET);//2
			HAL_GPIO_WritePin(GPIOB, GPIO_PIN_3, (state) ? GPIO_PIN_SET : GPIO_PIN_RESET);//3
			HAL_GPIO_WritePin(GPIOB, GPIO_PIN_4, (state) ? GPIO_PIN_SET : GPIO_PIN_RESET);//4
			HAL_GPIO_WritePin(GPIOE, GPIO_PIN_3, (state) ? GPIO_PIN_SET : GPIO_PIN_RESET);//循环1
			HAL_GPIO_WritePin(GPIOE, GPIO_PIN_4, (state) ? GPIO_PIN_SET : GPIO_PIN_RESET);//循环2
			HAL_GPIO_WritePin(GPIOE, GPIO_PIN_5, (state) ? GPIO_PIN_SET : GPIO_PIN_RESET);//循环3
			HAL_GPIO_WritePin(GPIOE, GPIO_PIN_6, (state) ? GPIO_PIN_SET : GPIO_PIN_RESET);//循环4
		
		break;
		case VALUE3://水阀
			HAL_GPIO_WritePin(GPIOE, GPIO_PIN_8, (state) ? GPIO_PIN_SET : GPIO_PIN_RESET);//水阀1
			HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, (state) ? GPIO_PIN_SET : GPIO_PIN_RESET);//水阀4
			HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, (state) ? GPIO_PIN_SET : GPIO_PIN_RESET);//水阀6
			HAL_GPIO_WritePin(GPIOA, GPIO_PIN_2, (state) ? GPIO_PIN_SET : GPIO_PIN_RESET);//水阀8
			
		break;
	}
	
}

/**
 * @brief 紧急停止，关闭所有清洗
 */
void  Emergency_Stop(void)
{
		Reset_Value();
		all_cpumps_off();
		WATER_PUMP0(0);
		Clean_flag =0.;
		CleanState_flag = STOPWISH;
		EverydayCleanFlag.delay=0;
		EverydayCleanFlag.step=STATE_COMPLETE;
		WeekCleanFlag.delay=0;
		WeekCleanFlag.step=STATE_COMPLETE;
		compressor_flag=1;
		cold1_flag=1;
		cold_flag=1;
		beep_once(); 
		clean_state=0;
}

/**
 * @brief      PWM output control function
 * @param      Channel_id: PWM channel ID
 * @retval     None
 */
void Stirring_Pwm(uint8_t Channel_id)
{
	if(Stirring_Flag[Channel_id] ==1)
	{
			pwmCounter[Channel_id]++;
			if (pwmCounter[Channel_id] >= PWM_PERIOD) 
			{
					pwmCounter[Channel_id] = 0;
			}
			
				if(speed_mixdelay[Channel_id] ==0)
			{
					duty[Channel_id]=0;
			}
			else
			{
					duty[Channel_id] = (PWM_PERIOD * (speed_mixdelay[Channel_id] + 1)) / BRIGHTNESS_LEVELS;
			}
			
			
			if (pwmCounter[Channel_id] < duty[Channel_id])
			{
				mixer_on1(Channel_id+1);
			} 
			else
			{
				mixer_off1(Channel_id+1);
			}
	}

}
