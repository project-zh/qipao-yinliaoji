#ifndef __MAKE_H
#define __MAKE_H

#include "main.h"
#include <stdint.h>

// 定义制作类型枚举
typedef enum {
    Make_None = 0,        // 无操作
    Make_Int_Water = 1,   // 出水
    Make_Int_Powder = 2,   // 出粉
    Make_Same_Water_Powder = 3,  // 出水和出粉
		Make_Mixed_Drink = 4   // 混合出饮模式
} MAKE_TYPE;
// 混合出饮配置
typedef struct {
    uint8_t step_count;                // 步骤数
    uint8_t channels[3];              // 通道序列
    uint16_t powder_time[3];          // 各步骤出粉时间
    uint16_t water_time[3];           // 各步骤出水时间
    uint16_t step_delay_ms[2];        // 步骤间延迟
} MIXED_DRINK_CONFIG;
void ProcessKeyBoardCommand(uint8_t channel_flag);
void ProcessKeyBoardCommand1(uint8_t channel_flag1);
void MakeCupProcess(uint8_t channel);
void StopCupProcess(uint8_t channel);
int GetMakingCupCount(void);
void Int_Water(uint8_t channel);
void Int_Powder(uint8_t channel);
void Same_Water_Powder(uint8_t channel);
uint8_t Make_allow(uint8_t channel);
void uv_control_on(uint8_t channel);
void uv_control_off(uint8_t channel);
void powder_back(uint8_t channel);
uint8_t cup_allow(uint8_t channel);
extern uint8_t chennel_flag;
extern uint8_t making_flag;
extern uint8_t finish_flag;
extern uint32_t channel_time[8];
extern uint16_t powder_time[12];
extern uint16_t water_time[12];
extern MAKE_TYPE make_type[8];

uint8_t IsQueueFull(void);
uint8_t IsQueueEmpty(void);
uint8_t EnqueueCommand(uint8_t channel);
uint8_t DequeueCommand(void);
uint8_t RemoveFromQueue(uint8_t channel); 
uint8_t IsInQueue(uint8_t channel); 
void CompleteCupProcess(uint8_t channel); 
void StartNextCommand(void); 

extern MIXED_DRINK_CONFIG mixed_drink_config[5];
extern uint8_t mixed_drink_active;
extern uint8_t current_mixed_key;
extern uint8_t current_mixed_step;
extern uint32_t mixed_step_start_time;
extern uint8_t mixed_channel_making;
void InitMixedDrinkConfig(void);
void StartMixedDrink(uint8_t key_num);
void StartMixedDrinkStep(uint8_t config_index, uint8_t step);
void CheckMixedDrinkProgress(void);
void StopMixedDrink(void);
void HandleMixedDrinkStepComplete(uint8_t channel);
#define MAKE_FLAG_CHANNEL_1 (1<<0)
#define MAKE_FLAG_CHANNEL_2 (1<<1)
#define MAKE_FLAG_CHANNEL_3 (1<<2)
#define MAKE_FLAG_CHANNEL_4 (1<<3)
#define MAKE_FLAG_CHANNEL_5 (1<<4)
#define MAKE_FLAG_CHANNEL_6 (1<<5)
#define MAKE_FLAG_CHANNEL_7 (1<<6)
#define MAKE_FLAG_CHANNEL_8 (1<<7)


#endif
