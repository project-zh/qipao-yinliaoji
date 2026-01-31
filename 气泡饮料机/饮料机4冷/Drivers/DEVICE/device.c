#include "device.h"
#include "adc_m.h"
extern int temp_cold1;
extern uint8_t Stirring_Flag[12];
extern unsigned char speed_mixdelay[12];
static Powder_PWM_TypeDef powder_pwm[6] = {0};
static Mixer_PWM_TypeDef mixer_pwm[6] = {0};  // 新增搅拌电机PWM控制数组
/**
 * @brief 初始化送粉电机PWM控制
 */
void powder_pwm_init(void)
{
    for(int i = 0; i < 6; i++) {
        powder_pwm[i].enable = 0;
        powder_pwm[i].duty_cycle = 0;
        powder_pwm[i].counter = 0;
        powder_pwm[i].output_state = 0;
    }
}
void mixer_pwm_init(void)
{
    for(int i = 0; i < 6; i++) {
        mixer_pwm[i].enable = 0;
        mixer_pwm[i].duty_cycle = 0;
        mixer_pwm[i].counter = 0;
        mixer_pwm[i].output_state = 0;
    }
}
/**
 * @brief 设置送粉电机速度和方向
 * @param powder_num: 送粉电机编号 (1-6)
 * @param direction: 方向 (0:停止, 1:正转, 2:反转)
 * @param speed: 速度 (0-100)
 */
void powder_pwm_set_speed(uint8_t powder_num, uint8_t speed)
{
    if(powder_num < 2 || powder_num > 5) return;
    
    uint8_t index = powder_num-2;
    
    // 限制速度范围
    if(speed > 100) speed = 100;
    // 如果从停止状态启动，确保先完全停止
    if(speed > 0 && powder_pwm[index].enable == 0) {
        powder_stop(powder_num); // 确保硬件处于停止状态
    }
    powder_pwm[index].enable = (speed > 0) ? 1 : 0;
    powder_pwm[index].duty_cycle = speed;
    
    // 如果速度为0，立即关闭电机
    if(speed == 0) {
        powder_pwm[index].output_state = 0;
        powder_stop(powder_num);
    }
}
void mixer_pwm_set_speed(uint8_t mixer_num, uint8_t speed)
{
    if(mixer_num < 1 || mixer_num > 5) return;
    
    uint8_t index = mixer_num - 1;

    // 限制速度范围
    if(speed > 100) speed = 100;
    // 如果从停止状态启动，确保先完全停止
    if(speed > 0 && mixer_pwm[index].enable == 0) {
        mixer_off1(mixer_num); // 确保硬件处于停止状态
    }
    mixer_pwm[index].enable = (speed > 0) ? 1 : 0;
    mixer_pwm[index].duty_cycle = speed;
    
    // 如果速度为0，立即关闭电机
    if(speed == 0) {
        mixer_pwm[index].output_state = 0;
        mixer_off1(mixer_num);
    }
}

/**
 * @brief PWM更新函数，需要在定时器中断中定期调用
 * 调用周期 = POWDER_PWM_PERIOD_MS / POWDER_PWM_RESOLUTION
 * 例如：10ms周期，100分辨率 -> 每0.1ms调用一次
 */
void powder_pwm_update(void)
{
    static uint16_t pwm_tick = 0;
    uint8_t current_speed;
    pwm_tick++;
    if(pwm_tick >= 100) {  // 100ms PWM周期
        pwm_tick = 0;
    }
    if(temp_cold1 > 5) {
        current_speed = 50;  // 温度高时降速
    } else {
        current_speed = 100; // 温度低时全速
    }
    for(int i = 0; i < 4; i++) {  // 只处理4个电机
			if(powder_pwm[i].enable && powder_pwm[i].duty_cycle > 0) {
            powder_pwm[i].duty_cycle = current_speed;
        }
        if(powder_pwm[i].enable && powder_pwm[i].duty_cycle > 0) {
            // 根据占空比控制输出状态
           volatile uint8_t new_state = (pwm_tick < powder_pwm[i].duty_cycle) ? 1 : 0;
            
            // 状态改变时才更新GPIO，减少操作频率
            if(new_state != powder_pwm[i].output_state) {
                powder_pwm[i].output_state = new_state;
                
                if(new_state) {
                    // PWM开启阶段 - 正转控制
                    // 索引i对应电机编号：0->2, 1->3, 2->4, 3->5
                    switch(i) {
                        case 0:  // 送粉电机2
                            POWDER2_BWD_OFF();
                            POWDER2_FWD_ON();
                            break;
                        case 1:  // 送粉电机3
                            POWDER3_BWD_OFF();
                            POWDER3_FWD_ON();
                            break;
                        case 2:  // 送粉电机4
                            POWDER4_BWD_OFF();
                            POWDER4_FWD_ON();
                            break;
//                        case 3:  // 送粉电机5
//                            POWDER5_BWD_OFF();
//                            POWDER5_FWD_ON();
//                            break;
                    }
                } else {
                    // PWM关闭阶段 - 停止电机
                    switch(i) {
                        case 0: POWDER2_STOP(); break;  // 电机2
                        case 1: POWDER3_STOP(); break;  // 电机3
                        case 2: POWDER4_STOP(); break;  // 电机4
//                        case 3: POWDER5_STOP(); break;  // 电机5
                    }
                }
            }
        }  else {
            // 关键修改：如果电机被禁用或占空比为0，确保完全停止
          
            if (!powder_pwm[i].enable || powder_pwm[i].duty_cycle == 0) {
                if (powder_pwm[i].output_state != 0) {
                    powder_pwm[i].output_state = 0;
                    // 强制停止电机，确保所有控制引脚都关闭
                    switch(i) {
                        case 0:  // 电机2
                            POWDER2_FWD_OFF();
                            POWDER2_BWD_OFF();
                            break;
                        case 1:  // 电机3
                            POWDER3_FWD_OFF();
                            POWDER3_BWD_OFF();
                            break;
                        case 2:  // 电机4
                            POWDER4_FWD_OFF();
                            POWDER4_BWD_OFF();
                            break;
//                        case 3:  // 电机5
//                            POWDER5_FWD_OFF();
//                            POWDER5_BWD_OFF();
//                            break;
                    }
                }
            }
        }
    }
}
/**
 * @brief 搅拌电机PWM更新函数
 */
void mixer_pwm_update(void)
{
    static uint16_t mixer_pwm_tick = 0;
    mixer_pwm_tick++;
    if(mixer_pwm_tick >= 100) {  // 100ms PWM周期
        mixer_pwm_tick = 0;
    }
    
    for(int i = 0; i < 5; i++) {  // 处理5个搅拌电机
        if(mixer_pwm[i].enable && mixer_pwm[i].duty_cycle > 0) {
            // 根据占空比控制输出状态
            volatile uint8_t new_state = (mixer_pwm_tick < mixer_pwm[i].duty_cycle) ? 1 : 0;
            
            // 状态改变时才更新GPIO，减少操作频率
            if(new_state != mixer_pwm[i].output_state) {
                mixer_pwm[i].output_state = new_state;
                
                if(new_state) {
                    // PWM开启阶段 - 打开搅拌电机
                    switch(i) {
                        case 0:  // 搅拌电机1
                            MOTOR1_ON();
                            break;
                        case 1:  // 搅拌电机2
                            MOTOR2_ON();
                            break;
                        case 2:  // 搅拌电机3
                            MOTOR3_ON();
                            break;
                        case 3:  // 搅拌电机4
                            MOTOR4_ON();
                            break;
                        case 4:  // 搅拌电机5
                            MOTOR5_ON();
                            break;
                    }
                } else {
                    // PWM关闭阶段 - 关闭搅拌电机
                    switch(i) {
                        case 0: MOTOR1_OFF(); break;
                        case 1: MOTOR2_OFF(); break;
                        case 2: MOTOR3_OFF(); break;
                        case 3: MOTOR4_OFF(); break;
                        case 4: MOTOR5_OFF(); break;
                    }
                }
            }
        } else {
            // 如果电机被禁用或占空比为0，确保完全停止
            if (!mixer_pwm[i].enable || mixer_pwm[i].duty_cycle == 0) {
                if (mixer_pwm[i].output_state != 0) {
                    mixer_pwm[i].output_state = 0;
                    // 强制关闭搅拌电机
                    switch(i) {
                        case 0: MOTOR1_OFF(); break;
                        case 1: MOTOR2_OFF(); break;
                        case 2: MOTOR3_OFF(); break;
                        case 3: MOTOR4_OFF(); break;
                        case 4: MOTOR5_OFF(); break;
                    }
                }
            }
        }
    }
}
/**
 * @brief 初始化所有水阀GPIO
 */
void device_init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    
    /* 使能GPIO时钟 */
    __HAL_RCC_GPIOB_CLK_ENABLE();
    __HAL_RCC_GPIOE_CLK_ENABLE();
    __HAL_RCC_GPIOF_CLK_ENABLE();
    __HAL_RCC_GPIOG_CLK_ENABLE();
    __HAL_RCC_GPIOD_CLK_ENABLE();
    __HAL_RCC_GPIOC_CLK_ENABLE();
    

	// 输入初始化 PA0-PA7
	GPIO_InitStruct.Pin = GPIO_PIN_0 | GPIO_PIN_1 | GPIO_PIN_2 | 
                          GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6| GPIO_PIN_7;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_PULLUP;
	HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    // 输出初始化  PE7-PE9
	GPIO_InitStruct.Pin = GPIO_PIN_7 | GPIO_PIN_8 | GPIO_PIN_9;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_PULLUP;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
	HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);

    // 搅拌电机初始化 PB3-PB5
    GPIO_InitStruct.Pin = GPIO_PIN_3 | GPIO_PIN_4 | GPIO_PIN_5;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    // 搅拌电机初始化 PD3  PD7
    GPIO_InitStruct.Pin = GPIO_PIN_3 | GPIO_PIN_7;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

    // 送粉电机初始化 PB10-PB13
    GPIO_InitStruct.Pin = GPIO_PIN_10 | GPIO_PIN_11 | GPIO_PIN_12 | GPIO_PIN_13;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    // 送粉电机初始化 PE12-PE15
    GPIO_InitStruct.Pin = GPIO_PIN_12 | GPIO_PIN_13| GPIO_PIN_14| GPIO_PIN_15;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);

    // 循环泵初始化 PE3-PE6 PC14
    GPIO_InitStruct.Pin = GPIO_PIN_3 | GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);
		
    GPIO_InitStruct.Pin = GPIO_PIN_14;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);		
		
		
    
    /* 初始化时关闭所有水阀、搅拌电机、送粉电机、循环泵和UV灯 */
    all_waters_off();
    all_mixers_off();
    all_powders_stop();
    all_cpumps_off();

}

/**
 * @brief 初始化指定水阀
 * @param water_num: 水阀编号 (1-8)
 */
void water_init(uint8_t water_num)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    
    switch(water_num)
    {
        case 1:
            VALVE1_GPIO_CLK_ENABLE();
            GPIO_InitStruct.Pin = VALVE1_GPIO_PIN;
            HAL_GPIO_Init(VALVE1_GPIO_PORT, &GPIO_InitStruct);
            VALVE1_OFF();
            break;
        case 2:
            VALVE2_GPIO_CLK_ENABLE();
            GPIO_InitStruct.Pin = VALVE2_GPIO_PIN;
            HAL_GPIO_Init(VALVE2_GPIO_PORT, &GPIO_InitStruct);
            VALVE2_OFF();
            break;
        case 3:
            VALVE3_GPIO_CLK_ENABLE();
            GPIO_InitStruct.Pin = VALVE3_GPIO_PIN;
            HAL_GPIO_Init(VALVE3_GPIO_PORT, &GPIO_InitStruct);
            VALVE3_OFF();
            break;
        case 4:
            VALVE4_GPIO_CLK_ENABLE();
            GPIO_InitStruct.Pin = VALVE4_GPIO_PIN;
            HAL_GPIO_Init(VALVE4_GPIO_PORT, &GPIO_InitStruct);
            VALVE4_OFF();
            break;
        case 5:
            VALVE5_GPIO_CLK_ENABLE();
            GPIO_InitStruct.Pin = VALVE5_GPIO_PIN;
            HAL_GPIO_Init(VALVE5_GPIO_PORT, &GPIO_InitStruct);
            VALVE5_OFF();
            break;
        case 6:
            VALVE6_GPIO_CLK_ENABLE();
            GPIO_InitStruct.Pin = VALVE6_GPIO_PIN;
            HAL_GPIO_Init(VALVE6_GPIO_PORT, &GPIO_InitStruct);
            VALVE6_OFF();
            break;
        case 7:
            VALVE7_GPIO_CLK_ENABLE();
            GPIO_InitStruct.Pin = VALVE7_GPIO_PIN;
            HAL_GPIO_Init(VALVE7_GPIO_PORT, &GPIO_InitStruct);
            VALVE7_OFF();
            break;
        case 8:
            VALVE8_GPIO_CLK_ENABLE();
            GPIO_InitStruct.Pin = VALVE8_GPIO_PIN;
            HAL_GPIO_Init(VALVE8_GPIO_PORT, &GPIO_InitStruct);
            VALVE8_OFF();
            break;
        case 9:
            VALVE9_GPIO_CLK_ENABLE();
            GPIO_InitStruct.Pin = VALVE9_GPIO_PIN;
            HAL_GPIO_Init(VALVE9_GPIO_PORT, &GPIO_InitStruct);
            VALVE9_OFF();
            break;
        case 10:
            VALVE10_GPIO_CLK_ENABLE();
            GPIO_InitStruct.Pin = VALVE10_GPIO_PIN;
            HAL_GPIO_Init(VALVE10_GPIO_PORT, &GPIO_InitStruct);
            VALVE10_OFF();
            break;
//        case 11:    
//            VALVE11_GPIO_CLK_ENABLE();
//            GPIO_InitStruct.Pin = VALVE11_GPIO_PIN;
//            HAL_GPIO_Init(VALVE11_GPIO_PORT, &GPIO_InitStruct);
//            VALVE11_OFF();
//            break;
//        case 12:
//            VALVE12_GPIO_CLK_ENABLE();
//            GPIO_InitStruct.Pin = VALVE12_GPIO_PIN;
//            HAL_GPIO_Init(VALVE12_GPIO_PORT, &GPIO_InitStruct);
//            VALVE12_OFF();
//            break;
        default:
            break;
    }
}

/**
 * @brief 打开指定水阀
 * @param water_num: 水阀编号 (0-11, 对应水阀1-12)
 */
void water_on(uint8_t water_num)
{
    switch(water_num)
    {
        case 0: VALVE1_ON(); break;
        case 1:
				case 2:
				case 3:
				case 4:
				case 5:
				case 6:
				case 7:
					VALVE2_ON(); break;
//				case 2: VALVE3_ON(); break;
//        case 3: VALVE4_ON(); break;
//        case 4: VALVE5_ON(); break;
//        case 5: VALVE6_ON(); break;
//        case 6: VALVE7_ON(); break;
//				case 7: VALVE8_ON(); break;
        default: break;
    }
}
//按键1 水阀1 按键2水阀2 按键3水阀4 按键4水阀6 按键5水阀8 按键水阀10 按键7水阀11
/**
 * @brief 关闭指定水阀
 * @param water_num: 水阀编号 (0-11, 对应水阀1-12)
 */
void water_off(uint8_t water_num)
{
    switch(water_num)
    {
        case 0: VALVE1_OFF(); break;
        case 1: 
				case 2:
				case 3:
				case 4:
				case 5:
				case 6:
				case 7:
				VALVE2_OFF(); break;
//        case 2: VALVE3_OFF(); break;
//        case 3: VALVE4_OFF(); break;
//        case 4: VALVE5_OFF(); break;
//        case 5: VALVE6_OFF(); break;
//				case 6: VALVE7_OFF(); break;
//        case 7: VALVE8_OFF(); break;

        default: break;
    }
}

/**
 * @brief 切换指定水阀状态
 * @param water_num: 水阀编号 (0-11, 对应水阀1-12)
 */
void water_toggle(uint8_t water_num)
{
    switch(water_num)
    {
        case 0: VALVE1_TOGGLE(); break;
        case 1: VALVE2_TOGGLE(); break;
        case 2: VALVE3_TOGGLE(); break;
        case 3: VALVE4_TOGGLE(); break;
        case 4: VALVE5_TOGGLE(); break;
        case 5: VALVE6_TOGGLE(); break;
				case 6: VALVE7_TOGGLE(); break;
        case 7: VALVE8_TOGGLE(); break;
//        case 6: VALVE11_TOGGLE(); break;
        // case 7: VALVE8_TOGGLE(); break;
        default: break;
    }
}

/**
 * @brief 获取指定水阀状态
 * @param water_num: 水阀编号 (0-11, 对应水阀1-12)
 * @return: 水阀状态 (0:关闭, 1:打开)
 */
uint8_t water_get_state(uint8_t water_num)
{
    switch(water_num)
    {
        case 0: return VALVE1_STATE();
        case 1: return VALVE2_STATE();
        case 2: return VALVE3_STATE();
        case 3: return VALVE4_STATE();
        case 4: return VALVE5_STATE();
        case 5: return VALVE6_STATE();
				case 6: return VALVE7_STATE();
        case 7: return VALVE8_STATE();
//        case 6: return VALVE11_STATE();
        // case 7: return VALVE8_STATE();
        default: return 0;
    }
}

/**
 * @brief 关闭所有水阀
 */
void all_waters_off(void)
{
    VALVE1_OFF();
    VALVE2_OFF();
    VALVE3_OFF();
    VALVE4_OFF();
    VALVE5_OFF();
    VALVE6_OFF();
    VALVE7_OFF();
    VALVE8_OFF();
//    VALVE12_OFF();
}

/**
 * @brief 打开所有水阀
 */
void all_waters_on(void)
{
    VALVE1_ON();
    VALVE2_ON();
    VALVE3_ON();
    VALVE4_ON();
    VALVE5_ON();
    VALVE6_ON();
    VALVE7_ON();
    VALVE8_ON();
//    VALVE12_ON();
}

/**
 * @brief 初始化指定搅拌电机
 * @param mixer_num: 搅拌电机编号 (1-6)
 */
void mixer_init(uint8_t mixer_num)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    
    switch(mixer_num)
    {
        case 1:
            MOTOR1_GPIO_CLK_ENABLE();
            GPIO_InitStruct.Pin = MOTOR1_GPIO_PIN;
            HAL_GPIO_Init(MOTOR1_GPIO_PORT, &GPIO_InitStruct);
            MOTOR1_OFF();
            break;
        case 2:
            MOTOR2_GPIO_CLK_ENABLE();
            GPIO_InitStruct.Pin = MOTOR2_GPIO_PIN;
            HAL_GPIO_Init(MOTOR2_GPIO_PORT, &GPIO_InitStruct);
            MOTOR2_OFF();
            break;
        case 3:
            MOTOR3_GPIO_CLK_ENABLE();
            GPIO_InitStruct.Pin = MOTOR3_GPIO_PIN;
            HAL_GPIO_Init(MOTOR3_GPIO_PORT, &GPIO_InitStruct);
            MOTOR3_OFF();
            break;
        case 4:
            MOTOR4_GPIO_CLK_ENABLE();
            GPIO_InitStruct.Pin = MOTOR4_GPIO_PIN;
            HAL_GPIO_Init(MOTOR4_GPIO_PORT, &GPIO_InitStruct);
            MOTOR4_OFF();
            break;
        case 5:
            MOTOR5_GPIO_CLK_ENABLE();
            GPIO_InitStruct.Pin = MOTOR5_GPIO_PIN;
            HAL_GPIO_Init(MOTOR5_GPIO_PORT, &GPIO_InitStruct);
            MOTOR5_OFF();
            break;
//        case 6:
//            MOTOR6_GPIO_CLK_ENABLE();
//            GPIO_InitStruct.Pin = MOTOR6_GPIO_PIN;
//            HAL_GPIO_Init(MOTOR6_GPIO_PORT, &GPIO_InitStruct);
//            MOTOR6_OFF();
//            break;
        default:
            break;
    }
}

/**
 * @brief 打开指定搅拌电机
 * @param mixer_num: 搅拌电机编号 (1-6)
 */
void mixer_on1(uint8_t mixer_num)
{
    switch(mixer_num)
    {
        case 1: case 2: mixer_pwm_set_speed(1, speed_mixdelay[1]*10);break;
        case 3: case 4: mixer_pwm_set_speed(2, speed_mixdelay[3]*10);break;
        case 5: case 6: mixer_pwm_set_speed(3, speed_mixdelay[5]*10);break;
        case 7: case 8: mixer_pwm_set_speed(4, speed_mixdelay[7]*10);break;
        default: break;
    }
}

/**
 * @brief 关闭指定搅拌电机
 * @param mixer_num: 搅拌电机编号 (1-6)
 */
void mixer_off1(uint8_t mixer_num)
{

    switch(mixer_num)
    {
       case 1: case 2: {mixer_pwm_set_speed(1, 0);MOTOR1_OFF();}break;
       case 3: case 4: {mixer_pwm_set_speed(2, 0);MOTOR2_OFF();}break;
       case 5: case 6: {mixer_pwm_set_speed(3, 0);MOTOR3_OFF();}break;
       case 7: case 8: {mixer_pwm_set_speed(4, 0);MOTOR4_OFF();}break;
       default: break;
    }
}



/**
 * @brief 打开指定搅拌电机
 * @param mixer_num: 搅拌电机编号 (1-6)
 */
void mixer_on(uint8_t mixer_num)
{
    switch(mixer_num)
    {
      case 1: case 2: MOTOR1_ON(); break;
      case 3: case 4: MOTOR2_ON(); break;
      case 5: case 6: MOTOR3_ON(); break;
      case 7: case 8: MOTOR4_ON(); break;
      default: break;
    }
}

/**
 * @brief 关闭指定搅拌电机
 * @param mixer_num: 搅拌电机编号 (1-6)
 */
void mixer_off(uint8_t mixer_num)
{
    switch(mixer_num)
    {
       case 1: case 2: MOTOR1_OFF(); break;
       case 3: case 4: MOTOR2_OFF(); break;
       case 5: case 6: MOTOR3_OFF(); break;
       case 7: case 8: MOTOR4_OFF(); break;
       default: break;
    }
}
/**
 * @brief 切换指定搅拌电机状态
 * @param mixer_num: 搅拌电机编号 (1-6)
 */
void mixer_toggle(uint8_t mixer_num)
{
    switch(mixer_num)
    {
        case 1: case 2: MOTOR1_TOGGLE(); break;
        case 3: case 4: MOTOR2_TOGGLE(); break;
        case 5: case 6: MOTOR3_TOGGLE(); break;
        case 7: case 8: MOTOR4_TOGGLE(); break;
        default: break;
    }
}

/**
 * @brief 获取指定搅拌电机状态
 * @param mixer_num: 搅拌电机编号 (1-6)
 * @return: 搅拌电机状态 (0:关闭, 1:打开)
 */
uint8_t mixer_get_state(uint8_t mixer_num)
{
    switch(mixer_num)
    {
        case 1: case 2: return MOTOR1_STATE();
        case 3: case 4: return MOTOR2_STATE();
        case 5: case 6: return MOTOR3_STATE();
        case 7: case 8: return MOTOR4_STATE();
        default: return 0;
    }
}

/**
 * @brief 关闭所有搅拌电机
 */
void all_mixers_off(void)
{
    MOTOR1_OFF();
    MOTOR2_OFF();
    MOTOR3_OFF();
    MOTOR4_OFF();
    MOTOR5_OFF();
//    MOTOR6_OFF();
}

/**
 * @brief 打开所有搅拌电机
 */
void all_mixers_on(void)
{
    MOTOR1_ON();
    MOTOR2_ON();
    MOTOR3_ON();
    MOTOR4_ON();
    MOTOR5_ON();
//    MOTOR6_ON();
}

/**
 * @brief 初始化指定送粉电机
 * @param powder_num: 送粉电机编号 (1-6)
 */
void powder_init(uint8_t powder_num)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    
    switch(powder_num)
    {
        case 1:
            POWDER1_GPIO_CLK_ENABLE();
            GPIO_InitStruct.Pin = POWDER1_FWD_GPIO_PIN | POWDER1_BWD_GPIO_PIN;
            HAL_GPIO_Init(POWDER1_FWD_GPIO_PORT, &GPIO_InitStruct);
            POWDER1_STOP();
            break;
        case 2:
            POWDER2_GPIO_CLK_ENABLE();
            GPIO_InitStruct.Pin = POWDER2_FWD_GPIO_PIN | POWDER2_BWD_GPIO_PIN;
            HAL_GPIO_Init(POWDER2_FWD_GPIO_PORT, &GPIO_InitStruct);
            POWDER2_STOP();
            break;
        case 3:
            POWDER3_GPIO_CLK_ENABLE();
            GPIO_InitStruct.Pin = POWDER3_FWD_GPIO_PIN | POWDER3_BWD_GPIO_PIN;
            HAL_GPIO_Init(POWDER3_FWD_GPIO_PORT, &GPIO_InitStruct);
            POWDER3_STOP();
            break;
        case 4:
            POWDER4_GPIO_CLK_ENABLE();
            GPIO_InitStruct.Pin = POWDER4_FWD_GPIO_PIN | POWDER4_BWD_GPIO_PIN;
            HAL_GPIO_Init(POWDER4_FWD_GPIO_PORT, &GPIO_InitStruct);
            POWDER4_STOP();
            break;
//        case 5:
//            POWDER5_GPIO_CLK_ENABLE();
//            GPIO_InitStruct.Pin = POWDER5_FWD_GPIO_PIN | POWDER5_BWD_GPIO_PIN;
//            HAL_GPIO_Init(POWDER5_FWD_GPIO_PORT, &GPIO_InitStruct);
//            POWDER5_STOP();
//            break;
//        case 6:
//            POWDER6_GPIO_CLK_ENABLE();
//            GPIO_InitStruct.Pin = POWDER6_FWD_GPIO_PIN | POWDER6_BWD_GPIO_PIN;
//            HAL_GPIO_Init(POWDER6_FWD_GPIO_PORT, &GPIO_InitStruct);
//            POWDER6_STOP();
//            break;
        default:
            break;
    }
}

/**
 * @brief 送粉电机正转
 * @param powder_num: 送粉电机编号 (1-6)
 */
void powder_forward(uint8_t powder_num)
{  

    switch(powder_num)
    {
				case 1:
					HEATER(1);
					break;
        case 2: 
						POWDER1_BWD_OFF();
            POWDER1_FWD_ON();
            break;
        case 3:
            powder_pwm_set_speed(2,100);
            break;
        case 4:
						powder_pwm_set_speed(3,100);
            break;
        case 5:
            powder_pwm_set_speed(4,100);
            break;
//        case 6:
//            powder_pwm_set_speed(5,100);
//            break;
        // case 6:
        //     POWDER6_BWD_OFF();
        //     POWDER6_FWD_ON();
        //     break;
        default:
            break;
    }
}
void powder_forward1(uint8_t powder_num)
{  

    switch(powder_num)
    {
        case 1:
						POWDER1_BWD_OFF();
            POWDER1_FWD_ON();
            break;
        case 2:
						POWDER2_BWD_OFF();
            POWDER2_FWD_ON();
            break;
        case 3:
						POWDER3_BWD_OFF();
            POWDER3_FWD_ON();
            break;
        case 4:
						POWDER4_BWD_OFF();
            POWDER4_FWD_ON();
            break;
//        case 6:
//						POWDER5_BWD_OFF();
//            POWDER5_FWD_ON();
//            break;
        // case 6:
        //     POWDER6_BWD_OFF();
        //     POWDER6_FWD_ON();
        //     break;
        default:
            break;
    }
}
/**
 * @brief 送粉电机反转
 * @param powder_num: 送粉电机编号 (1-6)
 */
void powder_backward(uint8_t powder_num)
{
    switch(powder_num)
    {
					 case 1:
						 HEATER(0);
					 break;
           case 2: 
            POWDER1_FWD_OFF();  // 先关闭正转
            POWDER1_BWD_ON();   // 再开启反转
            break;
					case 3:
            POWDER2_FWD_OFF();
            POWDER2_BWD_ON();	
            break;
					case 4:
            POWDER3_FWD_OFF();
            POWDER3_BWD_ON();
						break;
					case 5:
            POWDER4_FWD_OFF();
            POWDER4_BWD_ON();
            break;
//        case 6:
//            POWDER5_FWD_OFF();
//            POWDER5_BWD_ON();
//            break;
        // case 6:
        //     POWDER6_FWD_OFF();
        //     POWDER6_BWD_ON();
        //     break;
        default:
            break;
    }
}

/**
 * @brief 送粉电机停止
 * @param powder_num: 送粉电机编号 (1-6)
 */
void powder_stop(uint8_t powder_num)
{
    switch(powder_num)
    {			
			case 1:HEATER(0);break;
        case 2: POWDER1_STOP(); break;
        case 3:
            // 对于PWM控制的电机，需要清除PWM参数
            powder_pwm_set_speed(2, 0);
						POWDER2_FWD_OFF();
						POWDER2_BWD_OFF(); 
            break;
        case 4:
            powder_pwm_set_speed(3, 0);
						POWDER3_FWD_OFF();
						POWDER3_BWD_OFF();
            break;
        case 5:
            powder_pwm_set_speed(4, 0);
						POWDER4_FWD_OFF();
						POWDER4_BWD_OFF();
            break;
        // case 6: POWDER6_STOP(); break;
        default: break;
    }
}
void powder_stop1(uint8_t powder_num)
{
    switch(powder_num)
    {
        case 1:case 2: POWDER1_STOP(); break;
        case 3:  case 4:
          
						POWDER2_FWD_OFF();
						POWDER2_BWD_OFF(); 
            break;
        case 5:  case 6:
            
						POWDER3_FWD_OFF();
						POWDER3_BWD_OFF();
            break;
        case 7:  case 8:
       
						POWDER4_FWD_OFF();
						POWDER4_BWD_OFF();
            break;
//				 case 6: 
//					
//						POWDER5_FWD_OFF();
//						POWDER5_BWD_OFF();					 break;
        // case 6: POWDER6_STOP(); break;
        default: break;
    }
}
/**
 * @brief 获取指定送粉电机状态
 * @param powder_num: 送粉电机编号 (1-6)
 * @return: 送粉电机状态 (0:停止, 1:正转, 2:反转)
 */
uint8_t powder_get_state(uint8_t powder_num)
{
    uint8_t fwd_state, rev_state;
    
    switch(powder_num)
    {
        case 1: 
            fwd_state = HAL_GPIO_ReadPin(POWDER1_FWD_GPIO_PORT, POWDER1_FWD_GPIO_PIN);
            rev_state = HAL_GPIO_ReadPin(POWDER1_BWD_GPIO_PORT, POWDER1_BWD_GPIO_PIN);
            break;
        case 2:
            fwd_state = HAL_GPIO_ReadPin(POWDER2_FWD_GPIO_PORT, POWDER2_FWD_GPIO_PIN);
            rev_state = HAL_GPIO_ReadPin(POWDER2_BWD_GPIO_PORT, POWDER2_BWD_GPIO_PIN);
            break;
        case 3:
            fwd_state = HAL_GPIO_ReadPin(POWDER3_FWD_GPIO_PORT, POWDER3_FWD_GPIO_PIN);
            rev_state = HAL_GPIO_ReadPin(POWDER3_BWD_GPIO_PORT, POWDER3_BWD_GPIO_PIN);
            break;
        case 4:
            fwd_state = HAL_GPIO_ReadPin(POWDER4_FWD_GPIO_PORT, POWDER4_FWD_GPIO_PIN);
            rev_state = HAL_GPIO_ReadPin(POWDER4_BWD_GPIO_PORT, POWDER4_BWD_GPIO_PIN);
            break;
//        case 6:
//            fwd_state = HAL_GPIO_ReadPin(POWDER5_FWD_GPIO_PORT, POWDER5_FWD_GPIO_PIN);
//            rev_state = HAL_GPIO_ReadPin(POWDER5_BWD_GPIO_PORT, POWDER5_BWD_GPIO_PIN);
//            break;
        // case 6:
        //     fwd_state = HAL_GPIO_ReadPin(POWDER6_FWD_GPIO_PORT, POWDER6_FWD_GPIO_PIN);
        //     rev_state = HAL_GPIO_ReadPin(POWDER6_BWD_GPIO_PORT, POWDER6_BWD_GPIO_PIN);
        //     break;
        default:
            return 0;
    }
    
    if (fwd_state == GPIO_PIN_SET && rev_state == GPIO_PIN_RESET)
        return 1;  // 正转
    else if (fwd_state == GPIO_PIN_RESET && rev_state == GPIO_PIN_SET)
        return 2;  // 反转
    else
        return 0;  // 停止
}

/**
 * @brief 停止所有送粉电机
 */
void all_powders_stop(void)
{
    POWDER1_STOP();
    POWDER2_STOP();
    POWDER3_STOP();
    POWDER4_STOP();
//    POWDER5_STOP();
//    POWDER6_STOP();
}

/**
 * @brief 关闭所有循环泵
 */
void all_cpumps_off(void)
{
    CPUMP1_OFF();
    CPUMP2_OFF();
    CPUMP3_OFF();
    CPUMP4_OFF();
    CPUMP5_OFF();
    CPUMP6_OFF();
//		CPUMP7_OFF();
}

/**
 * @brief 打开所有循环泵
 */
void all_cpumps_on(void)
{
    CPUMP1_ON();
    CPUMP2_ON();
    CPUMP3_ON();
    CPUMP4_ON();
    CPUMP5_ON();
    CPUMP6_ON();
//		CPUMP7_ON();
}

/**
 * @brief 切换指定循环泵状态
 * @param cpump_num: 循环泵编号 (1-6)
 */
void cpump_toggle(uint8_t cpump_num)
{
    switch(cpump_num)
    {
        case 1: CPUMP1_TOGGLE(); break;
        case 2: CPUMP2_TOGGLE(); break;
        case 3: CPUMP3_TOGGLE(); break;
        case 4: CPUMP4_TOGGLE(); break;
        case 5: CPUMP5_TOGGLE(); break;
        case 6: CPUMP6_TOGGLE(); break;
        default: break;
    }
}

/**
 * @brief 获取指定循环泵状态
 * @param cpump_num: 循环泵编号 (1-6)
 * @return: 循环泵状态 (0:关闭, 1:打开)
 */
uint8_t cpump_get_state(uint8_t cpump_num)
{
    switch(cpump_num)
    {
        case 1: return CPUMP1_STATE();
        case 2: return CPUMP2_STATE();
        case 3: return CPUMP3_STATE();
        case 4: return CPUMP4_STATE();
        case 5: return CPUMP5_STATE();
        case 6: return CPUMP6_STATE();
        default: return 0;
    }
}

/**
 * @brief 初始化指定循环泵
 * @param cpump_num: 循环泵编号 (1-6)
 */
void cpump_init(uint8_t cpump_num)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    
    switch(cpump_num)
    {
        case 1:
            CPUMP1_GPIO_CLK_ENABLE();
            GPIO_InitStruct.Pin = CPUMP1_GPIO_PIN;
            HAL_GPIO_Init(CPUMP1_GPIO_PORT, &GPIO_InitStruct);
            CPUMP1_OFF();
            break;
        case 2:
            CPUMP2_GPIO_CLK_ENABLE();
            GPIO_InitStruct.Pin = CPUMP2_GPIO_PIN;
            HAL_GPIO_Init(CPUMP2_GPIO_PORT, &GPIO_InitStruct);
            CPUMP2_OFF();
            break;
        case 3:
            CPUMP3_GPIO_CLK_ENABLE();
            GPIO_InitStruct.Pin = CPUMP3_GPIO_PIN;
            HAL_GPIO_Init(CPUMP3_GPIO_PORT, &GPIO_InitStruct);
            CPUMP3_OFF();
            break;
        case 4:
            CPUMP4_GPIO_CLK_ENABLE();
            GPIO_InitStruct.Pin = CPUMP4_GPIO_PIN;
            HAL_GPIO_Init(CPUMP4_GPIO_PORT, &GPIO_InitStruct);
            CPUMP4_OFF();
            break;
        case 5:
            CPUMP5_GPIO_CLK_ENABLE();
            GPIO_InitStruct.Pin = CPUMP5_GPIO_PIN;
            HAL_GPIO_Init(CPUMP5_GPIO_PORT, &GPIO_InitStruct);
            CPUMP5_OFF();
            break;
        case 6:
            CPUMP6_GPIO_CLK_ENABLE();
            GPIO_InitStruct.Pin = CPUMP6_GPIO_PIN;
            HAL_GPIO_Init(CPUMP6_GPIO_PORT, &GPIO_InitStruct);
            CPUMP6_OFF();
            break;
        default:
            break;
    }
}

/**
 * @brief 打开指定循环泵
 * @param cpump_num: 循环泵编号 (1-6)
 */
void cpump_on(uint8_t cpump_num)
{
    switch(cpump_num)
    {
        case 1: 
        case 2: 
				case 3:
				case 4:
				case 5:
				case 6:					
						CPUMP2_ON(); break;
//        case 3: CPUMP3_ON(); break;
//        case 4: CPUMP4_ON(); break;
//        case 5: CPUMP5_ON(); break;
//        case 6: CPUMP6_ON(); break;
//		case 7: CPUMP7_ON(); break;
        default: break;
    }
}

/**
 * @brief 关闭指定循环泵
 * @param cpump_num: 循环泵编号 (1-6)
 */
void cpump_off(uint8_t cpump_num)
{
    switch(cpump_num)
    {
        case 1: 
        case 2:
				case 3:
				case 4:
				case 5:
				case 6:
				CPUMP2_OFF(); break;
//        case 3: CPUMP3_OFF(); break;
//        case 4: CPUMP4_OFF(); break;
//        case 5: CPUMP5_OFF(); break;
//        case 6: CPUMP6_OFF(); break;
//		case 7: CPUMP7_OFF(); break;
        default: break;
    }
}

/******************************************************************************************/
/* UV灯控制函数实现 */
/******************************************************************************************/

/**
 * @brief 初始化指定UV灯
 * @param uv_num: UV灯编号 (1-6)
 */
void uv_init(uint8_t uv_num)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    
    switch(uv_num)
    {
        case 1:
            UV1_GPIO_CLK_ENABLE();
            GPIO_InitStruct.Pin = UV1_CONTROL_GPIO_PIN;
            HAL_GPIO_Init(UV1_CONTROL_GPIO_PORT, &GPIO_InitStruct);
            GPIO_InitStruct.Pin = UV1_DETECT_GPIO_PIN;
            GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
            HAL_GPIO_Init(UV1_DETECT_GPIO_PORT, &GPIO_InitStruct);
            UV1_OFF();
            break;
        case 2:
            UV2_GPIO_CLK_ENABLE();
            GPIO_InitStruct.Pin = UV2_CONTROL_GPIO_PIN;
            HAL_GPIO_Init(UV2_CONTROL_GPIO_PORT, &GPIO_InitStruct);
            GPIO_InitStruct.Pin = UV2_DETECT_GPIO_PIN;
            GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
            HAL_GPIO_Init(UV2_DETECT_GPIO_PORT, &GPIO_InitStruct);
            UV2_OFF();
            break;
        case 3:
            UV3_GPIO_CLK_ENABLE();
            GPIO_InitStruct.Pin = UV3_CONTROL_GPIO_PIN;
            HAL_GPIO_Init(UV3_CONTROL_GPIO_PORT, &GPIO_InitStruct);
            GPIO_InitStruct.Pin = UV3_DETECT_GPIO_PIN;
            GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
            HAL_GPIO_Init(UV3_DETECT_GPIO_PORT, &GPIO_InitStruct);
            UV3_OFF();
            break;
        case 4:
            UV4_GPIO_CLK_ENABLE();
            GPIO_InitStruct.Pin = UV4_CONTROL_GPIO_PIN;
            HAL_GPIO_Init(UV4_CONTROL_GPIO_PORT, &GPIO_InitStruct);
            GPIO_InitStruct.Pin = UV4_DETECT_GPIO_PIN;
            GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
            HAL_GPIO_Init(UV4_DETECT_GPIO_PORT, &GPIO_InitStruct);
            UV4_OFF();
            break;
        case 5:
            UV5_GPIO_CLK_ENABLE();
            GPIO_InitStruct.Pin = UV5_CONTROL_GPIO_PIN;
            HAL_GPIO_Init(UV5_CONTROL_GPIO_PORT, &GPIO_InitStruct);
            GPIO_InitStruct.Pin = UV5_DETECT_GPIO_PIN;
            GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
            HAL_GPIO_Init(UV5_DETECT_GPIO_PORT, &GPIO_InitStruct);
            UV5_OFF();
            break;
        case 6:
            UV6_GPIO_CLK_ENABLE();
            GPIO_InitStruct.Pin = UV6_CONTROL_GPIO_PIN;
            HAL_GPIO_Init(UV6_CONTROL_GPIO_PORT, &GPIO_InitStruct);
            GPIO_InitStruct.Pin = UV6_DETECT_GPIO_PIN;
            GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
            HAL_GPIO_Init(UV6_DETECT_GPIO_PORT, &GPIO_InitStruct);
            UV6_OFF();
            break;
        default:
            break;
    }
}

/**
 * @brief 打开指定UV灯
 * @param uv_num: UV灯编号 (1-6)
 */
void uv_on(uint8_t uv_num)
{
    switch(uv_num)
    {
        case 1: UV1_ON(); break;
        case 2: UV2_ON(); break;
        case 3: UV3_ON(); break;
        case 4: UV4_ON(); break;
        case 5: UV5_ON(); break;
        case 6: UV6_ON(); break;
        default: break;
    }
}

/**
 * @brief 关闭指定UV灯
 * @param uv_num: UV灯编号 (1-6)
 */
void uv_off(uint8_t uv_num)
{
    switch(uv_num)
    {
        case 1: UV1_OFF(); break;
        case 2: UV2_OFF(); break;
        case 3: UV3_OFF(); break;
        case 4: UV4_OFF(); break;
        case 5: UV5_OFF(); break;
        case 6: UV6_OFF(); break;
        default: break;
    }
}

/**
 * @brief 切换指定UV灯状态
 * @param uv_num: UV灯编号 (1-6)
 */
void uv_toggle(uint8_t uv_num)
{
    switch(uv_num)
    {
        case 1: UV1_TOGGLE(); break;
        case 2: UV2_TOGGLE(); break;
        case 3: UV3_TOGGLE(); break;
        case 4: UV4_TOGGLE(); break;
        case 5: UV5_TOGGLE(); break;
        case 6: UV6_TOGGLE(); break;
        default: break;
    }
}

/**
 * @brief 获取指定UV灯状态
 * @param uv_num: UV灯编号 (1-6)
 * @return: UV灯状态 (0:关闭, 1:打开)
 */
uint8_t uv_get_state(uint8_t uv_num)
{
    switch(uv_num)
    {
        case 1: return UV1_STATE();
        case 2: return UV2_STATE();
        case 3: return UV3_STATE();
        case 4: return UV4_STATE();
        case 5: return UV5_STATE();
        case 6: return UV6_STATE();
        default: return 0;
    }
}

/**
 * @brief 获取指定UV灯检测状态
 * @param uv_num: UV灯编号 (1-6)
 * @return: UV灯检测状态 (0:未检测到, 1:检测到)
 */
uint8_t uv_get_detect(uint8_t uv_num)
{
    switch(uv_num)
    {
        case 1: return UV1_DETECT();
        case 2: return UV2_DETECT();
        case 3: return UV3_DETECT();
        case 4: return UV4_DETECT();
        case 5: return UV5_DETECT();
        case 6: return UV6_DETECT();
        default: return 0;
    }
}

/**
 * @brief 关闭所有UV灯
 */
void all_uvs_off(void)
{
    UV1_OFF();
    UV2_OFF();
    UV3_OFF();
    UV4_OFF();
    UV5_OFF();
    UV6_OFF();
}

/**
 * @brief 打开所有UV灯
 */
void all_uvs_on(void)
{
    UV1_ON();
    UV2_ON();
    UV3_ON();
    UV4_ON();
    UV5_ON();
    UV6_ON();
}



