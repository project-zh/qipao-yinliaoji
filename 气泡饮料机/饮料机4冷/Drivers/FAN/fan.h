#ifndef _FAN_H_
#define _FAN_H_

#include "main.h"
#include "adc.h"
#include "adc_m.h"
extern uint8_t fan1,fan2,fan3,fan4,fan5,fan6;
// 风扇GPIO初始化
void fan_gpio_init(void);
void FanProcess(void); // 风扇处理函数
// 加热器和压缩机GPIO初始化
void heater_compressor_init(void);
extern uint32_t fan_timer1, fan_timer2; // 风扇定时器
extern uint8_t fan_standby_flag; // 风扇待机标志   
extern uint32_t standby_timer; // 待机计时器
extern int MakeCupFlag; // 制杯标志
#endif
