#ifndef __DEVICE_H
#define __DEVICE_H

#include "main.h"
/* 送粉电机PWM控制相关定义 */
#define POWDER_PWM_FREQ          100     // PWM频率(Hz)
#define POWDER_PWM_RESOLUTION    100     // PWM分辨率(0-100)
#define POWDER_PWM_PERIOD_MS     (1000 / POWDER_PWM_FREQ)  // PWM周期(ms)
/* 搅拌电机PWM控制相关定义 */
#define MIXER_PWM_FREQ           100     // PWM频率(Hz)
#define MIXER_PWM_RESOLUTION     100     // PWM分辨率(0-100)
#define MIXER_PWM_PERIOD_MS      (1000 / MIXER_PWM_FREQ)  // PWM周期(ms)
/* 送粉电机PWM控制结构体 */
typedef struct {
    uint8_t enable;             // 使能标志
    uint8_t duty_cycle;         // 占空比 (0-100)
    uint16_t counter;           // PWM计数器
    uint8_t output_state;       // 当前输出状态
} Powder_PWM_TypeDef;
/* 搅拌电机PWM控制结构体 */
typedef struct {
    uint8_t enable;             // 使能标志
    uint8_t duty_cycle;         // 占空比 (0-100)
    uint16_t counter;           // PWM计数器
    uint8_t output_state;       // 当前输出状态
} Mixer_PWM_TypeDef;

/* 函数声明 */
void powder_pwm_init(void);
void powder_pwm_set_speed(uint8_t powder_num, uint8_t speed);
void powder_pwm_stop(uint8_t powder_num);
void powder_pwm_update(void);  // PWM更新函数，需要在定时器中断中调用
uint8_t powder_pwm_get_speed(uint8_t powder_num);

void mixer_pwm_init(void);                /* 初始化搅拌电机PWM */
void mixer_pwm_set_speed(uint8_t mixer_num, uint8_t speed); /* 设置搅拌电机速度 */
void mixer_pwm_update(void);              /* 搅拌电机PWM更新 */

/* 水阀GPIO定义 */
/* 水阀1 - PE9 */
#define VALVE1_GPIO_PORT                GPIOE
#define VALVE1_GPIO_PIN                 GPIO_PIN_9
#define VALVE1_GPIO_CLK_ENABLE()        do{ __HAL_RCC_GPIOE_CLK_ENABLE(); }while(0)

/* 水阀2 - PE8 */
#define VALVE2_GPIO_PORT                GPIOE
#define VALVE2_GPIO_PIN                 GPIO_PIN_8
#define VALVE2_GPIO_CLK_ENABLE()        do{ __HAL_RCC_GPIOE_CLK_ENABLE(); }while(0)

/* 水阀3 - PE7 */
#define VALVE3_GPIO_PORT                GPIOE
#define VALVE3_GPIO_PIN                 GPIO_PIN_7
#define VALVE3_GPIO_CLK_ENABLE()        do{ __HAL_RCC_GPIOE_CLK_ENABLE(); }while(0)

/* 水阀4 - PA7 */
#define VALVE4_GPIO_PORT                GPIOA
#define VALVE4_GPIO_PIN                 GPIO_PIN_7
#define VALVE4_GPIO_CLK_ENABLE()        do{ __HAL_RCC_GPIOA_CLK_ENABLE(); }while(0)

/* 水阀5 - PA6 */
#define VALVE5_GPIO_PORT                GPIOA
#define VALVE5_GPIO_PIN                 GPIO_PIN_6
#define VALVE5_GPIO_CLK_ENABLE()        do{ __HAL_RCC_GPIOA_CLK_ENABLE(); }while(0)

/* 水阀6 - PA5 */
#define VALVE6_GPIO_PORT                GPIOA
#define VALVE6_GPIO_PIN                 GPIO_PIN_5
#define VALVE6_GPIO_CLK_ENABLE()        do{ __HAL_RCC_GPIOA_CLK_ENABLE(); }while(0)

/* 水阀7 - PA4 */
#define VALVE7_GPIO_PORT                GPIOA
#define VALVE7_GPIO_PIN                 GPIO_PIN_4
#define VALVE7_GPIO_CLK_ENABLE()        do{ __HAL_RCC_GPIOA_CLK_ENABLE(); }while(0)

/* 水阀8 - PA2 */
#define VALVE8_GPIO_PORT                GPIOA
#define VALVE8_GPIO_PIN                 GPIO_PIN_2
#define VALVE8_GPIO_CLK_ENABLE()        do{ __HAL_RCC_GPIOA_CLK_ENABLE(); }while(0)

/* 水阀9 - PA1 */
#define VALVE9_GPIO_PORT                GPIOA
#define VALVE9_GPIO_PIN                 GPIO_PIN_1
#define VALVE9_GPIO_CLK_ENABLE()        do{ __HAL_RCC_GPIOA_CLK_ENABLE(); }while(0)

/* 水阀10 - A0 */
#define VALVE10_GPIO_PORT               GPIOA
#define VALVE10_GPIO_PIN                GPIO_PIN_0
#define VALVE10_GPIO_CLK_ENABLE()       do{ __HAL_RCC_GPIOA_CLK_ENABLE(); }while(0)

///* 水阀11 - PE3 */
//#define VALVE11_GPIO_PORT               GPIOE
//#define VALVE11_GPIO_PIN                GPIO_PIN_3
//#define VALVE11_GPIO_CLK_ENABLE()       do{ __HAL_RCC_GPIOE_CLK_ENABLE(); }while(0)

///* 水阀12 - PE4 */
//#define VALVE12_GPIO_PORT               GPIOE
//#define VALVE12_GPIO_PIN                GPIO_PIN_4
//#define VALVE12_GPIO_CLK_ENABLE()       do{ __HAL_RCC_GPIOE_CLK_ENABLE(); }while(0)

/******************************************************************************************/

/* 水阀控制宏定义 */
/* 水阀1控制 */
#define VALVE1_ON()      HAL_GPIO_WritePin(VALVE1_GPIO_PORT, VALVE1_GPIO_PIN, GPIO_PIN_SET)
#define VALVE1_OFF()     HAL_GPIO_WritePin(VALVE1_GPIO_PORT, VALVE1_GPIO_PIN, GPIO_PIN_RESET)
#define VALVE1_TOGGLE()  HAL_GPIO_TogglePin(VALVE1_GPIO_PORT, VALVE1_GPIO_PIN)
#define VALVE1_STATE()   HAL_GPIO_ReadPin(VALVE1_GPIO_PORT, VALVE1_GPIO_PIN)

/* 水阀2控制 */
#define VALVE2_ON()      HAL_GPIO_WritePin(VALVE2_GPIO_PORT, VALVE2_GPIO_PIN, GPIO_PIN_SET)
#define VALVE2_OFF()     HAL_GPIO_WritePin(VALVE2_GPIO_PORT, VALVE2_GPIO_PIN, GPIO_PIN_RESET)
#define VALVE2_TOGGLE()  HAL_GPIO_TogglePin(VALVE2_GPIO_PORT, VALVE2_GPIO_PIN)
#define VALVE2_STATE()   HAL_GPIO_ReadPin(VALVE2_GPIO_PORT, VALVE2_GPIO_PIN)

/* 水阀3控制 */
#define VALVE3_ON()      HAL_GPIO_WritePin(VALVE3_GPIO_PORT, VALVE3_GPIO_PIN, GPIO_PIN_SET)
#define VALVE3_OFF()     HAL_GPIO_WritePin(VALVE3_GPIO_PORT, VALVE3_GPIO_PIN, GPIO_PIN_RESET)
#define VALVE3_TOGGLE()  HAL_GPIO_TogglePin(VALVE3_GPIO_PORT, VALVE3_GPIO_PIN)
#define VALVE3_STATE()   HAL_GPIO_ReadPin(VALVE3_GPIO_PORT, VALVE3_GPIO_PIN)

/* 水阀4控制 */
#define VALVE4_ON()      HAL_GPIO_WritePin(VALVE4_GPIO_PORT, VALVE4_GPIO_PIN, GPIO_PIN_SET)
#define VALVE4_OFF()     HAL_GPIO_WritePin(VALVE4_GPIO_PORT, VALVE4_GPIO_PIN, GPIO_PIN_RESET)
#define VALVE4_TOGGLE()  HAL_GPIO_TogglePin(VALVE4_GPIO_PORT, VALVE4_GPIO_PIN)
#define VALVE4_STATE()   HAL_GPIO_ReadPin(VALVE4_GPIO_PORT, VALVE4_GPIO_PIN)

/* 水阀5控制 */
#define VALVE5_ON()      HAL_GPIO_WritePin(VALVE5_GPIO_PORT, VALVE5_GPIO_PIN, GPIO_PIN_SET)
#define VALVE5_OFF()     HAL_GPIO_WritePin(VALVE5_GPIO_PORT, VALVE5_GPIO_PIN, GPIO_PIN_RESET)
#define VALVE5_TOGGLE()  HAL_GPIO_TogglePin(VALVE5_GPIO_PORT, VALVE5_GPIO_PIN)
#define VALVE5_STATE()   HAL_GPIO_ReadPin(VALVE5_GPIO_PORT, VALVE5_GPIO_PIN)

/* 水阀6控制 */
#define VALVE6_ON()      HAL_GPIO_WritePin(VALVE6_GPIO_PORT, VALVE6_GPIO_PIN, GPIO_PIN_SET)
#define VALVE6_OFF()     HAL_GPIO_WritePin(VALVE6_GPIO_PORT, VALVE6_GPIO_PIN, GPIO_PIN_RESET)
#define VALVE6_TOGGLE()  HAL_GPIO_TogglePin(VALVE6_GPIO_PORT, VALVE6_GPIO_PIN)
#define VALVE6_STATE()   HAL_GPIO_ReadPin(VALVE6_GPIO_PORT, VALVE6_GPIO_PIN)

/* 水阀7控制 */
#define VALVE7_ON()      HAL_GPIO_WritePin(VALVE7_GPIO_PORT, VALVE7_GPIO_PIN, GPIO_PIN_SET)
#define VALVE7_OFF()     HAL_GPIO_WritePin(VALVE7_GPIO_PORT, VALVE7_GPIO_PIN, GPIO_PIN_RESET)
#define VALVE7_TOGGLE()  HAL_GPIO_TogglePin(VALVE7_GPIO_PORT, VALVE7_GPIO_PIN)
#define VALVE7_STATE()   HAL_GPIO_ReadPin(VALVE7_GPIO_PORT, VALVE7_GPIO_PIN)

/* 水阀8控制 */
#define VALVE8_ON()      HAL_GPIO_WritePin(VALVE8_GPIO_PORT, VALVE8_GPIO_PIN, GPIO_PIN_SET)
#define VALVE8_OFF()     HAL_GPIO_WritePin(VALVE8_GPIO_PORT, VALVE8_GPIO_PIN, GPIO_PIN_RESET)
#define VALVE8_TOGGLE()  HAL_GPIO_TogglePin(VALVE8_GPIO_PORT, VALVE8_GPIO_PIN)
#define VALVE8_STATE()   HAL_GPIO_ReadPin(VALVE8_GPIO_PORT, VALVE8_GPIO_PIN)

/* 水阀9控制 */
#define VALVE9_ON()      HAL_GPIO_WritePin(VALVE9_GPIO_PORT, VALVE9_GPIO_PIN, GPIO_PIN_SET)
#define VALVE9_OFF()     HAL_GPIO_WritePin(VALVE9_GPIO_PORT, VALVE9_GPIO_PIN, GPIO_PIN_RESET)
#define VALVE9_TOGGLE()  HAL_GPIO_TogglePin(VALVE9_GPIO_PORT, VALVE9_GPIO_PIN)
#define VALVE9_STATE()   HAL_GPIO_ReadPin(VALVE9_GPIO_PORT, VALVE9_GPIO_PIN)

/* 水阀10控制 */
#define VALVE10_ON()     HAL_GPIO_WritePin(VALVE10_GPIO_PORT, VALVE10_GPIO_PIN, GPIO_PIN_SET)
#define VALVE10_OFF()    HAL_GPIO_WritePin(VALVE10_GPIO_PORT, VALVE10_GPIO_PIN, GPIO_PIN_RESET)
#define VALVE10_TOGGLE() HAL_GPIO_TogglePin(VALVE10_GPIO_PORT, VALVE10_GPIO_PIN)
#define VALVE10_STATE()  HAL_GPIO_ReadPin(VALVE10_GPIO_PORT, VALVE10_GPIO_PIN)

///* 水阀11控制 */
//#define VALVE11_ON()     HAL_GPIO_WritePin(VALVE11_GPIO_PORT, VALVE11_GPIO_PIN, GPIO_PIN_SET)
//#define VALVE11_OFF()    HAL_GPIO_WritePin(VALVE11_GPIO_PORT, VALVE11_GPIO_PIN, GPIO_PIN_RESET)
//#define VALVE11_TOGGLE() HAL_GPIO_TogglePin(VALVE11_GPIO_PORT, VALVE11_GPIO_PIN)
//#define VALVE11_STATE()  HAL_GPIO_ReadPin(VALVE11_GPIO_PORT, VALVE11_GPIO_PIN)

///* 水阀12控制 */
//#define VALVE12_ON()     HAL_GPIO_WritePin(VALVE12_GPIO_PORT, VALVE12_GPIO_PIN, GPIO_PIN_SET)
//#define VALVE12_OFF()    HAL_GPIO_WritePin(VALVE12_GPIO_PORT, VALVE12_GPIO_PIN, GPIO_PIN_RESET)
//#define VALVE12_TOGGLE() HAL_GPIO_TogglePin(VALVE12_GPIO_PORT, VALVE12_GPIO_PIN)
//#define VALVE12_STATE()  HAL_GPIO_ReadPin(VALVE12_GPIO_PORT, VALVE12_GPIO_PIN)

/******************************************************************************************/

/* 搅拌电机GPIO定义 */
/* 搅拌电机1 - PD3 */
#define MOTOR1_GPIO_PORT                GPIOD
#define MOTOR1_GPIO_PIN                 GPIO_PIN_3
#define MOTOR1_GPIO_CLK_ENABLE()        do{ __HAL_RCC_GPIOD_CLK_ENABLE(); }while(0)

/* 搅拌电机2 - PD7 */
#define MOTOR2_GPIO_PORT                GPIOD
#define MOTOR2_GPIO_PIN                 GPIO_PIN_7
#define MOTOR2_GPIO_CLK_ENABLE()        do{ __HAL_RCC_GPIOD_CLK_ENABLE(); }while(0)

/* 搅拌电机3 - PB3 */
#define MOTOR3_GPIO_PORT                GPIOB
#define MOTOR3_GPIO_PIN                 GPIO_PIN_3
#define MOTOR3_GPIO_CLK_ENABLE()        do{ __HAL_RCC_GPIOB_CLK_ENABLE(); }while(0)

/* 搅拌电机4 - PB4 */
#define MOTOR4_GPIO_PORT                GPIOB
#define MOTOR4_GPIO_PIN                 GPIO_PIN_4
#define MOTOR4_GPIO_CLK_ENABLE()        do{ __HAL_RCC_GPIOB_CLK_ENABLE(); }while(0)

/* 搅拌电机5 - PB5 */
#define MOTOR5_GPIO_PORT                GPIOB
#define MOTOR5_GPIO_PIN                 GPIO_PIN_5
#define MOTOR5_GPIO_CLK_ENABLE()        do{ __HAL_RCC_GPIOB_CLK_ENABLE(); }while(0)

///* 搅拌电机6 - PE7 */
//#define MOTOR6_GPIO_PORT                GPIOE
//#define MOTOR6_GPIO_PIN                 GPIO_PIN_7
//#define MOTOR6_GPIO_CLK_ENABLE()        do{ __HAL_RCC_GPIOE_CLK_ENABLE(); }while(0)

/******************************************************************************************/

/* 搅拌电机控制宏定义 */
/* 搅拌电机1控制 */
#define MOTOR1_ON()      HAL_GPIO_WritePin(MOTOR1_GPIO_PORT, MOTOR1_GPIO_PIN, GPIO_PIN_SET)
#define MOTOR1_OFF()     HAL_GPIO_WritePin(MOTOR1_GPIO_PORT, MOTOR1_GPIO_PIN, GPIO_PIN_RESET)
#define MOTOR1_TOGGLE()  HAL_GPIO_TogglePin(MOTOR1_GPIO_PORT, MOTOR1_GPIO_PIN)
#define MOTOR1_STATE()   HAL_GPIO_ReadPin(MOTOR1_GPIO_PORT, MOTOR1_GPIO_PIN)

/* 搅拌电机2控制 */
#define MOTOR2_ON()      HAL_GPIO_WritePin(MOTOR2_GPIO_PORT, MOTOR2_GPIO_PIN, GPIO_PIN_SET)
#define MOTOR2_OFF()     HAL_GPIO_WritePin(MOTOR2_GPIO_PORT, MOTOR2_GPIO_PIN, GPIO_PIN_RESET)
#define MOTOR2_TOGGLE()  HAL_GPIO_TogglePin(MOTOR2_GPIO_PORT, MOTOR2_GPIO_PIN)
#define MOTOR2_STATE()   HAL_GPIO_ReadPin(MOTOR2_GPIO_PORT, MOTOR2_GPIO_PIN)

/* 搅拌电机3控制 */
#define MOTOR3_ON()      HAL_GPIO_WritePin(MOTOR3_GPIO_PORT, MOTOR3_GPIO_PIN, GPIO_PIN_SET)
#define MOTOR3_OFF()     HAL_GPIO_WritePin(MOTOR3_GPIO_PORT, MOTOR3_GPIO_PIN, GPIO_PIN_RESET)
#define MOTOR3_TOGGLE()  HAL_GPIO_TogglePin(MOTOR3_GPIO_PORT, MOTOR3_GPIO_PIN)
#define MOTOR3_STATE()   HAL_GPIO_ReadPin(MOTOR3_GPIO_PORT, MOTOR3_GPIO_PIN)

/* 搅拌电机4控制 */
#define MOTOR4_ON()      HAL_GPIO_WritePin(MOTOR4_GPIO_PORT, MOTOR4_GPIO_PIN, GPIO_PIN_SET)
#define MOTOR4_OFF()     HAL_GPIO_WritePin(MOTOR4_GPIO_PORT, MOTOR4_GPIO_PIN, GPIO_PIN_RESET)
#define MOTOR4_TOGGLE()  HAL_GPIO_TogglePin(MOTOR4_GPIO_PORT, MOTOR4_GPIO_PIN)
#define MOTOR4_STATE()   HAL_GPIO_ReadPin(MOTOR4_GPIO_PORT, MOTOR4_GPIO_PIN)

/* 搅拌电机5控制 */
#define MOTOR5_ON()      HAL_GPIO_WritePin(MOTOR5_GPIO_PORT, MOTOR5_GPIO_PIN, GPIO_PIN_SET)
#define MOTOR5_OFF()     HAL_GPIO_WritePin(MOTOR5_GPIO_PORT, MOTOR5_GPIO_PIN, GPIO_PIN_RESET)
#define MOTOR5_TOGGLE()  HAL_GPIO_TogglePin(MOTOR5_GPIO_PORT, MOTOR5_GPIO_PIN)
#define MOTOR5_STATE()   HAL_GPIO_ReadPin(MOTOR5_GPIO_PORT, MOTOR5_GPIO_PIN)

///* 搅拌电机6控制 */
//#define MOTOR6_ON()      HAL_GPIO_WritePin(MOTOR6_GPIO_PORT, MOTOR6_GPIO_PIN, GPIO_PIN_SET)
//#define MOTOR6_OFF()     HAL_GPIO_WritePin(MOTOR6_GPIO_PORT, MOTOR6_GPIO_PIN, GPIO_PIN_RESET)
//#define MOTOR6_TOGGLE()  HAL_GPIO_TogglePin(MOTOR6_GPIO_PORT, MOTOR6_GPIO_PIN)
//#define MOTOR6_STATE()   HAL_GPIO_ReadPin(MOTOR6_GPIO_PORT, MOTOR6_GPIO_PIN)

/******************************************************************************************/

/* 送粉电机GPIO定义 */
/* 送粉电机1 - PB12(正转), PB13(反转) */
#define POWDER1_FWD_GPIO_PORT           GPIOB
#define POWDER1_FWD_GPIO_PIN            GPIO_PIN_12
#define POWDER1_BWD_GPIO_PORT           GPIOB
#define POWDER1_BWD_GPIO_PIN            GPIO_PIN_13
#define POWDER1_GPIO_CLK_ENABLE()       do{ __HAL_RCC_GPIOB_CLK_ENABLE(); }while(0)

/* 送粉电机2 - PB10(正转), PB11(反转) */
#define POWDER2_FWD_GPIO_PORT           GPIOB
#define POWDER2_FWD_GPIO_PIN            GPIO_PIN_10
#define POWDER2_BWD_GPIO_PORT           GPIOB
#define POWDER2_BWD_GPIO_PIN            GPIO_PIN_11
#define POWDER2_GPIO_CLK_ENABLE()       do{ __HAL_RCC_GPIOB_CLK_ENABLE(); }while(0)

/* 送粉电机3 - PE14(正转), PE15(反转) */
#define POWDER3_FWD_GPIO_PORT           GPIOE
#define POWDER3_FWD_GPIO_PIN            GPIO_PIN_14
#define POWDER3_BWD_GPIO_PORT           GPIOE
#define POWDER3_BWD_GPIO_PIN            GPIO_PIN_15
#define POWDER3_GPIO_CLK_ENABLE()       do{ __HAL_RCC_GPIOE_CLK_ENABLE(); }while(0)

/* 送粉电机4 - PE12(正转), PE13(反转) */
#define POWDER4_FWD_GPIO_PORT           GPIOE
#define POWDER4_FWD_GPIO_PIN            GPIO_PIN_12
#define POWDER4_BWD_GPIO_PORT           GPIOE
#define POWDER4_BWD_GPIO_PIN            GPIO_PIN_13
#define POWDER4_GPIO_CLK_ENABLE()       do{ __HAL_RCC_GPIOE_CLK_ENABLE(); }while(0)

///* 送粉电机5 - PB12(正转), PB13(反转) */
//#define POWDER5_FWD_GPIO_PORT           GPIOB
//#define POWDER5_FWD_GPIO_PIN            GPIO_PIN_12
//#define POWDER5_BWD_GPIO_PORT           GPIOB
//#define POWDER5_BWD_GPIO_PIN            GPIO_PIN_13
//#define POWDER5_GPIO_CLK_ENABLE()       do{ __HAL_RCC_GPIOB_CLK_ENABLE(); }while(0)

///* 送粉电机6 - PB10(正转), PB11(反转) */
//#define POWDER6_FWD_GPIO_PORT           GPIOB
//#define POWDER6_FWD_GPIO_PIN            GPIO_PIN_10
//#define POWDER6_BWD_GPIO_PORT           GPIOB
//#define POWDER6_BWD_GPIO_PIN            GPIO_PIN_11
//#define POWDER6_GPIO_CLK_ENABLE()       do{ __HAL_RCC_GPIOB_CLK_ENABLE(); }while(0)

/******************************************************************************************/

/* 送粉电机控制宏定义 */
/* 送粉电机1控制 */
#define POWDER1_FWD_ON()    HAL_GPIO_WritePin(POWDER1_FWD_GPIO_PORT, POWDER1_FWD_GPIO_PIN, GPIO_PIN_SET)
#define POWDER1_FWD_OFF()   HAL_GPIO_WritePin(POWDER1_FWD_GPIO_PORT, POWDER1_FWD_GPIO_PIN, GPIO_PIN_RESET)
#define POWDER1_BWD_ON()    HAL_GPIO_WritePin(POWDER1_BWD_GPIO_PORT, POWDER1_BWD_GPIO_PIN, GPIO_PIN_SET)
#define POWDER1_BWD_OFF()   HAL_GPIO_WritePin(POWDER1_BWD_GPIO_PORT, POWDER1_BWD_GPIO_PIN, GPIO_PIN_RESET)
#define POWDER1_STOP()      do{ POWDER1_FWD_OFF(); POWDER1_BWD_OFF(); }while(0)

/* 送粉电机2控制 */
#define POWDER2_FWD_ON()    HAL_GPIO_WritePin(POWDER2_FWD_GPIO_PORT, POWDER2_FWD_GPIO_PIN, GPIO_PIN_SET)
#define POWDER2_FWD_OFF()   HAL_GPIO_WritePin(POWDER2_FWD_GPIO_PORT, POWDER2_FWD_GPIO_PIN, GPIO_PIN_RESET)
#define POWDER2_BWD_ON()    HAL_GPIO_WritePin(POWDER2_BWD_GPIO_PORT, POWDER2_BWD_GPIO_PIN, GPIO_PIN_SET)
#define POWDER2_BWD_OFF()   HAL_GPIO_WritePin(POWDER2_BWD_GPIO_PORT, POWDER2_BWD_GPIO_PIN, GPIO_PIN_RESET)
#define POWDER2_STOP()      do{ POWDER2_FWD_OFF(); POWDER2_BWD_OFF(); }while(0)

/* 送粉电机3控制 */
#define POWDER3_FWD_ON()    HAL_GPIO_WritePin(POWDER3_FWD_GPIO_PORT, POWDER3_FWD_GPIO_PIN, GPIO_PIN_SET)
#define POWDER3_FWD_OFF()   HAL_GPIO_WritePin(POWDER3_FWD_GPIO_PORT, POWDER3_FWD_GPIO_PIN, GPIO_PIN_RESET)
#define POWDER3_BWD_ON()    HAL_GPIO_WritePin(POWDER3_BWD_GPIO_PORT, POWDER3_BWD_GPIO_PIN, GPIO_PIN_SET)
#define POWDER3_BWD_OFF()   HAL_GPIO_WritePin(POWDER3_BWD_GPIO_PORT, POWDER3_BWD_GPIO_PIN, GPIO_PIN_RESET)
#define POWDER3_STOP()      do{ POWDER3_FWD_OFF(); POWDER3_BWD_OFF(); }while(0)

/* 送粉电机4控制 */
#define POWDER4_FWD_ON()    HAL_GPIO_WritePin(POWDER4_FWD_GPIO_PORT, POWDER4_FWD_GPIO_PIN, GPIO_PIN_SET)
#define POWDER4_FWD_OFF()   HAL_GPIO_WritePin(POWDER4_FWD_GPIO_PORT, POWDER4_FWD_GPIO_PIN, GPIO_PIN_RESET)
#define POWDER4_BWD_ON()    HAL_GPIO_WritePin(POWDER4_BWD_GPIO_PORT, POWDER4_BWD_GPIO_PIN, GPIO_PIN_SET)
#define POWDER4_BWD_OFF()   HAL_GPIO_WritePin(POWDER4_BWD_GPIO_PORT, POWDER4_BWD_GPIO_PIN, GPIO_PIN_RESET)
#define POWDER4_STOP()      do{ POWDER4_FWD_OFF(); POWDER4_BWD_OFF(); }while(0)

///* 送粉电机5控制 */
//#define POWDER5_FWD_ON()    HAL_GPIO_WritePin(POWDER5_FWD_GPIO_PORT, POWDER5_FWD_GPIO_PIN, GPIO_PIN_SET)
//#define POWDER5_FWD_OFF()   HAL_GPIO_WritePin(POWDER5_FWD_GPIO_PORT, POWDER5_FWD_GPIO_PIN, GPIO_PIN_RESET)
//#define POWDER5_BWD_ON()    HAL_GPIO_WritePin(POWDER5_BWD_GPIO_PORT, POWDER5_BWD_GPIO_PIN, GPIO_PIN_SET)
//#define POWDER5_BWD_OFF()   HAL_GPIO_WritePin(POWDER5_BWD_GPIO_PORT, POWDER5_BWD_GPIO_PIN, GPIO_PIN_RESET)
//#define POWDER5_STOP()      do{ POWDER5_FWD_OFF(); POWDER5_BWD_OFF(); }while(0)

///* 送粉电机6控制 */
//#define POWDER6_FWD_ON()    HAL_GPIO_WritePin(POWDER6_FWD_GPIO_PORT, POWDER6_FWD_GPIO_PIN, GPIO_PIN_SET)
//#define POWDER6_FWD_OFF()   HAL_GPIO_WritePin(POWDER6_FWD_GPIO_PORT, POWDER6_FWD_GPIO_PIN, GPIO_PIN_RESET)
//#define POWDER6_BWD_ON()    HAL_GPIO_WritePin(POWDER6_BWD_GPIO_PORT, POWDER6_BWD_GPIO_PIN, GPIO_PIN_SET)
//#define POWDER6_BWD_OFF()   HAL_GPIO_WritePin(POWDER6_BWD_GPIO_PORT, POWDER6_BWD_GPIO_PIN, GPIO_PIN_RESET)
//#define POWDER6_STOP()      do{ POWDER6_FWD_OFF(); POWDER6_BWD_OFF(); }while(0)

/******************************************************************************************/

/* 循环泵GPIO定义 */
/* 循环泵1 - PE3 */
#define CPUMP1_GPIO_PORT                GPIOE
#define CPUMP1_GPIO_PIN                 GPIO_PIN_3
#define CPUMP1_GPIO_CLK_ENABLE()        do{ __HAL_RCC_GPIOE_CLK_ENABLE(); }while(0)

/* 循环泵2 - PE4 */
#define CPUMP2_GPIO_PORT                GPIOE
#define CPUMP2_GPIO_PIN                 GPIO_PIN_4
#define CPUMP2_GPIO_CLK_ENABLE()        do{ __HAL_RCC_GPIOE_CLK_ENABLE(); }while(0)

/* 循环泵3 - PE5 */
#define CPUMP3_GPIO_PORT                GPIOE
#define CPUMP3_GPIO_PIN                 GPIO_PIN_5
#define CPUMP3_GPIO_CLK_ENABLE()        do{ __HAL_RCC_GPIOE_CLK_ENABLE(); }while(0)

/* 循环泵4 - PE6 */
#define CPUMP4_GPIO_PORT                GPIOE
#define CPUMP4_GPIO_PIN                 GPIO_PIN_6
#define CPUMP4_GPIO_CLK_ENABLE()        do{ __HAL_RCC_GPIOE_CLK_ENABLE(); }while(0)

/* 循环泵5 - PC13 */
#define CPUMP5_GPIO_PORT                GPIOC
#define CPUMP5_GPIO_PIN                 GPIO_PIN_13
#define CPUMP5_GPIO_CLK_ENABLE()        do{ __HAL_RCC_GPIOC_CLK_ENABLE(); }while(0)

/* 循环泵6 - PC14 */
#define CPUMP6_GPIO_PORT                GPIOC
#define CPUMP6_GPIO_PIN                 GPIO_PIN_14
#define CPUMP6_GPIO_CLK_ENABLE()        do{ __HAL_RCC_GPIOC_CLK_ENABLE(); }while(0)

///* 循环泵7 - PE8 */
//#define CPUMP7_GPIO_PORT                GPIOE
//#define CPUMP7_GPIO_PIN                 GPIO_PIN_8
//#define CPUMP7_GPIO_CLK_ENABLE()        do{ __HAL_RCC_GPIOE_CLK_ENABLE(); }while(0)

/******************************************************************************************/

/* 循环泵控制宏定义 */
/* 循环泵1控制 */
#define CPUMP1_ON()      HAL_GPIO_WritePin(CPUMP1_GPIO_PORT, CPUMP1_GPIO_PIN, GPIO_PIN_SET)
#define CPUMP1_OFF()     HAL_GPIO_WritePin(CPUMP1_GPIO_PORT, CPUMP1_GPIO_PIN, GPIO_PIN_RESET)
#define CPUMP1_TOGGLE()  HAL_GPIO_TogglePin(CPUMP1_GPIO_PORT, CPUMP1_GPIO_PIN)
#define CPUMP1_STATE()   HAL_GPIO_ReadPin(CPUMP1_GPIO_PORT, CPUMP1_GPIO_PIN)

/* 循环泵2控制 */
#define CPUMP2_ON()      HAL_GPIO_WritePin(CPUMP2_GPIO_PORT, CPUMP2_GPIO_PIN, GPIO_PIN_SET)
#define CPUMP2_OFF()     HAL_GPIO_WritePin(CPUMP2_GPIO_PORT, CPUMP2_GPIO_PIN, GPIO_PIN_RESET)
#define CPUMP2_TOGGLE()  HAL_GPIO_TogglePin(CPUMP2_GPIO_PORT, CPUMP2_GPIO_PIN)
#define CPUMP2_STATE()   HAL_GPIO_ReadPin(CPUMP2_GPIO_PORT, CPUMP2_GPIO_PIN)

/* 循环泵3控制 */
#define CPUMP3_ON()      HAL_GPIO_WritePin(CPUMP3_GPIO_PORT, CPUMP3_GPIO_PIN, GPIO_PIN_SET)
#define CPUMP3_OFF()     HAL_GPIO_WritePin(CPUMP3_GPIO_PORT, CPUMP3_GPIO_PIN, GPIO_PIN_RESET)
#define CPUMP3_TOGGLE()  HAL_GPIO_TogglePin(CPUMP3_GPIO_PORT, CPUMP3_GPIO_PIN)
#define CPUMP3_STATE()   HAL_GPIO_ReadPin(CPUMP3_GPIO_PORT, CPUMP3_GPIO_PIN)

/* 循环泵4控制 */
#define CPUMP4_ON()      HAL_GPIO_WritePin(CPUMP4_GPIO_PORT, CPUMP4_GPIO_PIN, GPIO_PIN_SET)
#define CPUMP4_OFF()     HAL_GPIO_WritePin(CPUMP4_GPIO_PORT, CPUMP4_GPIO_PIN, GPIO_PIN_RESET)
#define CPUMP4_TOGGLE()  HAL_GPIO_TogglePin(CPUMP4_GPIO_PORT, CPUMP4_GPIO_PIN)
#define CPUMP4_STATE()   HAL_GPIO_ReadPin(CPUMP4_GPIO_PORT, CPUMP4_GPIO_PIN)

/* 循环泵5控制 */
#define CPUMP5_ON()      HAL_GPIO_WritePin(CPUMP5_GPIO_PORT, CPUMP5_GPIO_PIN, GPIO_PIN_SET)
#define CPUMP5_OFF()     HAL_GPIO_WritePin(CPUMP5_GPIO_PORT, CPUMP5_GPIO_PIN, GPIO_PIN_RESET)
#define CPUMP5_TOGGLE()  HAL_GPIO_TogglePin(CPUMP5_GPIO_PORT, CPUMP5_GPIO_PIN)
#define CPUMP5_STATE()   HAL_GPIO_ReadPin(CPUMP5_GPIO_PORT, CPUMP5_GPIO_PIN)

/* 循环泵6控制 */
#define CPUMP6_ON()      HAL_GPIO_WritePin(CPUMP6_GPIO_PORT, CPUMP6_GPIO_PIN, GPIO_PIN_SET)
#define CPUMP6_OFF()     HAL_GPIO_WritePin(CPUMP6_GPIO_PORT, CPUMP6_GPIO_PIN, GPIO_PIN_RESET)
#define CPUMP6_TOGGLE()  HAL_GPIO_TogglePin(CPUMP6_GPIO_PORT, CPUMP6_GPIO_PIN)
#define CPUMP6_STATE()   HAL_GPIO_ReadPin(CPUMP6_GPIO_PORT, CPUMP6_GPIO_PIN)

///* 循环泵7控制 */
//#define CPUMP7_ON()      HAL_GPIO_WritePin(CPUMP7_GPIO_PORT, CPUMP7_GPIO_PIN, GPIO_PIN_SET)
//#define CPUMP7_OFF()     HAL_GPIO_WritePin(CPUMP7_GPIO_PORT, CPUMP7_GPIO_PIN, GPIO_PIN_RESET)
//#define CPUMP7_TOGGLE()  HAL_GPIO_TogglePin(CPUMP7_GPIO_PORT, CPUMP7_GPIO_PIN)
//#define CPUMP7_STATE()   HAL_GPIO_ReadPin(CPUMP7_GPIO_PORT, CPUMP7_GPIO_PIN)

/******************************************************************************************/

/* UV灯GPIO定义 */
/* UV1检测 - PF4, UV1控制 - PF5 */
#define UV1_DETECT_GPIO_PORT             GPIOF
#define UV1_DETECT_GPIO_PIN              GPIO_PIN_4
#define UV1_CONTROL_GPIO_PORT            GPIOF
#define UV1_CONTROL_GPIO_PIN             GPIO_PIN_5
#define UV1_GPIO_CLK_ENABLE()            do{ __HAL_RCC_GPIOF_CLK_ENABLE(); }while(0)

/* UV2检测 - PF3, UV2控制 - PF6 */
#define UV2_DETECT_GPIO_PORT             GPIOF
#define UV2_DETECT_GPIO_PIN              GPIO_PIN_3
#define UV2_CONTROL_GPIO_PORT            GPIOF
#define UV2_CONTROL_GPIO_PIN             GPIO_PIN_6
#define UV2_GPIO_CLK_ENABLE()            do{ __HAL_RCC_GPIOF_CLK_ENABLE(); }while(0)

/* UV3检测 - PF2, UV3控制 - PF7 */
#define UV3_DETECT_GPIO_PORT             GPIOF
#define UV3_DETECT_GPIO_PIN              GPIO_PIN_2
#define UV3_CONTROL_GPIO_PORT            GPIOF
#define UV3_CONTROL_GPIO_PIN             GPIO_PIN_7
#define UV3_GPIO_CLK_ENABLE()            do{ __HAL_RCC_GPIOF_CLK_ENABLE(); }while(0)

/* UV4检测 - PF1, UV4控制 - PF8 */
#define UV4_DETECT_GPIO_PORT             GPIOF
#define UV4_DETECT_GPIO_PIN              GPIO_PIN_1
#define UV4_CONTROL_GPIO_PORT            GPIOF
#define UV4_CONTROL_GPIO_PIN             GPIO_PIN_8
#define UV4_GPIO_CLK_ENABLE()            do{ __HAL_RCC_GPIOF_CLK_ENABLE(); }while(0)

/* UV5检测 - PF0, UV5控制 - PF9 */
#define UV5_DETECT_GPIO_PORT             GPIOF
#define UV5_DETECT_GPIO_PIN              GPIO_PIN_0
#define UV5_CONTROL_GPIO_PORT            GPIOF
#define UV5_CONTROL_GPIO_PIN             GPIO_PIN_9
#define UV5_GPIO_CLK_ENABLE()            do{ __HAL_RCC_GPIOF_CLK_ENABLE(); }while(0)

/* UV6检测 - PC15, UV6控制 - PF10 */
#define UV6_DETECT_GPIO_PORT             GPIOC
#define UV6_DETECT_GPIO_PIN              GPIO_PIN_15
#define UV6_CONTROL_GPIO_PORT            GPIOF
#define UV6_CONTROL_GPIO_PIN             GPIO_PIN_10
#define UV6_GPIO_CLK_ENABLE()            do{ __HAL_RCC_GPIOC_CLK_ENABLE(); __HAL_RCC_GPIOF_CLK_ENABLE(); }while(0)

/******************************************************************************************/

/* UV灯控制宏定义 */
/* UV1控制 */
#define UV1_ON()         HAL_GPIO_WritePin(UV1_CONTROL_GPIO_PORT, UV1_CONTROL_GPIO_PIN, GPIO_PIN_SET)
#define UV1_OFF()        HAL_GPIO_WritePin(UV1_CONTROL_GPIO_PORT, UV1_CONTROL_GPIO_PIN, GPIO_PIN_RESET)
#define UV1_TOGGLE()     HAL_GPIO_TogglePin(UV1_CONTROL_GPIO_PORT, UV1_CONTROL_GPIO_PIN)
#define UV1_STATE()      HAL_GPIO_ReadPin(UV1_CONTROL_GPIO_PORT, UV1_CONTROL_GPIO_PIN)
#define UV1_DETECT()     HAL_GPIO_ReadPin(UV1_DETECT_GPIO_PORT, UV1_DETECT_GPIO_PIN)

/* UV2控制 */
#define UV2_ON()         HAL_GPIO_WritePin(UV2_CONTROL_GPIO_PORT, UV2_CONTROL_GPIO_PIN, GPIO_PIN_SET)
#define UV2_OFF()        HAL_GPIO_WritePin(UV2_CONTROL_GPIO_PORT, UV2_CONTROL_GPIO_PIN, GPIO_PIN_RESET)
#define UV2_TOGGLE()     HAL_GPIO_TogglePin(UV2_CONTROL_GPIO_PORT, UV2_CONTROL_GPIO_PIN)
#define UV2_STATE()      HAL_GPIO_ReadPin(UV2_CONTROL_GPIO_PORT, UV2_CONTROL_GPIO_PIN)
#define UV2_DETECT()     HAL_GPIO_ReadPin(UV2_DETECT_GPIO_PORT, UV2_DETECT_GPIO_PIN)

/* UV3控制 */
#define UV3_ON()         HAL_GPIO_WritePin(UV3_CONTROL_GPIO_PORT, UV3_CONTROL_GPIO_PIN, GPIO_PIN_SET)
#define UV3_OFF()        HAL_GPIO_WritePin(UV3_CONTROL_GPIO_PORT, UV3_CONTROL_GPIO_PIN, GPIO_PIN_RESET)
#define UV3_TOGGLE()     HAL_GPIO_TogglePin(UV3_CONTROL_GPIO_PORT, UV3_CONTROL_GPIO_PIN)
#define UV3_STATE()      HAL_GPIO_ReadPin(UV3_CONTROL_GPIO_PORT, UV3_CONTROL_GPIO_PIN)
#define UV3_DETECT()     HAL_GPIO_ReadPin(UV3_DETECT_GPIO_PORT, UV3_DETECT_GPIO_PIN)

/* UV4控制 */
#define UV4_ON()         HAL_GPIO_WritePin(UV4_CONTROL_GPIO_PORT, UV4_CONTROL_GPIO_PIN, GPIO_PIN_SET)
#define UV4_OFF()        HAL_GPIO_WritePin(UV4_CONTROL_GPIO_PORT, UV4_CONTROL_GPIO_PIN, GPIO_PIN_RESET)
#define UV4_TOGGLE()     HAL_GPIO_TogglePin(UV4_CONTROL_GPIO_PORT, UV4_CONTROL_GPIO_PIN)
#define UV4_STATE()      HAL_GPIO_ReadPin(UV4_CONTROL_GPIO_PORT, UV4_CONTROL_GPIO_PIN)
#define UV4_DETECT()     HAL_GPIO_ReadPin(UV4_DETECT_GPIO_PORT, UV4_DETECT_GPIO_PIN)

/* UV5控制 */
#define UV5_ON()         HAL_GPIO_WritePin(UV5_CONTROL_GPIO_PORT, UV5_CONTROL_GPIO_PIN, GPIO_PIN_SET)
#define UV5_OFF()        HAL_GPIO_WritePin(UV5_CONTROL_GPIO_PORT, UV5_CONTROL_GPIO_PIN, GPIO_PIN_RESET)
#define UV5_TOGGLE()     HAL_GPIO_TogglePin(UV5_CONTROL_GPIO_PORT, UV5_CONTROL_GPIO_PIN)
#define UV5_STATE()      HAL_GPIO_ReadPin(UV5_CONTROL_GPIO_PORT, UV5_CONTROL_GPIO_PIN)
#define UV5_DETECT()     HAL_GPIO_ReadPin(UV5_DETECT_GPIO_PORT, UV5_DETECT_GPIO_PIN)

/* UV6控制 */
#define UV6_ON()         HAL_GPIO_WritePin(UV6_CONTROL_GPIO_PORT, UV6_CONTROL_GPIO_PIN, GPIO_PIN_SET)
#define UV6_OFF()        HAL_GPIO_WritePin(UV6_CONTROL_GPIO_PORT, UV6_CONTROL_GPIO_PIN, GPIO_PIN_RESET)
#define UV6_TOGGLE()     HAL_GPIO_TogglePin(UV6_CONTROL_GPIO_PORT, UV6_CONTROL_GPIO_PIN)
#define UV6_STATE()      HAL_GPIO_ReadPin(UV6_CONTROL_GPIO_PORT, UV6_CONTROL_GPIO_PIN)
#define UV6_DETECT()     HAL_GPIO_ReadPin(UV6_DETECT_GPIO_PORT, UV6_DETECT_GPIO_PIN)

/******************************************************************************************/

/* 函数声明 */
void device_init(void);                    /* 初始化所有水阀 */
void water_init(uint8_t water_num);        /* 初始化指定水阀 (1-12) */
void water_on(uint8_t water_num);          /* 打开指定水阀 (0-11, 对应水阀1-12) */
void water_off(uint8_t water_num);         /* 关闭指定水阀 (0-11, 对应水阀1-12) */
void water_toggle(uint8_t water_num);      /* 切换指定水阀状态 (0-11, 对应水阀1-12) */
uint8_t water_get_state(uint8_t water_num); /* 获取指定水阀状态 (0-11, 对应水阀1-12) */
void all_waters_off(void);                 /* 关闭所有水阀 */
void all_waters_on(void);                  /* 打开所有水阀 */


/* 搅拌电机函数声明 */
void mixer_init(uint8_t mixer_num);        /* 初始化指定搅拌电机 */
void mixer_on(uint8_t mixer_num);          /* 打开指定搅拌电机 */
void mixer_off(uint8_t mixer_num);         /* 关闭指定搅拌电机 */
void mixer_on1(uint8_t mixer_num);          /* 打开指定搅拌电机 */
void mixer_off1(uint8_t mixer_num);         /* 关闭指定搅拌电机 */
void mixer_toggle(uint8_t mixer_num);      /* 切换指定搅拌电机状态 */
uint8_t mixer_get_state(uint8_t mixer_num); /* 获取指定搅拌电机状态 */
void all_mixers_off(void);                 /* 关闭所有搅拌电机 */
void all_mixers_on(void);                  /* 打开所有搅拌电机 */


/* 送粉电机函数声明 */
void powder_init(uint8_t powder_num);      /* 初始化指定送粉电机 */
void powder_forward(uint8_t powder_num);   /* 送粉电机正转 */
void powder_backward(uint8_t powder_num);  /* 送粉电机反转 */
void powder_stop(uint8_t powder_num);      /* 送粉电机停止 */
uint8_t powder_get_state(uint8_t powder_num); /* 获取指定送粉电机状态 */
void all_powders_stop(void);               /* 停止所有送粉电机 */


/* 循环泵函数声明 */
void cpump_init(uint8_t cpump_num);        /* 初始化指定循环泵 */
void cpump_on(uint8_t cpump_num);          /* 打开指定循环泵 */
void cpump_off(uint8_t cpump_num);         /* 关闭指定循环泵 */
void cpump_toggle(uint8_t cpump_num);      /* 切换指定循环泵状态 */
uint8_t cpump_get_state(uint8_t cpump_num); /* 获取指定循环泵状态 */
void all_cpumps_off(void);                 /* 关闭所有循环泵 */
void all_cpumps_on(void);                  /* 打开所有循环泵 */

/* UV灯函数声明 */
void uv_init(uint8_t uv_num);              /* 初始化指定UV灯 (1-6) */
void uv_on(uint8_t uv_num);                /* 打开指定UV灯 (1-6) */
void uv_off(uint8_t uv_num);               /* 关闭指定UV灯 (1-6) */
void uv_toggle(uint8_t uv_num);            /* 切换指定UV灯状态 (1-6) */
uint8_t uv_get_state(uint8_t uv_num);      /* 获取指定UV灯状态 (1-6) */
uint8_t uv_get_detect(uint8_t uv_num);     /* 获取指定UV灯检测状态 (1-6) */
void all_uvs_off(void);                    /* 关闭所有UV灯 */
void all_uvs_on(void);                     /* 打开所有UV灯 */
void powder_forward1(uint8_t powder_num);
void powder_stop1(uint8_t powder_num);
#endif
