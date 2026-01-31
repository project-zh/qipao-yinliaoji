#ifndef _COMMUNICATION_H_
#define _COMMUNICATION_H_
#include <stdio.h>
#include "gpio.h"

#define ALLWISH 0x0007
typedef enum 
{
	VALUE1=0,
	VALUE2,
	VALUE3,
	VALUE4,
	VALUE5,
	VALUE6,
	VALUE7,
	VALUE8,
}VALUE;


typedef enum {
    STATE_STEP0_READY =0,
    STATE_STEP1_HOTWRITE,
    STATE_STEP2_DESCALING,
    STATE_STEP3_SOAKING_1,
    STATE_STEP4_CLEANING,
    STATE_STEP5_DISINFECT_1,
    STATE_STEP6_SOAKING_2,
    STATE_STEP7_DISINFECT_2,
    STATE_STEP8_SOAKING_3,
    STATE_STEP9_CLEANING_2,
		STATE_STEP10_PUMP_1,
		STATE_STEP11_PUMP_2,
		STATE_STEP12_END,
		STATE_STEP13_PUMP_3,
    STATE_COMPLETE
} CleaningStep;


typedef enum {
    STOPWISH=0,//停止清洗
		ORDALLWISH,//普通全通道清洗
		ORDSIGLEWISH,//普通单通道清洗
		EVERYWISH,//每天打样清洗
		WEEKWISH,//周清洗	
} CleaningState;


typedef struct
{
	uint16_t delay;
	uint8_t step;
	
}CLEANFlAG;

extern CleaningState CleanState_flag;
extern CLEANFlAG EverydayCleanFlag;
extern CLEANFlAG WeekCleanFlag;
void  SetAllValue(uint8_t value,uint8_t state);
void SetWaterValue(uint8_t value,uint8_t state);
void SetStirValue(uint8_t value,uint8_t state);
void SetPowderValue(uint8_t value,uint8_t state);
void DealReciveData(uint16_t Channel_id);
void SetSterilization(float ColdTemp,uint16_t Opcode);
void Reset_Value(void);
void Clean_Control(void);
void WeekClean(void);
void EverydayClean(void);
void start_cleaning_procedure(void);
void stop_cleaning_procedure(void);
void  Emergency_Stop(void);
void Stirring_Pwm(uint8_t Channel_id);			/* 开启pwm送粉电机速度 */
#endif

