#ifndef _WATER_LEVEL_H_
#define _WATER_LEVEL_H_
#include "main.h"

#define WATER_PUMP1(x)  HAL_GPIO_WritePin(GPIOE, GPIO_PIN_11, (x) ? GPIO_PIN_SET : GPIO_PIN_RESET)
#define WATER_PUMP2(x)  HAL_GPIO_WritePin(GPIOE, GPIO_PIN_10, (x) ? GPIO_PIN_SET : GPIO_PIN_RESET)
#define WATER_PUMP0(x)  HAL_GPIO_WritePin(GPIOE, GPIO_PIN_2, (x) ? GPIO_PIN_SET : GPIO_PIN_RESET)
#define CPUMP_5(x)      HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, (x) ? GPIO_PIN_SET : GPIO_PIN_RESET)
#define CPUMP_1(x)			HAL_GPIO_WritePin(GPIOE, GPIO_PIN_3, (x) ? GPIO_PIN_SET : GPIO_PIN_RESET)
#define CPUMP_6(x)			HAL_GPIO_WritePin(GPIOC, GPIO_PIN_14, (x) ? GPIO_PIN_SET : GPIO_PIN_RESET)
void water_level_Init(void);
void water_level_control(void);

extern uint8_t water_low_flag; // 水位低标志
extern uint8_t high1, high2, low1, low2; // 水位传感器状态
extern uint8_t waterlevel_flag; // 水位状态标志 
void PumpProtect(void);
void ResetPumpProtection(void);
void StartWaterPump(void);
void StopWaterPump(void);
#endif
