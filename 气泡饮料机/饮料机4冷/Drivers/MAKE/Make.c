#include "device.h"
#include "main.h"
#include "beep.h"
#include "Make.h"
#include "usart.h"
#include "water_level.h"
#include "adc_m.h"
#include "SCREEN_MAKE.h"
#include "wifi.h"
#define MAX_QUEUE_SIZE 4
#define t_1s 1000
#define t_100ms 100
#define t_10ms 10
uint8_t next_delay;
// 循环队列结构
typedef struct {
    uint8_t channels[MAX_QUEUE_SIZE];
    uint8_t front;
    uint8_t rear;
    uint8_t count;
} CommandQueue;

static CommandQueue command_queue = {0};

// 初始化队列
void InitCommandQueue(void) {
    command_queue.front = 0;
    command_queue.rear = 0;
    command_queue.count = 0;
}
extern  uint32_t compressor_timer;
extern int compressor_on;
// 全局变量定义
uint8_t making_flag = 0;      // 制作状态标志，每个bit代表一个通道
uint8_t queue_flag=0;
uint8_t finish_flag = 0;      // 完成标志，每个bit代表一个通道需要回包
uint32_t channel_time[8] = {0}; // 各通道当前计时
uint32_t target_time[8] = {0};  // 各通道目标时间
uint16_t powder_time[12] = {50,50,50,50,50,50,50,50,50,50,50}; // 各通道出粉时间
uint16_t water_time[12] = {70,70,70,70,70,70,70,70,70,70,70,70}; // 各通道出水时间
uint16_t mixdelay[12] = {0}; // 各通道搅拌时间
uint16_t mixdelay_block[12] = {0}; // 各通道搅拌时间
uint16_t washdelay[12] = {0}; // 各通道冲洗时间
extern unsigned char powder_onflag[6];
extern unsigned char allow_cup[12];
MAKE_TYPE make_type[8] = {0};
extern unsigned char Clean_flag ;
uint8_t powder_num=0;
extern uint16_t cool_valve2_state;
extern uint16_t cool_valve1_state;
extern uint16_t last_cool_valve1_state;
extern uint16_t last_cool_valve2_state;
extern uint32_t cool_valve2_time;
extern uint32_t cool_valve1_time;
extern uint8_t fan1,fan2,fan3,fan4,fan5,fan6;
extern uint8_t Cmd_lock;
extern unsigned char compressor_flag;
extern unsigned char powder_interflag[12];
extern uint8_t cold_temp_high;
MIXED_DRINK_CONFIG mixed_drink_config[5] = {0};
uint8_t mixed_drink_active = 0;
uint8_t current_mixed_key = 0;
uint8_t current_mixed_step = 0;
uint32_t mixed_step_start_time = 0;
uint8_t mixed_channel_making = 0;  
    // 恢复该通道的原始时间
uint16_t saved_powder_time[8] = {0};
uint16_t saved_water_time[8] = {0};
// 统计正在制作的通道数
int GetMakingCupCount(void) {
    int count = 0;
    uint16_t temp = making_flag;
    while (temp) {
        count += temp & 0x01;
        temp >>= 1;
    }
    return count;
}

void InitMixedDrinkConfig(void)
{
    // 按键6：先出气泡水，再出果汁2号
    mixed_drink_config[0].step_count = 2;
    mixed_drink_config[0].channels[0] = 0;      // 通道0：气泡水
    mixed_drink_config[0].channels[1] = 1;      // 通道1：果汁2号
    
    // 独立的时间配置
    mixed_drink_config[0].powder_time[0] = 20;  // 混合时的气泡水出粉时间
    mixed_drink_config[0].water_time[0] = 25;   // 混合时的气泡水出水时间
    mixed_drink_config[0].powder_time[1] = 20;  // 混合时的果汁2出粉时间
    mixed_drink_config[0].water_time[1] = 25;   // 混合时的果汁2出水时间
    
    mixed_drink_config[0].step_delay_ms[0] = 200; // 步骤间延迟0.2秒
    
    // 按键7：先出气泡水，再出果汁3号
    mixed_drink_config[1].step_count = 2;
    mixed_drink_config[1].channels[0] = 0;      // 通道0
    mixed_drink_config[1].channels[1] = 2;      // 通道2
    
    mixed_drink_config[1].powder_time[0] = 20;
    mixed_drink_config[1].water_time[0] = 25;
    mixed_drink_config[1].powder_time[1] = 20;
    mixed_drink_config[1].water_time[1] = 25;
    mixed_drink_config[1].step_delay_ms[0] = 200;
    
    // 按键8：先出气泡水，再出果汁4号
    mixed_drink_config[2].step_count = 2;
    mixed_drink_config[2].channels[0] = 0;      // 通道0
    mixed_drink_config[2].channels[1] = 3;      // 通道3
    
    mixed_drink_config[2].powder_time[0] = 20;
    mixed_drink_config[2].water_time[0] = 25;
    mixed_drink_config[2].powder_time[1] = 20;
    mixed_drink_config[2].water_time[1] = 25;
    mixed_drink_config[2].step_delay_ms[0] = 200;
    
    // 按键9：先出气泡水，再出果汁5号
    mixed_drink_config[3].step_count = 2;
    mixed_drink_config[3].channels[0] = 0;      // 通道0
    mixed_drink_config[3].channels[1] = 4;      // 通道4
    
    mixed_drink_config[3].powder_time[0] = 20;
    mixed_drink_config[3].water_time[0] = 25;
    mixed_drink_config[3].powder_time[1] = 20;
    mixed_drink_config[3].water_time[1] = 25;
    mixed_drink_config[3].step_delay_ms[0] = 200;
    
    // 按键10：先出气泡水，再出果汁2号再出3号
    mixed_drink_config[4].step_count = 3;
    mixed_drink_config[4].channels[0] = 0;      // 通道0
    mixed_drink_config[4].channels[1] = 1;      // 通道1
    mixed_drink_config[4].channels[2] = 2;      // 通道2
    
    mixed_drink_config[4].powder_time[0] = 20;  // 气泡水时间更短
    mixed_drink_config[4].water_time[0] = 25;
    mixed_drink_config[4].powder_time[1] = 20;  // 果汁2时间
    mixed_drink_config[4].water_time[1] = 25;
    mixed_drink_config[4].powder_time[2] = 20;  // 果汁3时间
    mixed_drink_config[4].water_time[2] = 25;
    
    mixed_drink_config[4].step_delay_ms[0] = 200; // 气泡水->果汁2延迟
    mixed_drink_config[4].step_delay_ms[1] = 100; // 果汁2->果汁3延迟
}


// 按键板下发数据处理函数
// 参数 key_cmd: 8位bit，每个bit代表对应通道是否被按下（1=本次需要处理）
// 参数 key_target_time: 8路对应的目标时长（单位可自定ms/s）

// 处理按键板发送的通道操作命令
// channel_flag: 8位，每一位为1表示本次需要操作（0号位=1号通道）
void ProcessKeyBoardCommand(uint8_t channel_flag) 
{
//    int working = GetMakingCupCount();    // 当前正在制作的通道数量（最多4）
//    uint8_t start_flag = 0;               // 本轮命令中需要新启动的通道集合

//    if(ScreenMaking==1 && (channel_flag==1||channel_flag==2))
//    {
//        return;
//    }
//	  for (int key_num = 5; key_num < 10; key_num++) {
//        if (channel_flag & (1 << key_num)) {
//            // 处理混合出饮按键
//            if (mixed_drink_active && current_mixed_key == key_num) {
//                // 已在制作中，停止整个混合出饮
//                StopMixedDrink();
//                return;
//            } else {
//                // 启动新的混合出饮
//                StartMixedDrink(key_num);
//                return; // 混合出饮独立处理，直接返回
//            }
//        }
//    }
    // 逐一检查每个通道，判断“即按即停”或“新制作请求”
    for (int i = 0; i < 5; i++) {
        if (channel_flag & (1 << i)) {    // 判断本次命令是否包含此通道
            if (making_flag & (1 << i)) {
                // === 即按即停 ===
                // 该通道已在制作中，收到命令则立即停止
                making_flag &= ~(1 << i);     // 将此通道标记为空闲
                channel_time[i] = 0;          // 计时器清零
								water_off(i);                 // <<<<<< 增加此行：关闭水阀/LED
							if(powder_onflag[i]&&powder_time[i]!=0)
							{
									powder_back(i+1);//送分电机反转
							}else{
								powder_stop(i+1);
							}
							
								mixer_off(i+1);
								cpump_off(1);
								cpump_off(2);
								cpump_off(3);
								cpump_off(4);
								uv_control_off(i);
								powder_num=i;
//                finish_flag |= (1 << i);      // 标记该通道刚刚结束，准备回包
                Make_Keyboard_Send();
                beep_once();
                finish_flag = 0;              // 回包后清零
								RemoveFromQueue(i);
                // 停止后，启动下一个命令
                StartNextCommand();
            } else {
                // === 新制作请求 ===
//                if (Make_allow(i)&&cup_allow(i)){
//                    // 当前并发数未满，允许启动制作
//                    making_flag |= (1 << i);  // 标记该通道为制作中
//                    channel_time[i] = 0;      // 正向计时归零
//                    start_flag |= (1 << i);   // 记录为本轮要新启动的通道
//                    working++;                // 本轮已新启动一个通道
//                }
//                // 并发已满(>=4)，忽略多余请求，不处理
							
					 if (Make_allow(i) && cup_allow(i)) {
                    // 如果队列为空且没有正在制作的通道，则直接开始
                    if (making_flag == 0) {
                         making_flag = (1 << i);
                        channel_time[i] = 0;
                        MakeCupProcess(i);
                    } 
										//有通道在制作
									else if(making_flag!=0)
										{
                        // 否则加入队列
                        if (!IsInQueue(i)) {
                            EnqueueCommand(i);
													 Make_Keyboard_Send();
                        }
        }
        // channel_flag对应位为0，表示该通道本轮不操作，继续保持原状态
    }
//					 else{
//						 making_flag=0;
//						 queue_flag=0;
//						 Make_Keyboard_Send();
//					 }
    // 启动新通道
    // for (int i = 0; i < 8; i++) {
    //     if (start_flag & (1 << i)) {
    //         MakeCupProcess(i); // i就等于你要开的通道号，从0~7分别对应1~8
    //     }
    // }
    // 统一处理所有需要新启动的通道
//    if (start_flag) {
//        // 先回包所有新通道已进入制作（同步UI/按键板等状态）
//        // SendMakingFlag(making_flag);
//        // 然后实际启动每个通道的制作流程
//        for (int i = 0; i < 8; i++) {
//            if (start_flag & (1 << i)) {
//                MakeCupProcess(i);   // 启动i号通道的制作流程
//            }
//        }
//    }


	}
	}
				
}
}
void ProcessKeyBoardCommand1(uint8_t channel_flag1) 
{
    // 只处理按键6-10（混合饮品按键）
    // 按键编号对应：6->bit0, 7->bit1, 8->bit2, 9->bit3, 10->bit4
    for (int key_num = 6; key_num <= 10; key_num++) {
        int bit_pos = key_num - 6; // 转换为0-4的位位置
        
        if (channel_flag1 & (1 << bit_pos)) {    // 判断本次命令是否包含此混合按键
            // 找到被按下的混合饮品按键编号（6-10）
            uint8_t mixed_key = key_num;
            
            // 检查并发限制
            int working = GetMakingCupCount();
            
            // 如果这个混合饮品已经在制作中，且当前有通道正在制作
            if (mixed_drink_active && current_mixed_key == mixed_key) {
                if (making_flag & (1 << mixed_channel_making)) {
                    // === 即按即停 ===
                    StopMixedDrink();
                    return; // 停止后直接返回
                } else {
                    // 混合出饮已经完成或未开始，重新启动
                    StopMixedDrink(); // 先清理状态
                }
            }
            
            // === 新混合饮品制作请求 ===
            if (working >= 4) {
                // 并发已满
                return;
            }
            
            // 获取对应的配置
            int config_index = mixed_key - 6; // 转换为配置数组索引(0-4)
            
            // 检查第一步的通道是否可用
            uint8_t first_channel = mixed_drink_config[config_index].channels[0];
            if (!Make_allow(first_channel) || !cup_allow(first_channel)) {
                return;
            }
            
            // 启动新的混合出饮
            StartMixedDrink(mixed_key);
            return; // 混合出饮独立处理，直接返回
        }
    }
}


// 开始执行队列中的下一个命令
void StartNextCommand(void) 
{
		
    // 如果已经有通道在制作，则返回
    if (making_flag != 0) {
        return;
    }
    
    // 从队列中取出下一个通道
    uint8_t next_channel = DequeueCommand();
    if (next_channel == 0xFF) {
//				Make_Keyboard_Send();
        return; // 队列为空
    }
    
    // 检查通道条件
    if (Make_allow(next_channel) && cup_allow(next_channel)) {
        making_flag = (1 << next_channel); // 只设置当前通道
        channel_time[next_channel] = 0;
        MakeCupProcess(next_channel);
				//Make_Keyboard_Send();
//        beep_once(); // 提示开始制作
    } 
		else {
        // 条件不满足，尝试下一个
        making_flag=0;
				queue_flag=0;
				Make_Keyboard_Send();
    }
}

// 在Make.c的初始化部分添加队列初始化
// 在合适的初始化函数中调用：
// InitCommandQueue();

// 在制作完成时调用此函数，开始下一个制作
// 在Int_Water、Int_Powder、Same_Water_Powder函数中，制作完成的部分添加：
void CompleteCupProcess(uint8_t channel) 
{
    water_off(channel);
    mixer_off(channel+1);

      // 如果是混合出饮的当前步骤，清除标志但不恢复队列
    if (mixed_drink_active && channel == mixed_channel_making) {
        channel_time[channel] = 0;
        making_flag &= ~(1 << channel);
        if (saved_powder_time[channel] != 0) {
            powder_time[channel] = saved_powder_time[channel];
            water_time[channel] = saved_water_time[channel];
            saved_powder_time[channel] = 0;
            saved_water_time[channel] = 0;
        }
    } else {
    channel_time[channel] = 0;
    making_flag &= ~(1 << channel);
    finish_flag |= (1 << channel);
    Make_Keyboard_Send();
    Screen_Make_Test_Stop();
    beep_once();
    next_delay=200;
    // 制作完成后，开始队列中的下一个命令
		}
}

//void MakeCupProcess(uint8_t channel) 
//{

//    // 计时归零，变量已在上层清理，这里可冗余
//    channel_time[channel] = 0;
//    if (powder_time[channel] > water_time[channel])
//    {
//        make_type[channel] = Make_Int_Water;
//        Make_Keyboard_Send();
//    }
//    else if (powder_time[channel] < water_time[channel])
//    {
//        make_type[channel] = Make_Int_Powder;
//        Make_Keyboard_Send();
//    }
//    else if (powder_time[channel] == water_time[channel])
//    {
//        make_type[channel] = Make_Same_Water_Powder;
//        Make_Keyboard_Send();
//    }


//}
// 启动混合出饮
void StartMixedDrink(uint8_t key_num)
{
    if (key_num < 6 || key_num > 10) return;
    
    int config_index = key_num - 6; // 转换为配置数组索引(0-4)
    
    // 检查并发限制
    int working = GetMakingCupCount();
    int steps_needed = mixed_drink_config[config_index].step_count;
    
    if (working >= 4) {
        // 并发已满
//        beep_error();
        return;
    }
    
    // 检查第一步的通道是否可用
    uint8_t first_channel = mixed_drink_config[config_index].channels[0];
    if (!Make_allow(first_channel) || !cup_allow(first_channel)) {
//        beep_error();
        return;
    }
    
    // 设置混合出饮状态
    mixed_drink_active = 1;
    current_mixed_key = key_num;
    current_mixed_step = 0;
    mixed_step_start_time = HAL_GetTick();
    
    // 启动第一步
    StartMixedDrinkStep(config_index, 0);
//    beep_once(); // 开始提示音
}

// 启动混合出饮的某个步骤
void StartMixedDrinkStep(uint8_t config_index, uint8_t step)
{
    if (config_index >= 5 || step >= mixed_drink_config[config_index].step_count) return;
    
    uint8_t channel = mixed_drink_config[config_index].channels[step];
    
    
   
        // 第一步时保存原始时间
        saved_powder_time[channel] = powder_time[channel];
        saved_water_time[channel] = water_time[channel];
    
    
    // 设置该步骤的独立时间
    powder_time[channel] = mixed_drink_config[config_index].powder_time[step];
    water_time[channel] = mixed_drink_config[config_index].water_time[step];
    
    // 标记为混合出饮模式
    make_type[channel] = Make_Mixed_Drink;
       // 清除之前通道的制作标志（如果不同通道）
    if (mixed_channel_making != channel && mixed_channel_making < 8) {
        making_flag &= ~(1 << mixed_channel_making);
    }
    // 启动制作
    making_flag |= (1 << channel);
    channel_time[channel] = 0;
    mixed_channel_making = channel;
    
    // 调用原有的制作流程
    MakeCupProcess(channel);
    
//    // 恢复原始时间（不影响后续使用）
//    powder_time[channel] = saved_powder_time[channel];
//    water_time[channel] = saved_water_time[channel];
}

// 1. 修改 CheckMixedDrinkProgress 函数：
void CheckMixedDrinkProgress(void)
{
    if (!mixed_drink_active) return;
    
    uint32_t current_time = HAL_GetTick();
    int config_index = current_mixed_key - 6;
    
    // 检查当前步骤是否完成
    if ((making_flag & (1 << mixed_channel_making)) == 0) {
        // 当前步骤完成，立即进入下一步
        current_mixed_step++;
        
        if (current_mixed_step < mixed_drink_config[config_index].step_count) {
            // 无延时，直接启动下一步
            StartMixedDrinkStep(config_index, current_mixed_step);
        } else {
            // 所有步骤完成
            mixed_drink_active = 0;
            current_mixed_step = 0;
            mixed_channel_making = 0xFF; // 设置为无效通道
            Make_Keyboard_Send(); // 更新状态
            beep_once(); // 完成提示音
        }
    }
}
// 停止混合出饮
void StopMixedDrink(void)
{
    if (!mixed_drink_active) return;
    
    // 停止当前正在制作的通道
    if (making_flag & (1 << mixed_channel_making)) {
        making_flag &= ~(1 << mixed_channel_making);
        water_off(mixed_channel_making);
        powder_back(mixed_channel_making + 1);
        mixer_off(mixed_channel_making + 1);
        cpump_off(2);
        uv_control_off(mixed_channel_making);
        finish_flag |= (1 << mixed_channel_making);
    }
    
    // 重置状态
    mixed_drink_active = 0;
    current_mixed_step = 0;
    Make_Keyboard_Send();
    beep_once();
}

void MakeCupProcess(uint8_t channel) 
{
    // 计时归零，变量已在上层清理，这里可冗余
    channel_time[channel] = 0;
    
    // 如果是混合出饮模式，使用特定的时间判断
    if (mixed_drink_active && channel == mixed_channel_making) {
        int config_index = current_mixed_key - 6;
        int step_index = current_mixed_step;
        
        // 使用混合出饮配置的时间
        uint16_t p_time = mixed_drink_config[config_index].powder_time[step_index];
        uint16_t w_time = mixed_drink_config[config_index].water_time[step_index];
        
        if (p_time > w_time) {
            make_type[channel] = Make_Int_Water;
        } else if (p_time < w_time) {
            make_type[channel] = Make_Int_Powder;
        } else {
            make_type[channel] = Make_Same_Water_Powder;
        }
    } else {
        // 原有的单出逻辑
        if (powder_time[channel] > water_time[channel]) {
            make_type[channel] = Make_Int_Water;
            Make_Keyboard_Send();
        } else if (powder_time[channel] < water_time[channel]) {
            make_type[channel] = Make_Int_Powder;
            Make_Keyboard_Send();
        } else if (powder_time[channel] == water_time[channel]) {
            make_type[channel] = Make_Same_Water_Powder;
            Make_Keyboard_Send();
        }
    }
}
void StopCupProcess(uint8_t channel)
{
    channel_time[channel] = 0;
    making_flag &= ~(1 << channel);
    finish_flag |= (1 << channel);
    return;
}



/**
 * @brief 出水连续流程
 * @param channel      通道?
 * @param p_time       总出粉时间（秒）
 * @param w_time       总出水时间（秒）——可选，实际流程�???用p_time分�??
 * @param seg_num      分�?�数（�??5�???
 * @param timer        当前流程计时（MakeCupTimer�???
 * @return 0=流程�???结束�???1=流程已结�???
 */

 void Int_Powder(uint8_t channel)
 {

 //    int p_time_01s = powder[MakeCupChannel-1] *  t_10ms; // 总出粉时间（系统时间单位�???
 //    int w_time_01s = water[MakeCupChannel-1] *  t_10ms;  // 总出水时间（系统时间单位�???
    float p_time_1ms = powder_time[channel] * 100; // 总出粉时间（系统时间单位�???
    float w_time_1ms = water_time[channel] * 100;  // 总出水时间（系统时间单位�???
    float timer_1s = channel_time[channel];
    // 用于粉水比例控制的变�?
    float powder_ratio = p_time_1ms / w_time_1ms;
    float middle_time = w_time_1ms;
    // 计算相关变量
    float powder_time_in_second;
    float remaining_time;
    int full_seconds;
    int powder_on_flag;
    float time_in_current_second;
    float time_in_middle;
    float actual_powder_ratio;
    float powder_time_in_last_fraction;
   // �ͷ���ʱ
    uint16_t start_powderdelay = w_time_1ms + 1000;
    uint16_t end_powderdelay   = start_powderdelay + mixdelay[channel]*100;
 
     // ����
    uint16_t start_idle = end_powderdelay;
    uint16_t end_idle   = start_idle + mixdelay_block[channel]*100;
 
     // ��ϴ
    uint16_t start_washdelay = end_idle;
    uint16_t end_washdelay   = start_washdelay + washdelay[channel]*100;
 
 
     // 计算当前秒应该出粉的时间
    powder_time_in_second = 1000 * powder_ratio;
    
    // channel_time[channel-1] = 0;
    // making_flag |= (1 << channel);


    
//     // 1. 1秒（0~9）：搅拌开，粉开，无出水
//    if(timer_1s < 1000) {
//        mixer_on(channel+1);
//        if(save_mode[channel]!=1&&water_time[channel]!=0)
//        {
//                water_on(channel);
//        }

//        return;
//     }
 
     // 2. �?��分�?：在middle_time时间内，持续出水，按比例控制送粉
     if (timer_1s >= 0 && timer_1s < w_time_1ms + 0) 
     {
        // 持续出水
        if(save_mode[channel]==2)
        {
           water_on(channel);
           //uv_control_on(channel);
        }
        else if(save_mode[channel]==1)
        {
            water_off(channel);
            //uv_control_off(channel);
        }
        else
        {
            water_on(channel);
           // uv_control_on(channel);
        }
		if(channel==1)
        {
            if(save_mode[channel]==2)
            {
                water_on(channel);
                cpump_on(1);
               // uv_control_on(channel);
            }
            else if(save_mode[channel]==1)
            {
                water_off(channel);
                cpump_off(1);
               // uv_control_off(channel);
            }
            else
            {
                water_on(channel);
                cpump_on(1);
                //uv_control_on(channel);
            }
        }
		if(channel==3||channel==2)
        {
            if(save_mode[channel]==2)
            {
                water_on(channel);
                cpump_on(2);
               // uv_control_on(channel);
            }
            else if(save_mode[channel]==1)
            {
                water_off(channel);
                cpump_off(2);
               // uv_control_off(channel);
            }
            else
            {
                water_on(channel);
                cpump_on(2);
                //uv_control_on(channel);
            }
        }
 		if(channel==5||channel==4)
        {
            if(save_mode[channel]==2)
            {
                water_on(channel);
                cpump_on(3);
               // uv_control_on(channel);
            }
            else if(save_mode[channel]==1)
            {
                water_off(channel);
                cpump_off(3);
               // uv_control_off(channel);
            }
            else
            {
                water_on(channel);
                cpump_on(3);
                //uv_control_on(channel);
            }
        }
						if(channel==7||channel==7)
        {
            if(save_mode[channel]==2)
            {
                water_on(channel);
                cpump_on(4);
               // uv_control_on(channel);
            }
            else if(save_mode[channel]==1)
            {
                water_off(channel);
                cpump_off(4);
               // uv_control_off(channel);
            }
            else
            {
                water_on(channel);
                cpump_on(4);
                //uv_control_on(channel);
            }
        }
         // 计算从中间�?开始的时间
         time_in_middle = timer_1s - 0;
 
         // 计算当前处于�?��秒（完整秒数�?
         full_seconds = (int)(time_in_middle / 1000);
 
         // 计算当前秒内的剩余时�?
         time_in_current_second = time_in_middle - full_seconds * 1000;
 
         // 计算剩余总时�?
         remaining_time = middle_time - time_in_middle;
				if(powder_interflag[channel]==0)
				{
					if(time_in_middle < p_time_1ms) {
                powder_on_flag = 1;
            } else {
                powder_on_flag = 0;
            }
				}
				else{
         // 判断�?��需要出�?
         if(remaining_time >= 1000) {
             // 还有完整的�?数，按�?常比例出�?
             if(time_in_current_second < powder_time_in_second) {
                 powder_on_flag = 1;
             } else {
                 powder_on_flag = 0;
             }
         } else if(remaining_time > 0) {
             // 最后不足一秒，按比例�?算应该出水的时间
             powder_time_in_last_fraction = remaining_time * powder_ratio;
             if(time_in_current_second < powder_time_in_last_fraction) {
                 powder_on_flag = 1;
             } else {
                 powder_on_flag = 0;
             }
         } else {
             powder_on_flag = 0;
         }
			 }
         if(powder_on_flag) 
         {
            if(save_mode[channel]==1)
            {
                powder_forward(channel+1);
            }
            else if(save_mode[channel]==2)
            {
                powder_stop(channel+1);
            }
            else
            {
                powder_forward(channel+1);
            }
         } else {
             powder_stop(channel+1);
         }
		
         return;
     }
 
     // 3. 粉关，搅拌�??1秒（p_time_01s+1s ~ p_time_01s+2s�???
      if(timer_1s >= w_time_1ms+0 && timer_1s < w_time_1ms+500)
     {
        if(powder_onflag[channel]==1&&powder_time[channel]!=0)
        {
            if(save_mode[channel]==1)
            {
                powder_backward(channel+1);
            }
            else if(save_mode[channel]==2)
            {
                powder_stop(channel+1);
            }
            else
            {
                powder_backward(channel+1);
            }
        }
        else
        {
            powder_stop(channel+1);
        }
        if(save_mode[channel]!= 1&&water_time[channel]!=0)
        {
                water_on(channel);
        }
        else 
        {
            water_off(channel);
            //uv_control_off(channel);
        }
        

         
         return;
     }
 
     if(timer_1s >= w_time_1ms+500 && timer_1s < w_time_1ms+700)
     {
        if(save_mode[channel] == 1)
        {
            water_off(channel);
            //uv_control_off(channel);
        }
         powder_stop(channel+1);
         return;
     }
     // 3. 粉关，搅拌�??1秒（p_time_01s+1s ~ p_time_01s+2s�???
     if(timer_1s >= w_time_1ms+700 && timer_1s < w_time_1ms+1000) 
     {
         // cpump2_stop_delay_cnt = 0;
         // Delay_CPUMP2_stop();
             if(channel==1)
								{
										cpump_off(1);
								}
								 if(channel==3||channel==2)
								{
										cpump_off(2);
								}
								 if(channel==5||channel==4)
								{
										cpump_off(3);
								}
								 if(channel==7||channel==7)
								{
										cpump_off(4);
								}
         water_off(channel);
        // uv_control_off(channel);
                 //Buzzer_once();
         return;
     }
     if(mixdelay[channel]==0  && mixdelay_block[channel]==0 && washdelay[channel] == 0 && timer_1s >= w_time_1ms+1000)
     {
        mixer_off(channel+1);
        water_off(channel);
      //  uv_control_off(channel);
//          CompleteCupProcess(channel);
			     // 修改后：
    if (mixed_drink_active && channel == mixed_channel_making) {
        HandleMixedDrinkStepComplete(channel);
    } else {
        CompleteCupProcess(channel);
    }
//        channel_time[channel] = 0;
//        making_flag &= ~(1 << channel);
//        finish_flag |= (1 << channel);
//        Make_Keyboard_Send();
//        Screen_Make_Test_Stop();
//        beep_once();
      
        //  MakeCupFlag = 0;
        //  UART1_Send_Byte(0x09);
        //  UART1_Send_Byte(0x01);
        //  UART1_Send_Byte(0xF1);
        return;
     }
     if(mixdelay[channel]!=0 || mixdelay_block[channel]!=0 || washdelay[channel]!= 0)
     {
 
         if(timer_1s >= start_powderdelay && timer_1s < end_powderdelay)
         {
             mixer_on(channel+1);
             water_off(channel);
             uv_control_off(channel);
             return;
         }
         // 2. 空闲阶�?
         if(timer_1s >= start_idle && timer_1s < end_idle)
         {
             mixer_off(channel+1);
             water_off(channel);
             uv_control_off(channel);
             // 空闲阶�?什么都不做
             return;
         }
         
         // 3. 冲洗阶�?
				 if(Remainder==0)
				 {
          if(timer_1s >= start_washdelay && timer_1s < end_washdelay)
         {
             mixer_off(channel+1);
             if(save_mode[channel]==1)
             {
                water_off(channel);
                uv_control_off(channel);
             }
             else
             {
                water_on(channel);
                //uv_control_on(channel);
             }
             return;
         }
			 }
          if(timer_1s >= end_washdelay)
          {
             water_off(channel);
             mixer_off(channel+1);
						    // 修改后：
    if (mixed_drink_active && channel == mixed_channel_making) {
        HandleMixedDrinkStepComplete(channel);
    } else {
        CompleteCupProcess(channel);
    }
//						CompleteCupProcess(channel);
//            channel_time[channel] = 0;
//            making_flag &= ~(1 << channel);
//            finish_flag |= (1 << channel);
//            uv_control_off(channel);
//            Make_Keyboard_Send();
//            Screen_Make_Test_Stop();
//            beep_once();

            //  MakeCupFlag = 0;
            //  UART1_Send_Byte(0x09);
            //  UART1_Send_Byte(0x01);
            //  UART1_Send_Byte(0xF1);
             return;
         }
     }
 
 }
 



 /**
 * @brief 连续出粉流程
 * @param channel      通道?
 * @param p_time       总出粉时间（秒）
 * @param w_time       总出水时间（秒）——可选，实际流程�???用p_time分�??
 * @param seg_num      分�?�数（�??5�???
 * @param timer        当前流程计时（MakeCupTimer�???
 * @return 0=流程�???结束�???1=流程已结�???
 */

 void Int_Water(uint8_t channel)
 {
		//	beep_once();
 //    int p_time_01s = powder[MakeCupChannel-1] *  t_10ms; // 总出粉时间（系统时间单位�???
 //    int w_time_01s = water[MakeCupChannel-1] *  t_10ms;  // 总出水时间（系统时间单位�???
    float p_time_1ms = powder_time[channel] * 100; // 总出粉时间（系统时间单位�???
    float w_time_1ms = water_time[channel] * 100;  // 总出水时间（系统时间单位�???
    float timer_1s = channel_time[channel];
    // 用于粉水比例控制的变�?
    float water_ratio = w_time_1ms / p_time_1ms;
    float middle_time = p_time_1ms;
    // 计算相关变量
    float water_time_in_second;
    float remaining_time;
    int full_seconds;
    int water_on_flag;
    float time_in_current_second;
    float time_in_middle;
    float actual_water_ratio;
    float water_time_in_last_fraction;
   // �ͷ���ʱ
    uint16_t start_powderdelay = p_time_1ms + 1000;
    uint16_t end_powderdelay   = start_powderdelay + mixdelay[channel]*100;
 
     // ����
    uint16_t start_idle = end_powderdelay;
    uint16_t end_idle   = start_idle + mixdelay_block[channel]*100;
 
     // ��ϴ
    uint16_t start_washdelay = end_idle;
    uint16_t end_washdelay   = start_washdelay + washdelay[channel]*100;
 
 
     // 计算当前秒应该出粉的时间
    water_time_in_second = 1000 * water_ratio;
    


	
    
     // 1. 1秒（0~9）：搅拌开，粉开，无出水
//    if(timer_1s < 1000) {
//        mixer_on(channel+1);
//        if(save_mode[channel]!=1&&water_time[channel]!=0)
//        {
//                water_on(channel);
//        }
//         return;
//     }
 
     // 2. �?��分�?：在middle_time时间内，持续出水，按比例控制送粉
     if (timer_1s >= 0 && timer_1s < p_time_1ms + 0) 
     {
			//  if(channel==2)
			//  {
            //     water_on(channel);
			// 	 cpump_on(2);
			//  }
         // 持续出粉
        if(save_mode[channel]==1)
        {
            powder_forward(channel+1);
        }
        else if(save_mode[channel]==2)
        {
            powder_stop(channel+1);
        }
        else
        {
            powder_forward(channel+1);
        }

 
         // 计算从中间�?开始的时间
         time_in_middle = timer_1s - 0;
 
         // 计算当前处于�?��秒（完整秒数�?
         full_seconds = (int)(time_in_middle / 1000);
 
         // 计算当前秒内的剩余时�?
         time_in_current_second = time_in_middle - full_seconds * 1000;
 
         // 计算剩余总时�?
         remaining_time = middle_time - time_in_middle;
 
         // 判断�?��需要出�?
         if(remaining_time >= 1000) {
             // 还有完整的�?数，按�?常比例出�?
             if(time_in_current_second < water_time_in_second) {
                 water_on_flag = 1;
             } else {
                 water_on_flag = 0;
             }
         } else if(remaining_time > 0) {
             // 最后不足一秒，按比例�?算应该出水的时间
             water_time_in_last_fraction = remaining_time * water_ratio;
             if(time_in_current_second < water_time_in_last_fraction) {
                 water_on_flag = 1;
             } else {
                 water_on_flag = 0;
             }
         } else {
             water_on_flag = 0;
         }
 
         if(water_on_flag) {
            if(save_mode[channel]==2)
            {
                water_on(channel);
               // uv_control_on(channel);
                    if(channel==1)
                    {
                        cpump_on(1);
                    }
										  if(channel==3||channel==2)
                    {
                        cpump_on(2);
                    }
										  if(channel==5||channel==4)
                    {
                        cpump_on(3);
                    }
										  if(channel==7||channel==6)
                    {
                        cpump_on(4);
                    }
            }
            else if(save_mode[channel]==1)
            {
                water_off(channel);
                uv_control_off(channel);
                if(channel==1)
                {
                    cpump_off(1);
                }
								 if(channel==3||channel==2)
                {
                    cpump_off(2);
                }
								 if(channel==5||channel==4)
                {
                    cpump_off(3);
                }
								 if(channel==7||channel==6)
                {
                    cpump_off(4);
                }
            }
            else
            {
                water_on(channel);
                //uv_control_on(channel);
                  if(channel==1)
                    {
                        cpump_on(1);
                    }
										  if(channel==3||channel==2)
                    {
                        cpump_on(2);
                    }
										  if(channel==5||channel==4)
                    {
                        cpump_on(3);
                    }
										  if(channel==7||channel==6)
                    {
                        cpump_on(4);
                    }
            }
         } else {
             water_off(channel);
             uv_control_off(channel);
               if(channel==1)
                {
                    cpump_off(1);
                }
								 if(channel==3||channel==2)
                {
                    cpump_off(2);
                }
								 if(channel==5||channel==4)
                {
                    cpump_off(3);
                }
								 if(channel==7||channel==6)
                {
                    cpump_off(4);
                }
         }
 
         return;
     }
 
     // 3. 粉关，搅拌�??1秒（p_time_01s+1s ~ p_time_01s+2s�???
      if(timer_1s >= p_time_1ms+0 && timer_1s < p_time_1ms+500)
     {
        if(powder_onflag[channel]==1&&powder_time[channel]!=0)
        {
            if(save_mode[channel]==1)
            {
                powder_backward(channel+1);
            }
            else if(save_mode[channel]==2)
            {
                powder_stop(channel+1);
            }
            else
            {
                powder_backward(channel+1);
            }
        }
        else
        {
            powder_stop(channel+1);
        }
        if(save_mode[channel] != 1&&water_time[channel]!=0)
        {
          
                water_on(channel);
          
        }
        else
        {
            water_off(channel);
          
        }

         
         return;
     }
 
     if(timer_1s >= p_time_1ms+500 && timer_1s < p_time_1ms+700)
     {
         if(channel==1)
				{
						cpump_on(1);
				}
					if(channel==3||channel==2)
				{
						cpump_on(2);
				}
					if(channel==5||channel==4)
				{
						cpump_on(3);
				}
					if(channel==7||channel==6)
				{
						cpump_on(4);
				}
         powder_stop(channel+1);
         if(save_mode[channel]!=1&&water_time[channel]!=0)
         {
           
                water_on(channel);
             
         }
         else
         {
            water_off(channel);
        
         }
         return;
     }
     // 3. 粉关，搅拌�??1秒（p_time_01s+1s ~ p_time_01s+2s�???
     if(timer_1s >= p_time_1ms+700 && timer_1s < p_time_1ms+1000) 
     {
         // cpump2_stop_delay_cnt = 0;
         // Delay_CPUMP2_stop();
      if(channel==1)
			{
					cpump_off(1);
			}
			 if(channel==3||channel==2)
			{
					cpump_off(2);
			}
			 if(channel==5||channel==4)
			{
					cpump_off(3);
			}
			 if(channel==7||channel==6)
			{
					cpump_off(4);
			}
         water_off(channel);
         uv_control_off(channel);
         powder_stop(channel+1);
           
         return;
     }
     if(mixdelay[channel]==0  && mixdelay_block[channel]==0 && washdelay[channel] == 0 && timer_1s >= w_time_1ms+1000)
     {
        mixer_off(channel+1);
        water_off(channel);
//        uv_control_off(channel);
//        	CompleteCupProcess(channel); 
			     // 修改后：
    if (mixed_drink_active && channel == mixed_channel_making) {
        HandleMixedDrinkStepComplete(channel);
    } else {
        CompleteCupProcess(channel);
    }
//        channel_time[channel] = 0;
//        making_flag &= ~(1 << channel);
//        finish_flag |= (1 << channel);
//        Make_Keyboard_Send();
//        Screen_Make_Test_Stop();
//        beep_once();
      
        //  MakeCupFlag = 0;
        //  UART1_Send_Byte(0x09);
        //  UART1_Send_Byte(0x01);
        //  UART1_Send_Byte(0xF1);
        return;
     }
     if(mixdelay[channel]!=0 || mixdelay_block[channel]!=0 || washdelay[channel]!= 0)
     {
 
         if(timer_1s >= start_powderdelay && timer_1s < end_powderdelay)
         {
             mixer_on(channel+1);
             water_off(channel);    
             uv_control_off(channel);
             return;
         }
         // 2. 空闲阶�?
         if(timer_1s >= start_idle && timer_1s < end_idle)
         {
             mixer_off(channel+1);
             water_off(channel);
             uv_control_off(channel);
             // 空闲阶�?什么都不做
             return;
         }
         
         // 3. 冲洗阶�?
				  if(Remainder==0)
					{
          if(timer_1s >= start_washdelay && timer_1s < end_washdelay)
         {
             mixer_off(channel+1);
             if(save_mode[channel]==1)
             {
                water_off(channel);
                uv_control_off(channel);
             }
             else
             {
                water_on(channel);
                //uv_control_on(channel);
             }
             return;
         }
			 }
          if(timer_1s >= end_washdelay)
          {
//             water_off(channel);
//             mixer_off(channel+1);
//             uv_control_off(channel);
//						CompleteCupProcess(channel);
						    // 修改后：
    if (mixed_drink_active && channel == mixed_channel_making) {
        HandleMixedDrinkStepComplete(channel);
    } else {
        CompleteCupProcess(channel);
    }
//            channel_time[channel] = 0;
//            making_flag &= ~(1 << channel);
//            finish_flag |= (1 << channel);
//            Make_Keyboard_Send();
//            Screen_Make_Test_Stop();
//            beep_once();
         
            //  MakeCupFlag = 0;
            //  UART1_Send_Byte(0x09);
            //  UART1_Send_Byte(0x01);
            //  UART1_Send_Byte(0xF1);
             return;
         }
     }
 
}


void Same_Water_Powder(uint8_t channel)
{
    float p_time_1ms = powder_time[channel] * 100; // 总出粉时间（系统时间单位�???
    float w_time_1ms = water_time[channel] * 100;  // 总出水时间（系统时间单位�???
    float timer_1s = channel_time[channel];
    float total_time = p_time_1ms; // 以水的时间为�?
  // �ͷ���ʱ
    uint16_t start_powderdelay = p_time_1ms + 1000;
    uint16_t end_powderdelay   = start_powderdelay + mixdelay[channel]*100;

    // ����
    uint16_t start_idle = end_powderdelay;
    uint16_t end_idle   = start_idle + mixdelay_block[channel]*100;

    // ��ϴ
    uint16_t start_washdelay = end_idle;
    uint16_t end_washdelay   = start_washdelay + washdelay[channel]*100;
    
    // 1. �?��秒：�?��水，搅拌开，粉�?
//    if (timer_1s < 1000) {
//        mixer_on(channel+1);
//        if(save_mode[channel]!=1&&water_time[channel]!=0)
//        {
//        if(channel==1)
//				{
//						cpump_on(1);
//				}
//					if(channel==3)
//				{
//						cpump_on(2);
//				}
//					if(channel==5)
//				{
//						cpump_on(3);
//				}
//					if(channel==7)
//				{
//						cpump_on(4);
//				}
//                water_on(channel);
//                //uv_control_on(channel);
//             
//        }
//        else
//        {
//                if(channel==1)
//								{
//										cpump_off(1);
//								}
//								 if(channel==3)
//								{
//										cpump_off(2);
//								}
//								 if(channel==5)
//								{
//										cpump_off(3);
//								}
//								 if(channel==7)
//								{
//										cpump_off(4);
//								}
//            uv_control_off(channel);
//        }
//        powder_stop(channel+1);

//        return;
//    }

    // 2. �?��段：水和粉都连续，搅拌开
    if (timer_1s >= 0 && timer_1s < total_time + 0) 
    {
        if(save_mode[channel]==2)
        {
           water_on(channel);
           //uv_control_on(channel);
           if(channel == 1)
           {
            cpump_on(1);
           }
					 if(channel==3)
					 {
						 cpump_on(2);
					 }
					 	if(channel==5)
					 {
						 cpump_on(3);
					 }
					 	if(channel==7)
					 {
						 cpump_on(4);
					 }
        }
        else if(save_mode[channel]==1)
        {
            water_off(channel);
            uv_control_off(channel);
                 if(channel==1)
								{
										cpump_off(1);
								}
								 if(channel==3)
								{
										cpump_off(2);
								}
								 if(channel==5)
								{
										cpump_off(3);
								}
								 if(channel==7)
								{
										cpump_off(4);
								}
        }
        else
        {
            water_on(channel);
            //uv_control_on(channel);
          if(channel == 1)
           {
            cpump_on(1);
           }
					 if(channel==3)
					 {
						 cpump_on(2);
					 }
					 	if(channel==5)
					 {
						 cpump_on(3);
					 }
					 	if(channel==7)
					 {
						 cpump_on(4);
					 }
        }
        
		// if(channel==2)
        // {
        //     if(save_mode[channel]==2)
        //     {
        //         water_on(channel);
        //         cpump_on(2);
        //     }
        //     else if(save_mode[channel]==1)
        //     {
        //         water_off(channel);
        //         cpump_off(2);
        //     }
        //     else
        //     {
        //         water_on(channel);
        //         cpump_on(2);
        //     }
        // }

        if(save_mode[channel]==1)
        {
            powder_forward(channel+1);
        }
        else if(save_mode[channel]==2)
        {
            powder_stop(channel+1);
        }
        else
        {
            powder_forward(channel+1);
        }
        return;
    }

    if(timer_1s >= total_time + 0 && timer_1s < total_time + 500)
    {
        if(save_mode[channel]!=1&&water_time[channel]!=0)
        {
            water_on(channel);
            //uv_control_on(channel);
        }
        else
        {
            water_off(channel);
            uv_control_off(channel);
        }

        if(powder_onflag[channel]==1&&powder_time[channel]!=0)
        {
            if(save_mode[channel]==1)
            {
                powder_backward(channel+1);
            }
            else if(save_mode[channel]==2)
            {
                powder_stop(channel+1);
            }
            else
            {
                powder_backward(channel+1);
            }
        }
        else
        {
            powder_stop(channel+1);
        }

        return;
    }
    // 3. 最后一秒：�?��水，搅拌开，粉�?
    if (timer_1s >= total_time + 500 && timer_1s < total_time + 700) 
    {
        if(save_mode[channel]!=1&&water_time[channel]!=0)
        {
            water_on(channel);
            //uv_control_on(channel);
        }
        else
        {
            water_off(channel);
            uv_control_off(channel);
        }
        powder_stop(channel+1);
        return;
    }

    // 4. 水关后搅拌延�?1秒关�?
    if (timer_1s >= total_time + 700 && timer_1s < total_time + 1000) 
    {
        // cpump2_stop_delay_cnt = 0;
        // Delay_CPUMP2_stop();
           if(channel==1)
					{
							cpump_off(1);
					}
					 if(channel==3)
					{
							cpump_off(2);
					}
					 if(channel==5)
					{
							cpump_off(3);
					}
					 if(channel==7)
					{
							cpump_off(4);
					}
        water_off(channel);
        uv_control_off(channel);
        return;
    }

    // 5. 结束：搅拌关，流程结�?
	if(mixdelay[channel]==0  && mixdelay_block[channel]==0 && washdelay[channel] == 0 && timer_1s >= w_time_1ms+1000)
	{
		mixer_off(channel+1);
		water_off(channel);
//			CompleteCupProcess(channel);
		    // 修改后：
    if (mixed_drink_active && channel == mixed_channel_making) {
        HandleMixedDrinkStepComplete(channel);
    } else {
        CompleteCupProcess(channel);
    }
//        uv_control_off(channel);
//        channel_time[channel] = 0;
//        making_flag &= ~(1 << channel);
//        finish_flag |= (1 << channel);
//        Make_Keyboard_Send();
//        Screen_Make_Test_Stop();
//        beep_once();
		// MakeCupFlag = 0;
		// UART1_Send_Byte(0x09);
		// UART1_Send_Byte(0x01);
		// UART1_Send_Byte(0xF1);
		return;
	}
	if(mixdelay[channel]!=0 || mixdelay_block[channel]!=0 || washdelay[channel]!= 0)
	{

		 if(timer_1s >= start_powderdelay && timer_1s < end_powderdelay)
		{
			mixer_on(channel+1);
			water_off(channel);
            uv_control_off(channel);
			return;
		}
		// 2. 空闲阶�?
		   if(timer_1s >= start_idle && timer_1s < end_idle)
		{
			mixer_off(channel+1);
			water_off(channel);
            uv_control_off(channel);
			// 空闲阶�?什么都不做
			return;
		}
		
		// 3. 冲洗阶�?
		 if(Remainder==0)
		 {
		if(timer_1s >= start_washdelay && timer_1s < end_washdelay)
		{
			mixer_off(channel+1);
            if(save_mode[channel]==1)
            {
               water_off(channel);
               uv_control_off(channel);
            }
            else
            {
               water_on(channel);
               //uv_control_on(channel);
            }
			return;
		}
	}
		 if(timer_1s >= end_washdelay)
		{
			water_off(channel);
			mixer_off(channel+1);
//			CompleteCupProcess(channel);
			    // 修改后：
    if (mixed_drink_active && channel == mixed_channel_making) {
        HandleMixedDrinkStepComplete(channel);
    } else {
        CompleteCupProcess(channel);
    }
//            uv_control_off(channel);
//            channel_time[channel] = 0;
//            making_flag &= ~(1 << channel);
//            finish_flag |= (1 << channel);
//            Make_Keyboard_Send();
//            Screen_Make_Test_Stop();
//            beep_once();
			// MakeCupFlag = 0;
			// UART1_Send_Byte(0x09);
			// UART1_Send_Byte(0x01);
			// UART1_Send_Byte(0xF1);
			return;
		}
	}
}


uint8_t Make_allow(uint8_t channel)
{
//    // 1. 通道1和7（水箱1）热水
//    if (channel==0||channel == 2 ||channel == 4 ||channel==6) {
//        if(Clean_flag == 0&&Cmd_lock==0)
//        {
//            if (low1 != 0) {              // 水位到位
//                if (temp_hot < hot_temp_min) return 0; // 温度不够禁止
////                HEATER(1); // 允许则立即开加热器
//                return 1;
//            } else {
//                return 0; // 水位不到直接禁止
//            }
//        }
//    }
    // 2. 通道2/3/4/5/6/8（水箱2）
//    else 
			 	if(channel==0||channel==1||channel==2||channel==3||channel==4||channel==5||channel==6||channel==7){
            if(Clean_flag == 0&&Cmd_lock==0)
            {
                if (low2 != 0) {               // 水位到位
                  if (cold_temp_high) return 0; // 温度过高禁止
									if(compressor_flag==1)
									{
										compressor_on=1;
                    COMPRESSOR(1); // 允许则立即开压缩机
										compressor_timer=0;
										cool_valve1(1);
										cool_valve2(1);
										cool_valve2_time=0;
										cool_valve1_time=0;
//										fan3=1;
//										fan4=1;
										cool_valve1_state=0;
										cool_valve2_state=0;
									}
									//	last_cool_valve2_state=0;
									//	last_cool_valve1_state=0;
                    // uv_on(1);
                    return 1;
                } else {
                    return 0; // 水位不到直接禁止
                }
            }    
    }
    // 3. 其他通道不允许
    return 0;
}



void uv_control_on(uint8_t channel)
{
    if(channel==1)
    {
        uv_on(1);
    }
    if(channel==2)
    {
        uv_on(2);
    }
}

void uv_control_off(uint8_t channel)
{
    if(channel==1)
    {
        uv_off(1);
    }
    if(channel==2)
    {
        uv_off(2);
    }
}
uint16_t powder_back_time = 0 ;

void powder_back(uint8_t channel)
{
		powder_backward(channel);//送分电机反转
		powder_back_time=250;
}
uint8_t cup_allow(uint8_t channel)
{
	if(channel==0||channel==1||channel==2||channel==3||channel==4||channel==5||channel==6||channel==7)
	{
		 if(allow_cup[channel]>0)
		 {
			 return 1;
		 }else{return 0;}
	}

}
uint8_t IsQueueFull(void) 
{
    return command_queue.count >= MAX_QUEUE_SIZE;
}

// 检查队列是否为空
uint8_t IsQueueEmpty(void) 
	{
    return command_queue.count == 0;
}

// 入队
uint8_t EnqueueCommand(uint8_t channel)
{
    if (IsQueueFull()) {
        return 0; // 队列已满
    }
    
    command_queue.channels[command_queue.rear] = channel;
    command_queue.rear = (command_queue.rear + 1) % MAX_QUEUE_SIZE;
    command_queue.count++;
		 queue_flag |= (1 << channel);
    return 1;
}

// 出队
uint8_t DequeueCommand(void)
	{
    if (IsQueueEmpty()) {
        return 0xFF; // 队列空
    }
    
    uint8_t channel = command_queue.channels[command_queue.front];
    command_queue.front = (command_queue.front + 1) % MAX_QUEUE_SIZE;
    command_queue.count--;
		queue_flag &= ~(1 << channel);
    return channel;
}

// 从队列中移除指定通道
uint8_t RemoveFromQueue(uint8_t channel) 
{
    if (IsQueueEmpty()) {
        return 0;
    }
    
    uint8_t found = 0;
    uint8_t i, j;
    
    for (i = 0, j = command_queue.front; i < command_queue.count; i++) {
        uint8_t index = (j + i) % MAX_QUEUE_SIZE;
        if (command_queue.channels[index] == channel) {
            found = 1;
            break;
        }
    }
    
    if (!found) {
			 queue_flag &= ~(1 << channel);
        return 0;
    }
    
    // 将后面的元素前移
    for (; i < command_queue.count - 1; i++) 
		{
        uint8_t current = (j + i) % MAX_QUEUE_SIZE;
        uint8_t next = (current + 1) % MAX_QUEUE_SIZE;
        command_queue.channels[current] = command_queue.channels[next];
    }
    
    command_queue.count--;
    command_queue.rear = (command_queue.rear - 1) % MAX_QUEUE_SIZE;
    return 1;
}

// 检查队列中是否包含某个通道
uint8_t IsInQueue(uint8_t channel) 
{
    if (IsQueueEmpty()) {
        return 0;
    }
    
    uint8_t i, j;
    for (i = 0, j = command_queue.front; i < command_queue.count; i++) {
        uint8_t index = (j + i) % MAX_QUEUE_SIZE;
        if (command_queue.channels[index] == channel) {
            return 1;
        }
    }
    
    return 0;
}
// 在 Make.c 中添加这个辅助函数
void HandleMixedDrinkStepComplete(uint8_t channel)
{
    if (!mixed_drink_active || channel != mixed_channel_making) return;

    
    if (saved_powder_time[channel] != 0) {
        powder_time[channel] = saved_powder_time[channel];
        water_time[channel] = saved_water_time[channel];
        saved_powder_time[channel] = 0;
        saved_water_time[channel] = 0;
    }
    
    // 清除当前通道标志
    making_flag &= ~(1 << channel);
    channel_time[channel] = 0;
    
    // 触发 CheckMixedDrinkProgress 检查下一步
    // 这个函数会在主循环中被定期调用
}
