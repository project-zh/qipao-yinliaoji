#ifndef __SCREEN_MAKE_H
#define __SCREEN_MAKE_H

#include <stdint.h>

// 屏幕自动批量制作控制
void Screen_Make_Start(uint8_t channel, uint8_t count);
void Screen_Make_Task(void);
void Screen_Make_Test(void);
void Screen_Make_Test_Stop(void);

extern uint8_t ScreenMakeEnable; // 自动批量使能
extern uint8_t ScreenMaking; // 屏幕批量制作占用标志    
extern uint8_t ScreenTestEnable; // 屏幕测试使能
extern uint8_t ScreenTest; // 屏幕测试通道
extern uint8_t ScreenMaking_channel; // 屏幕批量制作通道

#endif
