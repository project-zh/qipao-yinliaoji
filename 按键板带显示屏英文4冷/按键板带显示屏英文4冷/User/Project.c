#include "Config.h"
#include "oled.h"
#include  "project.h"
#include "iic.h"
#include "gui.h"
#include "string.h"
uchar system_state=SYSTEM_STANDBY;
uchar hot_temp_state,cold_temp_state;
uchar hot_temp_low;
uchar cold_temp_high;
uchar water_low_flag ; // 水位不足标志
extern unsigned int clean_counter;  // 清洗模式计数器
extern uchar clean_step;
// 全局变量
uchar setting_sub_state = 0;
uchar setting_sub_index = 2;
uchar setting_index = 0;
bit IsTouch = 0;
uchar UART0_Send_Data = 0xAA;
uchar send_data[128];
void UART0_printf(const uchar *str);
extern uchar i=0;
uchar keys_data=0;
uchar keys_data1=0;
uchar keys_data_last=0;
uchar xdata Key_Event = KEY_EVENT_NONE; // 按键事件
uchar xdata Current_Key = 0; // 当前处理的按键
uchar LED_flag=0;
uchar change=0;
bit clean_display_updated = 0;  // 清洗界面显示更新标志
unsigned int ui_timer_counter = 0;  // 界面切换计时器
bit ui_show_result = 0;            // 显示结果标志
bit ui_result_correct = 0;         // 结果是否正确
unsigned int ui_result_timer = 0;   // 结果显示计时
unsigned int count=0;
unsigned char KEY_NUM=0;
unsigned int  code NUM1[11]={num0,num1,num2,num3,num4,num5,num6,num7,num8,num9,num100};       //num100+??????
unsigned int  code NUM2[12]={num10,num11,num12,num13,num14,num15,num16,num17,num18,num19,num101,num103};
unsigned int  code NUM3[12]={num20,num21,num22,num23,num24,num25,num26,num27,num28,num29,num102,num104};
uchar Clean_order=0;
uchar channel_number=0;
uchar  code channel[10]={11,12,21,22,31,32,41,42};
uchar KEY_NUM_flag=0;
uchar SET_end=0;
uchar led2_flag=1;
uchar clean_flag=0;
uchar stop=0;
uint number_data[11]={0};//通道状态
uchar last=0;
uchar LED_wait=0;
uint TT=0;
uchar cup_allowed=0x00;
uchar cup_allowed1=0x00;
uchar send_once=0;
uchar led_flash=0;
uchar led1_flash=0;
uchar led2_flash=0;
uchar led3_flash=0;
uchar led4_flash=0;
uchar led5_flash=0;
uchar led6_flash=0;
uchar led7_flash=0;
uchar led8_flash=0;
uchar led9_flash=0;
uchar led10_flash=0;
uchar run_flag=0;



#define LONG_PRESS_INTERVAL 10  // 长按触发间隔（10*10ms=100ms）
// 按键状态定义
#define KEY_STATE_IDLE       0
#define KEY_STATE_PRESSED    1
#define KEY_STATE_LONG       2
#define KEY_STATE_SHORT      3
// 防抖阈值
#define DEBOUNCE_THRESHOLD   5

// 长按时间阈值（单位：ms，假设每10ms调用一次KeyInfCollect）
#define LONG_PRESS_TIME      100  // 100*10ms = 1000ms
// 全局变量
uchar xdata Key_Data = 0;  // 当前按键值

// 按键处理结构体
typedef struct {
    uchar state;        // 当前状态
    uchar keyValue;     // 按键值
    uint pressTime;   // 按下时间
    uint longPressTime; // 长按时间阈值
	  uchar lastState;
} KeyHandler;
KeyHandler xdata keyHandler = {KEY_STATE_IDLE, 0, 0, LONG_PRESS_TIME,0};
uchar temp_hot,temp_cold,temp_cold1;
uint heat_temp_upper = 90;
uint heat_temp_lower = 80;
uint cold_temp_upper = 5;
uint cold_temp_lower = 1;
uint cold1_temp_upper = 8;
uint cold1_temp_lower = 2;
xdata uint powder_time[8] = {50,50,50,50,50,50,50,50};
xdata uint water_time[8] = {70,70,70,70,70,70,70,70};
xdata uint price[8] = {20,20,20,20,20,20,20,20};
xdata uint max_cups[8] = {30,30,30,30,30,30,30,30};
xdata uchar sold_cups[8] = {0,0,0,0,0,0,0,0};
 uchar last_page_state = 0xFF;  // 新增：记录上次页面状态
unsigned long password_timeout_counter;
uint last_sold_cups[8] = {30, 30, 30, 30, 30, 30, 30, 30};
uchar password_displayed = 0;
// 机器设置开关状态 (0-关, 1-开)
uchar machine_settings[22] = {
    0,  // 密码功能 - 默认开
    1,  // 控杯 - 默认开
    1,  // 自动清洗 - 默认关
    1,  // 压缩机 - 默认开
    1,  // 水泵 - 默认开
    1,  // 灯箱 - 默认开
    1,  // 风扇1 - 默认开
    1,  // 风扇2 - 默认开
    1,  // 风扇3 - 默认开
    1,  // 风扇4 - 默认开
    0,  // 锁粉1 - 默认关
    0,  // 锁粉2 - 默认关
    0,  // 锁粉3 - 默认关
    0,  // 锁粉4 - 默认关
    0,  // 延迟1 - 默认关
    0,  // 延迟2 - 默认关
    0,  // 延迟3 - 默认关
    0,  // 延迟4 - 默认关
    1,  // 断续出粉1 - 默认关
    1,  // 断续出粉2 - 默认关
    1,  // 断续出粉3 - 默认关
    1   // 断续出粉4 - 默认关
};
// 添加全局变量
bit display_updated = 1;
uchar last_heat_temp = 0, last_cold_temp = 0, last_cold1_temp = 0;
uchar last_water_low_flag=0;
uchar last_hot_temp_low=0;
uchar last_cold_temp_high=0;
uchar last_hot_temp_state=0;
uchar last_cold_temp_state=0;
// 在Project.c中添加全局变量
bit long_press_active = 0;
uchar long_press_key = 0;
uint long_press_counter = 0;
// 添加全局变量
bit setting_display_updated = 0;

uchar last_setting_sub_index = 0xFF;
uint last_setting_value = 0xFFFF;
// 添加全局变量，跟踪是否从设置模式退出
static bit setting_mode_exited = 0;
static bit need_full_redraw = 1;
static uchar page_display_start[6] = {0, 0, 0, 0, 0, 0}; // 每个页面显示起始位置
uchar password_locked;
// 密码相关变量
uchar password_input[PASSWORD_LENGTH] = {0};
uchar password_index = 0;
uchar password_state = PASSWORD_INPUT;
bit password_correct = 0;
uchar preset_password[PASSWORD_LENGTH] = {2, 1, 3}; // 默认密码 111
// 局部刷新相关变量
static bit setting_static_drawn = 0;  // 静态内容是否已绘制
static uchar last_setting_sub_state = 0xFF;  // 记录上次设置状态
static uchar last_arrow_position = 0xFF;  // 记录上次箭头位置
static uchar last_display_values[32] = {0};  // 记录上次显示的数值
uchar last_cup_made_flag[8] = {0,0,0,0,0,0,0,0}; // 0=未制作最后一杯，1=已制作最后一杯
// 新增：延时设置变量（4个通道，每个通道3个设置，单位：秒）
uint delay_powder_time[4] = {50, 50, 50, 50};    // 延时出粉时间，默认5秒
uint delay_idle_time[4] = {100, 100, 100, 100};   // 延时空闲时间，默认10秒
uint delay_water_time[4] = {30, 30, 30, 30};     // 延时出水时间，默认3秒
bit unlocked=0;
bit password_input_mode=0;
unsigned long password_timeout_timer = 0;  // 密码输入超时计时器
unsigned long unlock_timer = 0;  // 解锁后无操作计时器
// 混合配方参数初始化
// [通道号][配方号][0=主成分时间, 1=辅料时间]
uint mix_recipe_time[5][3][2] = {
    // 通道1（气泡水）：2个配方
    {
        {50, 30},   // 1混1：水50，气泡30
        {60, 40}    // 1混2：水60，气泡40
    },
    // 通道2（果汁1）：2个配方
    {
        {50, 20},   // 2混1：果汁50，水20
        {60, 30}    // 2混2：果汁60，水30
    },
    // 通道3（果汁2）：2个配方
    {
        {50, 20},   // 3混1：果汁50，水20
        {60, 30}    // 3混2：果汁60，水30
    },
    // 通道4（果汁3）：2个配方
    {
        {50, 20},   // 4混1：果汁50，水20
        {60, 30}    // 4混2：果汁60，水30
    },
    // 通道5（果汁4）：3个配方
    {
        {50, 20},   // 5混1：果汁50，水20
        {60, 30},   // 5混2：果汁60，水30
        {70, 40}    // 5混3：果汁70，水40
    }
};
/****************************************************************/
//函数名：void Project(void)
//功  能：项目项目功能函数
//参  数：无
//返回值：无
/****************************************************************/
void Project(void)//????
{
		KEY_SCAN();
		KeyProcessHandler();
		sys_chose();
		Send_massage();

}	
void Send_massage(void)
{
	
	if(IsTouch==1)       
	{
//		cup_allowed=0;
//		cup_allowed1=0;
//		if(machine_settings[1]==0)
//		{
//			if(powder_time[1]!=0||water_time[1]!=0)cup_allowed |= 0x01;
//			if(powder_time[3]!=0||water_time[3]!=0)cup_allowed |= 0x02;
//			if(powder_time[5]!=0||water_time[5]!=0)cup_allowed |= 0x04;
//			if(powder_time[7]!=0||water_time[7]!=0)cup_allowed |= 0x08;
//		}else{
//		if ((sold_cups[1] > 0||(last_cup_made_flag[1]==1&&sold_cups[1]==0))&&(powder_time[1]!=0||water_time[1]!=0)) cup_allowed |= 0x01;  // 冷一
//    if ((sold_cups[3] > 0||(last_cup_made_flag[3]==1&&sold_cups[3]==0))&&(powder_time[3]!=0||water_time[3]!=0)) cup_allowed |= 0x02;  // 冷二
//    if ((sold_cups[5] > 0||(last_cup_made_flag[5]==1&&sold_cups[5]==0))&&(powder_time[5]!=0||water_time[5]!=0)) cup_allowed |= 0x04;  // 冷三
//    if ((sold_cups[7] > 0||(last_cup_made_flag[7]==1&&sold_cups[7]==0))&&(powder_time[7]!=0||water_time[7]!=0)) cup_allowed |= 0x08;  // 冷四
//		}
//		if(machine_settings[1]==0)
//		{
//			if(powder_time[0]!=0||water_time[0]!=0)cup_allowed1 |= 0x01;
//			if(powder_time[2]!=0||water_time[2]!=0)cup_allowed1 |= 0x02;
//			if(powder_time[4]!=0||water_time[4]!=0)cup_allowed1 |= 0x04;
//			if(powder_time[6]!=0||water_time[6]!=0)cup_allowed1 |= 0x08;
//		}else{
//		if ((sold_cups[0] > 0||(last_cup_made_flag[0]==1&&sold_cups[0]==0))&&(powder_time[0]!=0||water_time[0]!=0)) cup_allowed1 |= 0x01;  // 冷一
//    if ((sold_cups[2] > 0||(last_cup_made_flag[2]==1&&sold_cups[2]==0))&&(powder_time[2]!=0||water_time[2]!=0)) cup_allowed1 |= 0x02;  // 冷二
//    if ((sold_cups[4] > 0||(last_cup_made_flag[5]==1&&sold_cups[4]==0))&&(powder_time[4]!=0||water_time[4]!=0)) cup_allowed1 |= 0x04;  // 冷三
//    if ((sold_cups[6] > 0||(last_cup_made_flag[6]==1&&sold_cups[6]==0))&&(powder_time[6]!=0||water_time[6]!=0)) cup_allowed1 |= 0x08;  // 冷四
//		}
		send_data[0]=0xBB;//从机地址
		send_data[1]=0xA0;//状态位
		send_data[2]=0;
		send_data[3]=0;
		send_data[4]=0;
		send_data[5]=0;
		send_data[6]=0;
		send_data[7]=0;
		send_data[8]=0;
		send_data[9]=0;
		send_data[10]=keys_data;
		send_data[11]=keys_data1;//控杯是否允许制作
		send_data[12]=0;
		send_data[13]=0xFF;
		if(send_once==0)
		{
			for(i=0;i<14;i++)
			{	
				UART0_Send_Byte(send_data[i]);
			}
		}
		send_once=1;
	}
	if(SET_end==1)
	{
		send_data[0]=0xBB;//从机地址
		send_data[1]=0xB0;//状态位
		send_data[2]=heat_temp_upper;
		send_data[3]=heat_temp_lower;
		send_data[4]=cold_temp_upper;
		send_data[5]=cold_temp_lower;
		send_data[6]=cold1_temp_upper;
		send_data[7]=cold1_temp_lower;
		send_data[8]=powder_time[0];
		send_data[9]=powder_time[1];
		send_data[10]=powder_time[2];
		send_data[11]=powder_time[3];
		send_data[12]=powder_time[4];
		send_data[13]=powder_time[5];
		send_data[14]=powder_time[6];
		send_data[15]=powder_time[7];
		send_data[16]=water_time[0];
		send_data[17]=water_time[1];
		send_data[18]=water_time[2];
		send_data[19]=water_time[3];
		send_data[20]=water_time[4];
		send_data[21]=water_time[5];
		send_data[22]=water_time[6];
		send_data[23]=water_time[7];
		send_data[24]=machine_settings[0];
		send_data[25]=machine_settings[1];
		send_data[26]=machine_settings[2];//自动清洗设置
		send_data[27]=machine_settings[3];
		send_data[28]=machine_settings[4];//清洗设置
		send_data[29]=machine_settings[5];//风扇1设置
		send_data[30]=machine_settings[6];//风扇2设置
		send_data[31]=machine_settings[7];//风扇3设置
		send_data[32]=machine_settings[8];//风扇4设置
		send_data[33]=machine_settings[9];//延迟1设置
		send_data[34]=machine_settings[10];//延迟2设置
		send_data[35]=machine_settings[11];//延迟3设置
		send_data[36]=machine_settings[12];//延迟4设置
		send_data[37]=machine_settings[13];//锁粉1设置
		send_data[38]=machine_settings[14];//锁粉2设置
		send_data[39]=machine_settings[15];//锁粉3设置
		send_data[40]=machine_settings[16];//锁粉4设置
		send_data[41]=machine_settings[17];//设置
		send_data[42]=machine_settings[18];//
		send_data[43]=machine_settings[19];//
		send_data[44]=machine_settings[20];//
		send_data[45]=machine_settings[21];//
		send_data[46]=mix_recipe_time[0][0][0];
		send_data[47]=mix_recipe_time[0][0][1];
		send_data[48]=mix_recipe_time[0][1][0];
		send_data[49]=mix_recipe_time[0][1][1];
		send_data[50]=mix_recipe_time[1][0][0];
		send_data[51]=mix_recipe_time[1][0][1];
		send_data[52]=mix_recipe_time[1][1][0];
		send_data[53]=mix_recipe_time[1][1][1];
		send_data[54]=mix_recipe_time[2][0][0];
		send_data[55]=mix_recipe_time[2][0][1];
		send_data[56]=mix_recipe_time[2][1][0];
		send_data[57]=mix_recipe_time[2][1][1];
		send_data[58]=mix_recipe_time[3][0][0];
		send_data[59]=mix_recipe_time[3][0][1];
		send_data[60]=mix_recipe_time[3][1][0];
		send_data[61]=mix_recipe_time[3][1][1];
		send_data[62]=mix_recipe_time[4][0][0];
		send_data[63]=mix_recipe_time[4][0][1];
		send_data[64]=mix_recipe_time[4][1][0];
		send_data[65]=mix_recipe_time[4][1][1];
		send_data[66]=mix_recipe_time[4][2][0];
		send_data[67]=mix_recipe_time[4][2][1];
		send_data[68]=0xFF;
		for(i=0;i<69;i++)
			{	
				UART0_Send_Byte(send_data[i]);
			}
			SET_end=0;
		system_state = SYSTEM_STANDBY;
	
	}
	if(Clean_order==1)
	{
		send_data[0]=0xBB;//从机地址
		send_data[1]=0xB1;//状态位
		send_data[2]=0x00;
		send_data[3]=0x01;
		send_data[4]=0xFF;
		for(i=0;i<5;i++)
			{	
				UART0_Send_Byte(send_data[i]);
			}
		Clean_order=0;
	}
			//接收处理
	if(Rec_flag==1)       //检测主机是否有命令下达
	{
	 if(Rec_data[0] == 0xBB) {
		if(Rec_data[1]==0xA0)//按键灯的状态
		{
		if(Rec_data[2]>0||Rec_data[3]>0) 	 led_flash=1; else  led_flash=0;
		if(Rec_data[2]&0x01) led1_flash=1;  else  led1_flash=0;
		if(Rec_data[2]&0x02) led2_flash=1;  else  led2_flash=0;
		if(Rec_data[2]&0x04) led3_flash=1;  else  led3_flash=0;
		if(Rec_data[2]&0x08) led4_flash=1;  else  led4_flash=0;
		if(Rec_data[2]&0x10) led5_flash=1;  else  led5_flash=0;
		if(Rec_data[2]&0x20) led6_flash=1;  else  led6_flash=0;
		if(Rec_data[2]&0x40) led7_flash=1;  else  led7_flash=0;
		if(Rec_data[2]&0x80) led8_flash=1;  else  led8_flash=0;
		LED_wait=Rec_data[3];
		}
		if(led_flash==0)
		{
		//温度的读取
		if(Rec_data[1]==0xB0)
		{
			temp_hot=Rec_data[2];
			temp_cold=Rec_data[3];
			temp_cold1=Rec_data[4];
			hot_temp_state=Rec_data[5];
			cold_temp_state=Rec_data[6];
			water_low_flag=Rec_data[7];
			hot_temp_low=Rec_data[8];
			cold_temp_high=Rec_data[9];
		}
	}
		if(Rec_data[1]==0xC0)
		{
			heat_temp_upper=Rec_data[2];
			heat_temp_lower=Rec_data[3];
			cold_temp_upper=Rec_data[4];
			cold_temp_lower=Rec_data[5];
			cold1_temp_upper=Rec_data[6];
			cold1_temp_lower=Rec_data[7];
			powder_time[0]=Rec_data[8];
			powder_time[1]=Rec_data[9];
			powder_time[2]=Rec_data[10];
			powder_time[3]=Rec_data[11];
			powder_time[4]=Rec_data[12];
			powder_time[5]=Rec_data[13];
			powder_time[6]=Rec_data[14];
			powder_time[7]=Rec_data[15];
			water_time[0]=Rec_data[16];
			water_time[1]=Rec_data[17];
			water_time[2]=Rec_data[18];
			water_time[3]=Rec_data[19];
			water_time[4]=Rec_data[20];
			water_time[5]=Rec_data[21];
			water_time[6]=Rec_data[22];
			water_time[7]=Rec_data[23];
			machine_settings[0]=Rec_data[24];
			machine_settings[1]=Rec_data[25];
			machine_settings[2]=Rec_data[26];
			machine_settings[3]=Rec_data[27];
			machine_settings[4]=Rec_data[28];
			machine_settings[5]=Rec_data[29];
			machine_settings[6]=Rec_data[30];
			machine_settings[7]=Rec_data[31];
			machine_settings[8]=Rec_data[32];
			machine_settings[9]=Rec_data[33];
			machine_settings[10]=Rec_data[34];
			machine_settings[11]=Rec_data[35];
			machine_settings[12]=Rec_data[36];
			machine_settings[13]=Rec_data[37];
			machine_settings[14]=Rec_data[38];
			machine_settings[15]=Rec_data[39];
			machine_settings[16]=Rec_data[40];
			machine_settings[17]=Rec_data[41];
			machine_settings[18]=Rec_data[42];
			machine_settings[19]=Rec_data[43];
			machine_settings[20]=Rec_data[44];
			machine_settings[21]=Rec_data[45];
			mix_recipe_time[0][0][0]=Rec_data[46];
			mix_recipe_time[0][0][1]=Rec_data[47];
			mix_recipe_time[0][1][0]=Rec_data[48];
			mix_recipe_time[0][1][1]=Rec_data[49];
			mix_recipe_time[1][0][0]=Rec_data[50];
			mix_recipe_time[1][0][1]=Rec_data[51];
			mix_recipe_time[1][1][0]=Rec_data[52];
			mix_recipe_time[1][1][1]=Rec_data[53];
			mix_recipe_time[2][0][0]=Rec_data[54];
			mix_recipe_time[2][0][1]=Rec_data[55];
			mix_recipe_time[2][1][0]=Rec_data[56];
			mix_recipe_time[2][1][1]=Rec_data[57];
			mix_recipe_time[3][0][0]=Rec_data[58];
			mix_recipe_time[3][0][1]=Rec_data[59];
			mix_recipe_time[3][1][0]=Rec_data[60];
			mix_recipe_time[3][1][1]=Rec_data[61];
			mix_recipe_time[4][0][0]=Rec_data[62];
			mix_recipe_time[4][0][1]=Rec_data[63];
			mix_recipe_time[4][1][0]=Rec_data[64];
			mix_recipe_time[4][1][1]=Rec_data[65];
			mix_recipe_time[4][2][0]=Rec_data[66];
			mix_recipe_time[4][2][1]=Rec_data[67];
			if(machine_settings[0]){password_locked = 1;}else{password_locked=0;}
			if(machine_settings[2]){
				Clean_order=1;
				system_state = SYSTEM_CLEANING;
				clean_display_updated  = 0;
			}
		}
		if(Rec_data[1]==0xB1&&Rec_data[3]==0x01)
		{
				led10_flash = 0;  // 清洗结束，LED10常亮
				system_state = SYSTEM_STANDBY;
				display_updated=0;
		}
}
		Rec_flag=0;
		UART_count = 0;  // 重置计数
	
}

	
	
}	
void KEY_SCAN(void)
{
		static uchar last_key_state = 0;
    static uchar debounce_counter = 0;
	 uchar new_key_state = 0;
	if (GET_PA2) {
        new_key_state = KEY_HEAT1;
    } else if (GET_PA3) {
        new_key_state = KEY_COLD1;
    } else if (GET_PA4) {
        new_key_state = KEY_HEAT2;
    } else if (GET_PC1) {
        new_key_state = KEY_COLD2;
    } else if (GET_PB2) {
        new_key_state = KEY_HEAT3;
    } else if (GET_PB1) {
        new_key_state = KEY_COLD3;
    } else if (GET_PB0) {
        new_key_state = KEY_HEAT4;
		}else if  (GET_PC7) {
				new_key_state = KEY_COLD4;
		}else if(GET_PD2){
				new_key_state = KEY_HEAT5;
		}else if(GET_PD3){
				new_key_state = KEY_COLD5;
		}else if(GET_PD1){
				new_key_state = KEY_HEAT6;
		}else if(GET_PD4){
				new_key_state = KEY_COLD6;
		}else if(GET_PC3){
				new_key_state = CLEAN_START;
		}
		else {
        new_key_state = 0; // 没有按键按下
				IsTouch = 0;
				keys_data = 0;
				keys_data1 = 0;
				send_once=0;
				number_data[0]=0;
				number_data[1]=0;
				number_data[2]=0;
				number_data[3]=0;
				number_data[4]=0;
				number_data[5]=0;
				number_data[6]=0;
				number_data[7]=0;
    }
		  // 防抖处理
    if (new_key_state == last_key_state) {
        if (debounce_counter < DEBOUNCE_THRESHOLD) {
            debounce_counter++;
        } else {
            // 状态稳定，更新按键值
            Key_Data = new_key_state;
        }
    } else {
        debounce_counter = 0;
        last_key_state = new_key_state;
    }

	
}
void KeyProcessHandler(void)
{
    uchar currentKey = Key_Data;  // 获取当前按键值
    uchar edge = 0;
	 if (keyHandler.lastState != currentKey) {
        edge = 1; // 状态变化，检测到边缘
        keyHandler.lastState = currentKey;
    }

    switch (keyHandler.state) {
        case KEY_STATE_IDLE:
            if (currentKey != 0 && edge) {
                // 有按键按下
                keyHandler.keyValue = currentKey;
                keyHandler.state = KEY_STATE_PRESSED;
                keyHandler.pressTime = 0;
								Current_Key = currentKey;
                Key_Event = KEY_EVENT_NONE;
            }
            break;
            
        case KEY_STATE_PRESSED:
            if (currentKey == keyHandler.keyValue) {
                // 按键仍按住
                keyHandler.pressTime++;
                
                // 检查是否达到长按时间
                if (keyHandler.pressTime >= keyHandler.longPressTime) {
                    keyHandler.state = KEY_STATE_LONG;
										Key_Event = KEY_EVENT_LONG;
                    HandleLongPressStart(keyHandler.keyValue); // 长按开始
                }
            } else if (currentKey == 0&& edge) {
                // 按键已释放，判断为短按
                keyHandler.state = KEY_STATE_SHORT;
								Key_Event = KEY_EVENT_SHORT;
                HandleShortPress(keyHandler.keyValue);
            } else {
                // 按下其他键，重置状态
                keyHandler.state = KEY_STATE_IDLE;
            }
            break;
            
        case KEY_STATE_LONG:
            if (currentKey == 0&& edge) {
                // 长按键释放
                keyHandler.state = KEY_STATE_IDLE;
                HandleLongPressRelease(keyHandler.keyValue); // 长按释放
							  Key_Event = KEY_EVENT_NONE;
            } else if (currentKey != keyHandler.keyValue) {
                // 按下其他键，重置状态
                keyHandler.state = KEY_STATE_IDLE;
                HandleLongPressRelease(keyHandler.keyValue); // 长按释放
								Key_Event = KEY_EVENT_NONE;
            }
            // 仍然按住同一按键，保持KEY_STATE_LONG状态，不做任何处理
            break;
            
        case KEY_STATE_SHORT:
            // 等待按键完全释放
            if (currentKey == 0) {
                keyHandler.state = KEY_STATE_IDLE;
            } else if (currentKey != keyHandler.keyValue) {
                // 按下其他键，重置状态
                keyHandler.state = KEY_STATE_IDLE;
								Key_Event = KEY_EVENT_NONE;
            }
            break;
    }
}
/****************************************************************
//函数名：bit IsKeyShortPressed(uchar key)
//功  能：检查指定按键是否短按
//参  数：key - 要检查的按键
//返回值：1-是短按，0-不是短按
****************************************************************/
bit IsKeyShortPressed(uchar key)
{
    if (Key_Event == KEY_EVENT_SHORT && Current_Key == key) {
        Key_Event = KEY_EVENT_NONE; // 清除事件
        return 1;
    }
    return 0;
}

/****************************************************************
//函数名：bit IsKeyLongPressed(uchar key)
//功  能：检查指定按键是否长按
//参  数：key - 要检查的按键
//返回值：1-是长按，0-不是长按
****************************************************************/
bit IsKeyLongPressed(uchar key)
{
    if (Key_Event == KEY_EVENT_LONG && Current_Key == key) {
        Key_Event = KEY_EVENT_NONE; // 清除事件
        return 1;
    }
    return 0;
}

/****************************************************************
//函数名：bit IsKeyPressed(uchar key)
//功  能：检查指定按键是否按下（当前状态）
//参  数：key - 要检查的按键
//返回值：1-按下，0-未按下
****************************************************************/
bit IsKeyPressed(uchar key)
{
    return (Key_Data == key);
}
// 原有的按键处理函数（简化）
void HandleShortPress(uchar keyValue)
{
    // 具体的按键处理现在在 ProcessSystemState 中根据状态处理
}

void HandleLongPressStart(uchar keyValue)
{
    // 具体的按键处理现在在 ProcessSystemState 中根据状态处理
	  if (system_state == SYSTEM_SETTING) {
        // 在设置状态中，记录长按的按键
        if (keyValue == KEY_COLD1 || keyValue == KEY_HEAT1) {
            long_press_active = 1;
            long_press_key = keyValue;
            long_press_counter = 0;
            
            // 立即执行一次加减操作
            if (keyValue == KEY_HEAT1) {
                ChangeSettingValue(1);  // 增加
            } else if (keyValue == KEY_COLD1) {
                ChangeSettingValue(0);  // 减少
            }
        }
    }
}

void HandleLongPressRelease(uchar keyValue)
{
    // 释放处理
	if (long_press_active && long_press_key == keyValue) {
        long_press_active = 0;
        long_press_key = 0;
        long_press_counter = 0;
    }
}
// 添加长按持续处理函数
void HandleLongPressContinuous(void)
{
    if (long_press_active && system_state == SYSTEM_SETTING) {
        long_press_counter++;
        
        // 每LONG_PRESS_INTERVAL次调用执行一次加减操作
        if (long_press_counter >= LONG_PRESS_INTERVAL) {
            long_press_counter = 0;
            
            if (long_press_key == KEY_HEAT1) {
                ChangeSettingValue(1);  // 持续增加
            } else if (long_press_key == KEY_COLD1) {
                ChangeSettingValue(0);  // 持续减少
            }
        }
    }
}
void sys_chose(void)
{
	    switch(system_state) {
        case SYSTEM_STANDBY:
            HandleStandbyState();
            break;
        case SYSTEM_SETTING:
            HandleSettingState();
            break;
        case SYSTEM_ALARM:
           // HandleAlarmState();
            break;
        case SYSTEM_PASSWORD:
            HandlePasswordState();
				break;
				case SYSTEM_CLEANING:
						HandleCleanState();
            break;
    }
}
//待机状态显示和处理
void HandleStandbyState(void)
{//			uchar i;
	  // 检查温度是否有变化

    if (!display_updated || 
				water_low_flag!=last_water_low_flag||
				cold_temp_high!=last_cold_temp_high
			) {
        
        // 温度有变化，更新显示
        OLED_Clear(0);
//        GUI_ShowCHinese(32, 0, 16, "欢迎使用", 1);
					GUI_ShowString(32, 0, "Welcome", 16, 1);
        if(water_low_flag)
				{
					//GUI_ShowCHinese(0, 2, 16, "缺水", 1);
					GUI_ShowString(0, 2, "LowWater", 16, 1);
				}else{
					GUI_ShowString(0, 2,"        ",16, 1);
				}

				if(cold_temp_high)
				{
					GUI_ShowString(64, 2,"HighTemp",16, 1);
				}else{
					GUI_ShowString(64, 2,"        ",16, 1);
				}
				last_water_low_flag=water_low_flag;
				last_cold_temp_high=cold_temp_high;
        display_updated = 1;
    }
	if(IsKeyShortPressed(KEY_HEAT1))
	{
				keys_data = 0x01;			//按键值
				IsTouch = 1;				//按键标志位：1按下；0无动作
				if(machine_settings[1])
			{		
				if(sold_cups[0]>0)
				{
				sold_cups[0]=sold_cups[0]-1;
			}
				if(sold_cups[0]==0)
			{
					if(last_cup_made_flag[0] ==0)
					{
						last_cup_made_flag[0] =1;
					}else
					{
						last_cup_made_flag[0] =2;
					}
			}
		}
		}
		else if(IsKeyShortPressed(KEY_COLD1)) {
					keys_data = 0x02;
					IsTouch = 1;
					if(machine_settings[1])
				{
					if(sold_cups[1]>0)
					{
					sold_cups[1] = sold_cups[1] - 1;
					}
			if(sold_cups[1]==0)
			{
					if(last_cup_made_flag[1] ==0)
					{
						last_cup_made_flag[1] =1;
					}else
					{
						last_cup_made_flag[1] =2;
					}
			}
			}
			}
		else if(IsKeyShortPressed(KEY_HEAT2)) {
					keys_data = 0x04;
					IsTouch = 1;
				if(machine_settings[1])
				{
					if(sold_cups[2]>0)
					{sold_cups[2] = sold_cups[2] -1;
				}
	if(sold_cups[2]==0)
			{
					if(last_cup_made_flag[2] ==0)
					{
						last_cup_made_flag[2] =1;
					}else
					{
						last_cup_made_flag[2] =2;
					}
			}				
				}
		}
		else if(IsKeyShortPressed(KEY_COLD2)) {
					keys_data = 0x08;
					IsTouch = 1;
					if(machine_settings[1])
						{
							if(sold_cups[3]>0)
					{
						sold_cups[3] = sold_cups[3] - 1;
					}
				if(sold_cups[3]==0)
			{
					if(last_cup_made_flag[3] ==0)
					{
						last_cup_made_flag[3] =1;
					}else
					{
						last_cup_made_flag[3] =2;
					}
			}					
						}	
					}
		
		else if(IsKeyShortPressed(KEY_HEAT3)) {
					keys_data = 0x10;
					IsTouch = 1;
				if(machine_settings[1])
						{
							if(sold_cups[4]>0)
							{
							sold_cups[4] = sold_cups[4] - 1;
						}
				if(sold_cups[4]==0)
			{
					if(last_cup_made_flag[4] ==0)
					{
						last_cup_made_flag[4] =1;
					}else
					{
						last_cup_made_flag[4] =2;
					}
			}						
					}
		}
		else if(IsKeyShortPressed(KEY_COLD3)) {
					keys_data1 = 0x01;
					IsTouch = 1;
				if(machine_settings[1])
				{		
					if(sold_cups[5]>0)
					{
					sold_cups[5] = sold_cups[5] - 1;
				}
				if(sold_cups[5]==0)
			{
					if(last_cup_made_flag[5] ==0)
					{
						last_cup_made_flag[5] =1;
					}else
					{
						last_cup_made_flag[5] =2;
					}
			}		
			}	
		}
		else if(IsKeyShortPressed(KEY_HEAT4)) {
					keys_data1 = 0x02;
					IsTouch = 1;
				if(machine_settings[1])
				{
					if(sold_cups[6]>0)
					{
						sold_cups[6] = sold_cups[6] - 1;
				}		
					if(sold_cups[6]==0)
			{
					if(last_cup_made_flag[6] ==0)
					{
						last_cup_made_flag[6] =1;
					}else
					{
						last_cup_made_flag[6] =2;
					}
			}
}		
		}
		else if(IsKeyShortPressed(KEY_COLD4)) {
					keys_data1 = 0x04;
					IsTouch = 1;
					if(machine_settings[1])
				{
					if(sold_cups[7]>0)
					{
						sold_cups[7] = sold_cups[7] - 1;
				}	
				if(sold_cups[7]==0)
			{
					if(last_cup_made_flag[7] ==0)
					{
						last_cup_made_flag[7] =1;
					}else
					{
						last_cup_made_flag[7] =2;
					}
			}
}
		}
		else if(IsKeyShortPressed(KEY_HEAT5)){
				keys_data1 = 0x08;
					IsTouch = 1;
		}
		else if(IsKeyShortPressed(KEY_COLD5)){
				keys_data1 = 0x10;
					IsTouch = 1;
		}


	  if(IsKeyLongPressed(CLEAN_START)&&led_flash==0) {
                // 热1长按 - 进入设置模式
			if(machine_settings[0]&& !unlocked)
			{
        system_state = SYSTEM_PASSWORD;
        display_updated = 0;
				password_displayed=0;
				password_input_mode = 1;
				password_index = 0;
				password_timeout_counter=0;
				memset(password_input, 0, PASSWORD_LENGTH);
				ui_show_result = 0;  // 清除显示结果标志
			}else{
					setting_sub_state=SETTING_COLD_TEMP;
					setting_sub_index = SET_COLD_TEMP_UPPER;
					system_state = SYSTEM_SETTING;
					ResetAllDisplayFlags();
					OLED_Clear(0);
					setting_display_updated = 0;  // 强制重新绘制
          setting_mode_exited = 1;      // 设置退出标志，确保完全重绘
			}

    }
	 else if(IsKeyShortPressed(CLEAN_START)&&led_flash==0) {
		 if (!machine_settings[0] || unlocked) {  // 密码功能关闭或已解锁
				Clean_order=1;
				system_state = SYSTEM_CLEANING;
				clean_display_updated  = 0;
				}
    }
	}

void HandleSettingState(void)
{		
	if(IsKeyShortPressed(CLEAN_START)) {
		 if(setting_sub_state == SETTING_COLD_TEMP) {
            setting_sub_state = SETTING_COLD1_TEMP;
            setting_sub_index = SET_COLD1_TEMP_UPPER;
        } else if(setting_sub_state == SETTING_COLD1_TEMP) {
            setting_sub_state = SETTING_HEAT1_SETTING;
            setting_sub_index = SET_POWDER;
        }else if(setting_sub_state == SETTING_HEAT1_SETTING) {
            setting_sub_state = SETTING_COLD1_SETTING;
            setting_sub_index = SET_POWDER1;
        }else if(setting_sub_state == SETTING_COLD1_SETTING) {
            setting_sub_state = SETTING_HEAT2_SETTING;
            setting_sub_index = SET_POWDER2;
        }else if(setting_sub_state == SETTING_HEAT2_SETTING) {
            setting_sub_state = SETTING_COLD2_SETTING;
            setting_sub_index = SET_POWDER3;
        }else if(setting_sub_state == SETTING_COLD2_SETTING) {
            setting_sub_state = SETTING_HEAT3_SETTING;
            setting_sub_index = SET_POWDER4;
        }else if(setting_sub_state == SETTING_HEAT3_SETTING) {
            setting_sub_state = SETTING_MIX1_CH1;
            setting_sub_index = SET_MIX1_CH1_MAIN;
				}else if(setting_sub_state == SETTING_MIX1_CH1) {
            setting_sub_state = SETTING_MIX2_CH1;     // 1混2设置
            setting_sub_index = SET_MIX2_CH1_MAIN;
        } else if(setting_sub_state == SETTING_MIX2_CH1) {
            setting_sub_state = SETTING_MIX1_CH2;     // 2混1设置
            setting_sub_index = SET_MIX1_CH2_MAIN;
        } else if(setting_sub_state == SETTING_MIX1_CH2) {
            setting_sub_state = SETTING_MIX2_CH2;     // 2混2设置
            setting_sub_index = SET_MIX2_CH2_MAIN;
        } else if(setting_sub_state == SETTING_MIX2_CH2) {
            setting_sub_state = SETTING_MIX1_CH3;     // 3混1设置
            setting_sub_index = SET_MIX1_CH3_MAIN;
        } else if(setting_sub_state == SETTING_MIX1_CH3) {
            setting_sub_state = SETTING_MIX2_CH3;     // 3混2设置
            setting_sub_index = SET_MIX2_CH3_MAIN;
        } else if(setting_sub_state == SETTING_MIX2_CH3) {
            setting_sub_state = SETTING_MIX1_CH4;     // 4混1设置
            setting_sub_index = SET_MIX1_CH4_MAIN;
        } else if(setting_sub_state == SETTING_MIX1_CH4) {
            setting_sub_state = SETTING_MIX2_CH4;     // 4混2设置
            setting_sub_index = SET_MIX2_CH4_MAIN;
        } else if(setting_sub_state == SETTING_MIX2_CH4) {
            setting_sub_state = SETTING_MIX1_CH5;     // 5混1设置
            setting_sub_index = SET_MIX1_CH5_MAIN;
        } else if(setting_sub_state == SETTING_MIX1_CH5) {
            setting_sub_state = SETTING_MIX2_CH5;     // 5混2设置
            setting_sub_index = SET_MIX2_CH5_MAIN;
        } else if(setting_sub_state == SETTING_MIX2_CH5) {
            setting_sub_state = SETTING_MIX3_CH5;     // 5混3设置
            setting_sub_index = SET_MIX3_CH5_MAIN;
        }else if(setting_sub_state == SETTING_MIX3_CH5) {
//            setting_sub_state = MACHINE_SETTINGS_PAGE1;  // 新增机器设置
//            setting_sub_index = SET_PASSWORD_FUNC;
//        } else if(setting_sub_state == MACHINE_SETTINGS_PAGE1) {
            setting_sub_state = SETTING_COLD_TEMP;
            setting_sub_index = SET_COLD_TEMP_UPPER;
        }
				else {
						setting_sub_state = SETTING_COLD_TEMP;
						setting_sub_index = SET_COLD_TEMP_UPPER;
            }
						  setting_display_updated = 0;  // 状态改变，需要刷新
      }
	
	else if(IsKeyShortPressed(KEY_HEAT1)) {
			// 冷1短按 - 增加参数值
		    if (!long_press_active) {  // 确保不是长按触发
            ChangeSettingValue(1);
            setting_display_updated = 0;
        }

	}
	else if(IsKeyShortPressed(KEY_COLD1)) {
			// 热2短按 - 减少参数值
			   if (!long_press_active) {  // 确保不是长按触发
            ChangeSettingValue(0);
            setting_display_updated = 0;
        }
	}
	else if(IsKeyShortPressed(KEY_HEAT2)) {
				switch(setting_sub_state) {
//            case SETTING_HEAT_TEMP:
//                // 在热水温度上限和下限之间切换
//                if(setting_sub_index == SET_HEAT_TEMP_UPPER) {
//                    setting_sub_index = SET_HEAT_TEMP_LOWER;
//                } else {
//                    setting_sub_index = SET_HEAT_TEMP_UPPER;
//                }
//                break;
            case SETTING_COLD_TEMP:
                // 在冷水温度上限和下限之间切换
                if(setting_sub_index == SET_COLD_TEMP_UPPER) {
                    setting_sub_index = SET_COLD_TEMP_LOWER;
                } else {
                    setting_sub_index = SET_COLD_TEMP_UPPER;
                }
                break;
						 case SETTING_COLD1_TEMP:
                // 在冷水温度上限和下限之间切换
                if(setting_sub_index == SET_COLD1_TEMP_UPPER) {
                    setting_sub_index = SET_COLD1_TEMP_LOWER;
                } else {
                    setting_sub_index = SET_COLD1_TEMP_UPPER;
                }
                break;
            case SETTING_HEAT1_SETTING:
                // 在1热设置的各个子项之间循环切换
                setting_sub_index++;
                if(setting_sub_index > SET_WATER) {
                    setting_sub_index = SET_POWDER;
                }
                break;
					  case SETTING_COLD1_SETTING:
                // 在1热设置的各个子项之间循环切换
                setting_sub_index++;
                if(setting_sub_index > SET_WATER1) {
                    setting_sub_index = SET_POWDER1;
                }
                break;
					  case SETTING_HEAT2_SETTING:
                // 在1热设置的各个子项之间循环切换
                setting_sub_index++;
                if(setting_sub_index > SET_WATER2) {
                    setting_sub_index = SET_POWDER2;
                }
                break;
						case SETTING_COLD2_SETTING:
                // 在1热设置的各个子项之间循环切换
                setting_sub_index++;
                if(setting_sub_index > SET_WATER3) {
                    setting_sub_index = SET_POWDER3;
                }
                break;
						case SETTING_HEAT3_SETTING:
                // 在1热设置的各个子项之间循环切换
                setting_sub_index++;
                if(setting_sub_index > SET_WATER4) {
                    setting_sub_index = SET_POWDER4;
                }
                break;
					case SETTING_MIX1_CH1:
                if (setting_sub_index == SET_MIX1_CH1_MAIN) {
                    setting_sub_index = SET_MIX1_CH1_AUX;
                } else {
                    setting_sub_index = SET_MIX1_CH1_MAIN;
                }
                break;
            case SETTING_MIX2_CH1:
                if (setting_sub_index == SET_MIX2_CH1_MAIN) {
                    setting_sub_index = SET_MIX2_CH1_AUX;
                } else {
                    setting_sub_index = SET_MIX2_CH1_MAIN;
                }
                break;
            case SETTING_MIX1_CH2:
                if (setting_sub_index == SET_MIX1_CH2_MAIN) {
                    setting_sub_index = SET_MIX1_CH2_AUX;
                } else {
                    setting_sub_index = SET_MIX1_CH2_MAIN;
                }
                break;
            case SETTING_MIX2_CH2:
                if (setting_sub_index == SET_MIX2_CH2_MAIN) {
                    setting_sub_index = SET_MIX2_CH2_AUX;
                } else {
                    setting_sub_index = SET_MIX2_CH2_MAIN;
                }
                break;
            case SETTING_MIX1_CH3:
                if (setting_sub_index == SET_MIX1_CH3_MAIN) {
                    setting_sub_index = SET_MIX1_CH3_AUX;
                } else {
                    setting_sub_index = SET_MIX1_CH3_MAIN;
                }
                break;
            case SETTING_MIX2_CH3:
                if (setting_sub_index == SET_MIX2_CH3_MAIN) {
                    setting_sub_index = SET_MIX2_CH3_AUX;
                } else {
                    setting_sub_index = SET_MIX2_CH3_MAIN;
                }
                break;
            case SETTING_MIX1_CH4:
                if (setting_sub_index == SET_MIX1_CH4_MAIN) {
                    setting_sub_index = SET_MIX1_CH4_AUX;
                } else {
                    setting_sub_index = SET_MIX1_CH4_MAIN;
                }
                break;
            case SETTING_MIX2_CH4:
                if (setting_sub_index == SET_MIX2_CH4_MAIN) {
                    setting_sub_index = SET_MIX2_CH4_AUX;
                } else {
                    setting_sub_index = SET_MIX2_CH4_MAIN;
                }
                break;
            case SETTING_MIX1_CH5:
                if (setting_sub_index == SET_MIX1_CH5_MAIN) {
                    setting_sub_index = SET_MIX1_CH5_AUX;
                } else {
                    setting_sub_index = SET_MIX1_CH5_MAIN;
                }
                break;
            case SETTING_MIX2_CH5:
                if (setting_sub_index == SET_MIX2_CH5_MAIN) {
                    setting_sub_index = SET_MIX2_CH5_AUX;
                } else {
                    setting_sub_index = SET_MIX2_CH5_MAIN;
                }
                break;
            case SETTING_MIX3_CH5:
                if (setting_sub_index == SET_MIX3_CH5_MAIN) {
                    setting_sub_index = SET_MIX3_CH5_AUX;
                } else {
                    setting_sub_index = SET_MIX3_CH5_MAIN;
                }
                break;


        }
				 setting_display_updated = 0;  // 索引改变，需要刷新
    }
	else if(IsKeyLongPressed(CLEAN_START)) {
        // 热1长按 - 退出设置模式
        system_state = SYSTEM_STANDBY;
        setting_sub_state = 0xFF;
        setting_sub_index = 0xFF;
				display_updated = 0;  // 强制刷新待机界面显示
				ResetAllDisplayFlags();
				SET_end=1;
				OLED_Clear(0);
    }
	  UpdateSettingDisplay();
}
//void HandlePasswordState(void)
//{
//	static unsigned long last_password_timeout_counter=0;
//	    // 清除非冷5键的按键事件，防止密码超时后误触发
//    if (Key_Event != KEY_EVENT_NONE && Current_Key != KEY_COLD5) {
//        Key_Event = KEY_EVENT_NONE;  // 清除按键事件
//        Current_Key = 0;              // 清除当前按键
//    }
//   // 超时处理
//    password_timeout_counter++;
//    if (password_timeout_counter >= PASSWORD_TIMEOUT) {
//        // 30秒超时，返回待机状态
//        system_state = SYSTEM_STANDBY;
//        display_updated = 0;
//				ResetAllDisplayFlags();
//			Key_Event = KEY_EVENT_NONE;
//        Current_Key = 0;
//        OLED_Clear(0);
//       
//    }
//		 if (!display_updated || 
//				water_low_flag!=last_water_low_flag||
//				cold_temp_high!=last_cold_temp_high||
//				sold_cups[1] != last_sold_cups[1] ||
//        sold_cups[3] != last_sold_cups[3] ||
//        sold_cups[5] != last_sold_cups[5] ||
//        sold_cups[7] != last_sold_cups[7]) {
//        
//        // 温度有变化，更新显示
//        OLED_Clear(0);
////        GUI_ShowCHinese(32, 0, 16, "欢迎使用", 1);
//					GUI_ShowString(32, 0, "Welcome", 16, 1);
////				GUI_ShowString(96, 0, "      ", 16, 1);  // 预留2位数字空间
////        GUI_ShowNum(96, 0, password_timeout_counter, 4, 16, 1);  // 显示初始倒计时
//        if(water_low_flag)
//				{
//					//GUI_ShowCHinese(0, 2, 16, "缺水", 1);
//					GUI_ShowString(0, 2, "LowWater", 16, 1);
//				}else{
//					GUI_ShowString(0, 2,"        ",16, 1);
//				}

//				if(cold_temp_high)
//				{
//					GUI_ShowString(64, 2,"HighTemp",16, 1);
//				}else{
//					GUI_ShowString(64, 2,"        ",16, 1);
//				}
//	
//			if(machine_settings[1])
//			{
//       if((sold_cups[1]<=5&&sold_cups[1]>0))
//			 {
//				 GUI_ShowString(0, 4, "C1", 16, 1);
////				 GUI_ShowCHinese(24,4,16,"缺料",1);
//				 GUI_ShowString(16, 4, "Lack", 16, 1);
//			 }
//				else if(sold_cups[1]==0)
//				{
//					GUI_ShowString(0, 4, "C1", 16, 1);
////					GUI_ShowCHinese(24,4,16,"售罄",1);
//					 GUI_ShowString(16, 4, "Soldout", 8, 1);
//				}
//				else{
//					GUI_ShowString(0, 4,"       ",16, 1);
//				}
//			   if((sold_cups[3]<=5&&sold_cups[3]>0))
//			 {
//				 GUI_ShowString(64, 4, "C2", 16, 1);
////				 GUI_ShowCHinese(88,4,16,"缺料",1);
//				  GUI_ShowString(80, 4, "Lack", 16, 1);
//			 }else if(sold_cups[3]==0)
//				{
//					GUI_ShowString(64, 4, "C2", 16, 1);
////					GUI_ShowCHinese(88,4,16,"售罄",1);
//					GUI_ShowString(80, 4, "Soldout", 8, 1);
//				}	else{
//					GUI_ShowString(64, 4,"       ",16, 1);
//				}
////        // 第3行：冷3, 冷4
//				  if((sold_cups[5]<=5&&sold_cups[5]>0))
//			 {
//				GUI_ShowString(0, 6, "C3", 16, 1);
////				 GUI_ShowCHinese(24,6,16,"缺料",1);
//				  GUI_ShowString(16, 6, "Lack", 16, 1);
//			 }else if(sold_cups[5]==0)
//				{
//					GUI_ShowString(0, 6, "C3", 16, 1);
////					GUI_ShowCHinese(24,6,16,"售罄",1);
//					GUI_ShowString(16, 6, "Soldout", 8, 1);
//				}	else{
//					GUI_ShowString(0, 6,"       ",16, 1);
//				}
//				
//				  if((sold_cups[7]<=5&&sold_cups[7]>0))
//				{
//					GUI_ShowString(64, 6, "C4", 16, 1);
////					GUI_ShowCHinese(88,6,16,"缺料",1);
//					 GUI_ShowString(80, 6, "Lack", 16, 1);
//					}else if(sold_cups[7]==0)
//				{
//					GUI_ShowString(64, 6, "C4", 16, 1);
////					GUI_ShowCHinese(88,6,16,"售罄",1);
//					GUI_ShowString(80, 6, "Soldout", 8, 1);
//				}	else{
//					GUI_ShowString(64, 6,"       ",16, 1);
//				}
//			}
//			else
//			{
//				GUI_ShowString(0, 4,"       ",16, 1);
//				GUI_ShowString(64, 4,"       ",16, 1);
//				GUI_ShowString(0, 6,"       ",16, 1);
//				GUI_ShowString(64, 6,"       ",16, 1);
//			}
//				last_water_low_flag=water_low_flag;
//				last_cold_temp_high=cold_temp_high;
//				last_sold_cups[1] = sold_cups[1];
//        last_sold_cups[3] = sold_cups[3];
//        last_sold_cups[5] = sold_cups[5];
//        last_sold_cups[7] = sold_cups[7];
//        display_updated = 1;
//    }
////		if(last_password_timeout_counter!=password_timeout_counter)
////		{
////			GUI_ShowNum_Direct(96, 0, 0, 4, 16, 0);  // 反色清除旧数字
////      GUI_ShowNum_Direct(96, 0, password_timeout_counter, 4, 16, 1);  // 绘制新数字
////			last_password_timeout_counter=password_timeout_counter;
////		}
//		 if (IsKeyLongPressed(KEY_COLD5))
//		 {
//					setting_sub_state=SETTING_COLD_TEMP;
//					setting_sub_index = SET_COLD_TEMP_UPPER;
//					system_state = SYSTEM_SETTING;
//					ResetAllDisplayFlags();
//					OLED_Clear(0);
//					setting_display_updated = 0;  // 强制重新绘制
//          setting_mode_exited = 1;      // 设置退出标志，确保完全重绘
//		 } else if(IsKeyShortPressed(KEY_COLD5)) {
//				Clean_order=1;
//				system_state = SYSTEM_CLEANING;
//				clean_display_updated  = 0;
//				
//    }else
//		{
//			
//		}
//}
// 修改 HandlePasswordState 函数
void HandlePasswordState(void)
{
	
		// 处理数字键输入
	uchar pressed_key = 0;
	// 如果正在显示结果，不需要处理按键
	if (ui_show_result) {
		// 显示结果（已经在定时器中控制返回）
		return;
	}
	
	// 初始化密码输入界面
	if (!password_displayed) {
		OLED_Clear(0);
		GUI_ShowString(32, 2, "Password", 16, 1);
		GUI_ShowString(8, 4, "- - -", 16, 1);  // 初始显示四个减号
		password_displayed = 1;
		password_timeout_timer = 0;  // 重置超时计时器
	}
	

	
	if (IsKeyShortPressed(KEY_COLD1)) {
		pressed_key = 2;
	} else if (IsKeyShortPressed(KEY_COLD2)) {
		pressed_key = 4;
	} else if (IsKeyShortPressed(KEY_COLD3)) {
		pressed_key = 6;
	} else if (IsKeyShortPressed(KEY_COLD4)) {
		pressed_key = 8;
	} else if (IsKeyShortPressed(KEY_HEAT1)) {
		pressed_key = 1;
	} else if (IsKeyShortPressed(KEY_HEAT2)) {
		pressed_key = 3;
	} else if (IsKeyShortPressed(KEY_HEAT3)) {
		pressed_key = 5;
	} else if (IsKeyShortPressed(KEY_HEAT4)) {
		pressed_key = 7;
	}
	
	if (pressed_key > 0 && password_index < PASSWORD_LENGTH) {
		password_input[password_index] = pressed_key;
		
		// 在对应位置显示星号
		GUI_ShowString(8 + password_index * 16, 4, "*", 16, 1);
		
		password_index++;
		
		// 如果输入了四位密码，立即验证
		if (password_index == PASSWORD_LENGTH) {
			// 验证密码
			bit correct = 1;
			uchar i;
			for (i = 0; i < PASSWORD_LENGTH; i++) {
				if (password_input[i] != preset_password[i]) {
					correct = 0;
					break;
				}
			}
			
			if (correct) {
				// 密码正确，解锁
				unlocked = 1;
				unlock_timer = 0;
				password_input_mode = 0;
				ui_result_correct = 1;
				
				// 显示成功信息
				OLED_Clear(0);
				GUI_ShowString(32, 2, "Correct", 16, 1);
			} else {
				// 密码错误，保持锁定
				ui_result_correct = 0;
				
				// 显示错误信息
				OLED_Clear(0);
				GUI_ShowString(32, 2, "Wrong", 16, 1);
			}
			
			// 启动结果显示计时
			ui_show_result = 1;
			ui_result_timer = 0;
		}
	}
	

}
void HandleCleanState(void)
{
    // 初始化显示
    if (!clean_display_updated) {
        OLED_Clear(0);
//        GUI_ShowCHinese(32, 2, 16, "清洗中", 1);  // 显示"清洗中"
			GUI_ShowString(32, 2, "Cleaning", 16, 1);
        clean_display_updated  = 1;
			 led10_flash = 1;  // 进入清洗状态时设置LED10闪烁
		clean_counter=0;
		clean_step=0;
    }
		
		
}
void ChangeSettingValue(uint change)
{
    switch(setting_sub_state) {
        case SETTING_HEAT_TEMP:
            if(setting_sub_index == SET_HEAT_TEMP_UPPER) {
                if(change > 0) {
                    // 增加
                    if(heat_temp_upper < 99) heat_temp_upper++;
                } else {
                    // 减少 - 添加更严格的边界检查
                    if(heat_temp_upper > heat_temp_lower + 1) {
                        heat_temp_upper--;
                    } else if(heat_temp_upper > 0) {
                        heat_temp_upper = (heat_temp_lower > 0) ? heat_temp_lower : 1;
                    }
                }
            } else {
                // 下限设置
                if(change > 0) {
                    if(heat_temp_lower < heat_temp_upper - 1) {
                        heat_temp_lower++;
                    }
                } else {
                    if(heat_temp_lower > 0) {
                        heat_temp_lower--;
                    }
                }
            }
            break;
            
        case SETTING_COLD_TEMP:
            if(setting_sub_index == SET_COLD_TEMP_UPPER) {
                // 冷水温度上限
                if(change > 0) {
                    cold_temp_upper++;
                    if(cold_temp_upper > 99) cold_temp_upper = 99;
                } else {
                    if(cold_temp_upper > 0) {
                        cold_temp_upper--;
                        if(cold_temp_upper < cold_temp_lower) 
                            cold_temp_upper = cold_temp_lower;
                    }
                }
            } else {
                // 冷水温度下限
                if(change > 0) {
                    cold_temp_lower++;
                    if(cold_temp_lower > cold_temp_upper) 
                        cold_temp_lower = cold_temp_upper;
                } else {
                    if(cold_temp_lower > 0) {
                        cold_temp_lower--;
                    }
                }
            }
            break;
            
        case SETTING_COLD1_TEMP:
            if(setting_sub_index == SET_COLD1_TEMP_UPPER) {
                // 冷藏温度上限
                if(change > 0) {
                    cold1_temp_upper++;
                    if(cold1_temp_upper > 99) cold1_temp_upper = 99;
                } else {
                    if(cold1_temp_upper > 0) {
                        cold1_temp_upper--;
                        if(cold1_temp_upper < cold1_temp_lower) 
                            cold1_temp_upper = cold1_temp_lower;
                    }
                }
            } else {
                // 冷藏温度下限
                if(change > 0) {
                    cold1_temp_lower++;
                    if(cold1_temp_lower > cold1_temp_upper) 
                        cold1_temp_lower = cold1_temp_upper;
                } else {
                    if(cold1_temp_lower > 0) {
                        cold1_temp_lower--;
                    }
                }
            }
            break;
            
        case SETTING_HEAT1_SETTING:
            switch(setting_sub_index) {
                case SET_POWDER:
                    // 粉量设置
                    if(change > 0) {
                        powder_time[0]++;
                        if(powder_time[0] > 999) powder_time[0] = 999;
                    } else {
                        if(powder_time[0] > 0) {
                            powder_time[0]--;
                        }
                    }
                    break;
                case SET_WATER:
                    // 水量设置
                    if(change > 0) {
                        water_time[0]++;
                        if(water_time[0] > 999) water_time[0] = 999;
                    } else {
                        if(water_time[0] > 0) {
                            water_time[0]--;
                        }
                    }
                    break;

            }
						break;
        case SETTING_COLD1_SETTING:
            switch(setting_sub_index) {
                case SET_POWDER1:
                    // 粉量设置
                    if(change > 0) {
                        powder_time[1]++;
                        if(powder_time[1] > 999) powder_time[1] = 999;
                    } else {
                        if(powder_time[1] > 0) {
                            powder_time[1]--;
                        }
                }
                break;
            case SET_WATER1:
                    // 水量设置
                    if(change > 0) {
                        water_time[1]++;
                        if(water_time[1] > 999) water_time[1] = 999;
                    } else {
                        if(water_time[1] > 0) {
                            water_time[1]--;
                        }
                    }
                break;

            }
						break;
        case SETTING_HEAT2_SETTING:
            switch(setting_sub_index) {
                case SET_POWDER2:
                    // 粉量设置
                    if(change > 0) {
                        powder_time[2]++;
                        if(powder_time[2] > 999) powder_time[2] = 999;
                    } else {
                        if(powder_time[2] > 0) {
                            powder_time[2]--;
                        }
                    }
                break;
            case SET_WATER2:
                    // 水量设置
                    if(change > 0) {
                        water_time[2]++;
                        if(water_time[2] > 999) water_time[2] = 999;
                    } else {
                        if(water_time[2] > 0) {
                            water_time[2]--;
                        }
                    }
                break;

            }
						break;
        case SETTING_COLD2_SETTING:
            switch(setting_sub_index) {
                case SET_POWDER3:
                    // 粉量设置
                    if(change > 0) {
                        powder_time[3]++;
                        if(powder_time[3] > 999) powder_time[3] = 999;
                    } else {
                        if(powder_time[3] > 0) {
                            powder_time[3]--;
                        }
                    }
                break;
            case SET_WATER3:
                    // 水量设置
                    if(change > 0) {
                        water_time[3]++;
                        if(water_time[3] > 999) water_time[3] = 999;
                    } else {
                        if(water_time[3] > 0) {
                            water_time[3]--;
                        }
                    }
                break;

            }
						break;
        case SETTING_HEAT3_SETTING:
            switch(setting_sub_index) {
                case SET_POWDER4:
                    // 粉量设置
                    if(change > 0) {
                        powder_time[4]++;
                        if(powder_time[4] > 999) powder_time[4] = 999;
                    } else {
                        if(powder_time[4] > 0) {
                            powder_time[4]--;
                        }
                    }
                break;
            case SET_WATER4:
                    // 水量设置
                    if(change > 0) {
                        water_time[4]++;
                        if(water_time[4] > 999) water_time[4] = 999;
                    } else {
                        if(water_time[4] > 0) {
                            water_time[4]--;
                        }
                    }
                break;
									}
						break;
						case SETTING_MIX1_CH1:
						case SETTING_MIX2_CH1:
						case SETTING_MIX1_CH2:
						case SETTING_MIX2_CH2:
						case SETTING_MIX1_CH3:
						case SETTING_MIX2_CH3:
						case SETTING_MIX1_CH4:
						case SETTING_MIX2_CH4:
						case SETTING_MIX1_CH5:
						case SETTING_MIX2_CH5:
						case SETTING_MIX3_CH5:
								HandleMixRecipeChange(change);
								break;
				
					        // 添加机器设置的处理
//        case MACHINE_SETTINGS_PAGE1:
////        case MACHINE_SETTINGS_PAGE2:
////        case MACHINE_SETTINGS_PAGE3:
////        case MACHINE_SETTINGS_PAGE4:
////        case MACHINE_SETTINGS_PAGE5:
////        case MACHINE_SETTINGS_PAGE6:
//            // 切换开关状态（0关，1开）
//            if(setting_sub_index >= SET_PASSWORD_FUNC && setting_sub_index <= SET_INTERMITTENT_POWDER4) {
//                uchar index = setting_sub_index - SET_PASSWORD_FUNC;
//                if(index < MACHINE_SETTINGS_COUNT) {
//                    // 切换开关状态
//                    machine_settings[index] = !machine_settings[index];
//                }
//            }
//            break;
    }
    // 标记需要更新显示
    setting_display_updated = 0;
}
void HandleMixRecipeChange(uint change)
{
    uchar channel = 0, recipe = 0;
    
    // 根据当前设置状态确定通道和配方号
    switch(setting_sub_state) {
        case SETTING_MIX1_CH1: channel = 0; recipe = 0; break;
        case SETTING_MIX2_CH1: channel = 0; recipe = 1; break;
        case SETTING_MIX1_CH2: channel = 1; recipe = 0; break;
        case SETTING_MIX2_CH2: channel = 1; recipe = 1; break;
        case SETTING_MIX1_CH3: channel = 2; recipe = 0; break;
        case SETTING_MIX2_CH3: channel = 2; recipe = 1; break;
        case SETTING_MIX1_CH4: channel = 3; recipe = 0; break;
        case SETTING_MIX2_CH4: channel = 3; recipe = 1; break;
        case SETTING_MIX1_CH5: channel = 4; recipe = 0; break;
        case SETTING_MIX2_CH5: channel = 4; recipe = 1; break;
        case SETTING_MIX3_CH5: channel = 4; recipe = 2; break;
    }
    
    // 根据当前选中的子项调整对应的参数
    switch(setting_sub_index) {
        // 主成分时间调整
        case SET_MIX1_CH1_MAIN:
        case SET_MIX2_CH1_MAIN:
        case SET_MIX1_CH2_MAIN:
        case SET_MIX2_CH2_MAIN:
        case SET_MIX1_CH3_MAIN:
        case SET_MIX2_CH3_MAIN:
        case SET_MIX1_CH4_MAIN:
        case SET_MIX2_CH4_MAIN:
        case SET_MIX1_CH5_MAIN:
        case SET_MIX2_CH5_MAIN:
        case SET_MIX3_CH5_MAIN:
            if (change > 0) {
                mix_recipe_time[channel][recipe][0]++;  // 增加主成分时间
                if (mix_recipe_time[channel][recipe][0] > 999) 
                    mix_recipe_time[channel][recipe][0] = 999;
            } else {
                if (mix_recipe_time[channel][recipe][0] > 0) {
                    mix_recipe_time[channel][recipe][0]--;  // 减少主成分时间
                }
            }
            break;
            
        // 辅料时间调整
        case SET_MIX1_CH1_AUX:
        case SET_MIX2_CH1_AUX:
        case SET_MIX1_CH2_AUX:
        case SET_MIX2_CH2_AUX:
        case SET_MIX1_CH3_AUX:
        case SET_MIX2_CH3_AUX:
        case SET_MIX1_CH4_AUX:
        case SET_MIX2_CH4_AUX:
        case SET_MIX1_CH5_AUX:
        case SET_MIX2_CH5_AUX:
        case SET_MIX3_CH5_AUX:
            if (change > 0) {
                mix_recipe_time[channel][recipe][1]++;  // 增加辅料时间
                if (mix_recipe_time[channel][recipe][1] > 999) 
                    mix_recipe_time[channel][recipe][1] = 999;
            } else {
                if (mix_recipe_time[channel][recipe][1] > 0) {
                    mix_recipe_time[channel][recipe][1]--;  // 减少辅料时间
                }
            }
            break;
    }
}
void UpdateSettingDisplay(void)
{ 
        // 主显示逻辑
        switch(setting_sub_state) {
            case SETTING_COLD_TEMP:
                ShowTempSetting("Cold  Temp Set", cold_temp_upper, cold_temp_lower,temp_cold);
                break;
            case SETTING_COLD1_TEMP:
                ShowTempSetting("Cold1 Temp Set", cold1_temp_upper, cold1_temp_lower,temp_cold1);
                break;                
            case SETTING_HEAT1_SETTING:
                ShowChannelSetting("Juice1", 0);
                break;               
            case SETTING_COLD1_SETTING:
                ShowChannelSetting("Juice2", 1);
                break;                
            case SETTING_HEAT2_SETTING:
                ShowChannelSetting("Juice3", 2);
                break;
            case SETTING_COLD2_SETTING:
                ShowChannelSetting("Juice4", 3);
                break;
            case SETTING_HEAT3_SETTING:
                ShowChannelSetting("Juice5", 4);
                break;
						 case SETTING_MIX1_CH1:
            ShowMixRecipeSetting("Mix1 Ch1", 0, 0);  // 通道1配方1
            break;
        case SETTING_MIX2_CH1:
            ShowMixRecipeSetting("Mix2 Ch1", 0, 1);  // 通道1配方2
            break;
        case SETTING_MIX1_CH2:
            ShowMixRecipeSetting("Mix1 Ch2", 1, 0);  // 通道2配方1
            break;
        case SETTING_MIX2_CH2:
            ShowMixRecipeSetting("Mix2 Ch2", 1, 1);  // 通道2配方2
            break;
        case SETTING_MIX1_CH3:
            ShowMixRecipeSetting("Mix1 Ch3", 2, 0);  // 通道3配方1
            break;
        case SETTING_MIX2_CH3:
            ShowMixRecipeSetting("Mix2 Ch3", 2, 1);  // 通道3配方2
            break;
        case SETTING_MIX1_CH4:
            ShowMixRecipeSetting("Mix1 Ch4", 3, 0);  // 通道4配方1
            break;
        case SETTING_MIX2_CH4:
            ShowMixRecipeSetting("Mix2 Ch4", 3, 1);  // 通道4配方2
            break;
        case SETTING_MIX1_CH5:
            ShowMixRecipeSetting("Mix1 Ch5", 4, 0);  // 通道5配方1
            break;
        case SETTING_MIX2_CH5:
            ShowMixRecipeSetting("Mix2 Ch5", 4, 1);  // 通道5配方2
            break;
        case SETTING_MIX3_CH5:
            ShowMixRecipeSetting("Mix3 Ch5", 4, 2);  // 通道5配方3
            break;
        }
        
      // 更新记录的状态
    last_setting_sub_state = setting_sub_state;
    }

 // 通用显示函数
void ShowTempSetting(uchar *title, uchar upper_value, uchar lower_value,uchar real_temp)
{
    uchar current_arrow_pos = 0;
    
    // 静态变量声明
    static uchar last_title[32] = {0};
    static uchar last_setting_state = 0xFF;  // 记录上次的设置状态
    static bit static_drawn = 0;           // 静态内容是否已绘制
    static bit first_draw = 1;             // 第一次绘制标志
    static uchar last_upper_value = 0xFF;  // 记录上次上限值
    static uchar last_lower_value = 0xFF;  // 记录上次下限值
		static uchar last_real_temp =0xFF;
    static uchar last_arrow_position = 0xFF; // 记录上次箭头位置
		static bit need_force_redraw = 1;  // 新增：强制重绘标志
        // 检查是否需要重置（从设置模式退出后）
     if (setting_mode_exited || 
        last_setting_state != setting_sub_state) {  // 特别处理冷水温度设置
        static_drawn = 0;
        first_draw = 1;
        last_arrow_position = 0xFF;
        last_upper_value = 0xFF;
        last_lower_value = 0xFF;
        last_setting_state = setting_sub_state;
        memset(last_title, 0, sizeof(last_title));
         need_force_redraw = 1;  // 设置强制重绘标志
        if (setting_mode_exited) {
            setting_mode_exited = 0;
        }
    }
    // 确定当前箭头位置
    if(
       setting_sub_index == SET_COLD_TEMP_UPPER || 
       setting_sub_index == SET_COLD1_TEMP_UPPER) {
        current_arrow_pos = 1;  // 第1行（上限）
    } else {
        current_arrow_pos = 2;  // 第2行（下限）
    }
    
    // 绘制静态内容 - 在首次绘制、标题改变或设置状态改变时重新绘制
    if (!static_drawn || strcmp(title, last_title) != 0 || 
        last_setting_state != setting_sub_state || first_draw||need_force_redraw) {
        
        // 清除整个显示区域
        OLED_Clear(0);
        
        // 绘制标题
//        GUI_ShowCHinese(16, 0, 16, title, 1);
        GUI_ShowString(8, 0, title, 16, 1);
        // 绘制静态文本：项目名称、冒号和单位
        // 温度上限
        GUI_ShowString(8, 2,"UpperTemp",16, 1);
        GUI_ShowString(80, 2, ":", 16, 1);
        GUI_ShowString(104, 2, "C", 16, 1);
        
        // 温度下限
        GUI_ShowString(8, 4,"LowerTemp",16, 1);
        GUI_ShowString(80, 4, ":", 16, 1);
        GUI_ShowString(104, 4, "C", 16, 1);
				
        GUI_ShowString(8, 6,"CurrTemp",16, 1);
        GUI_ShowString(80, 6, ":", 16, 1);
        GUI_ShowString(104, 6, "C", 16, 1);
        // 绘制初始数值
        GUI_ShowNum(88, 2, upper_value, 2, 16, 1);
        GUI_ShowNum(88, 4, lower_value, 2, 16, 1);
        GUI_ShowNum(88, 6, real_temp, 2, 16, 1);  // 显示实时温度
        // 记录初始状态
        last_upper_value = upper_value;
        last_lower_value = lower_value;
         last_real_temp = real_temp;
        // 记录标题和设置状态
        strcpy(last_title, title);
        last_setting_state = setting_sub_state;
        
        static_drawn = 1;
        first_draw = 0;
        need_force_redraw = 0;  // 清除强制重绘标志
        // 重置箭头位置，强制绘制初始箭头
        last_arrow_position = 0xFF;
    }
    
    // 更新箭头位置（只更新变化的部分）
    if (last_arrow_position != current_arrow_pos) {
        // 清除旧箭头
        if (last_arrow_position == 1) {
            GUI_ShowString_Direct(0, 2, " ", 16, 1);
        } else if (last_arrow_position == 2) {
            GUI_ShowString_Direct(0, 4, " ", 16, 1);
        }
        
        // 绘制新箭头
        if (current_arrow_pos == 1) {
            GUI_ShowString_Direct(0, 2, ">", 16, 1);
        } else if (current_arrow_pos == 2) {
            GUI_ShowString_Direct(0, 4, ">", 16, 1);
        }
        
        last_arrow_position = current_arrow_pos;
    }
    
    // 更新温度上限数值（只更新变化的部分）
    if (last_upper_value != upper_value) {
        // 清除旧数值
        GUI_ShowNum_Direct(88, 2, 0, 2, 16, 0);  // 反色清除
        
        // 绘制新数值
        GUI_ShowNum_Direct(88, 2, upper_value, 2, 16, 1);
        
        last_upper_value = upper_value;
    }
    
    // 更新温度下限数值（只更新变化的部分）
    if (last_lower_value != lower_value) {
        GUI_ShowNum_Direct(88, 4, 0, 2, 16, 0);  // 反色清除
        GUI_ShowNum_Direct(88, 4, lower_value, 2, 16, 1);
        
        last_lower_value = lower_value;
    }
		 if (last_real_temp != real_temp) {
        GUI_ShowNum_Direct(88, 6, 0, 2, 16, 0);  // 反色清除
        GUI_ShowNum_Direct(88, 6, real_temp, 2, 16, 1);
        
        last_real_temp = real_temp;
    }
}
void ShowChannelSetting(uchar *title, uchar channel_num) 
{
    uchar powder_set, water_set, cup_set;
    uchar current_arrow_line = 0;
    
    // 静态变量声明
    static uchar last_channel_title[32] = {0};
    static uchar last_channel_num = 0xFF;  // 记录上次的通道号
    static bit static_drawn = 0;           // 静态内容是否已绘制
    static bit first_draw = 1;             // 第一次绘制标志
    static uchar last_arrow_line = 0xFF;   // 记录上次箭头位置
    static uint last_powder_time = 0xFFFF; // 记录上次粉量值
    static uint last_water_time = 0xFFFF;  // 记录上次水量值
    static uint last_max_cups = 0xFFFF;    // 记录上次可售杯数值
    // 检查是否需要重置
    if (setting_mode_exited||last_page_state != setting_sub_state) {
        // 重置所有静态变量
        static_drawn = 0;
        first_draw = 1;
        last_arrow_line = 0xFF;
        last_powder_time = 0xFFFF;
        last_water_time = 0xFFFF;
        last_max_cups = 0xFFFF;
        last_channel_num = 0xFF;
        memset(last_channel_title, 0, sizeof(last_channel_title));
        // 注意：这里不清除 setting_mode_exited，由最后一个显示函数清除
				last_page_state = setting_sub_state;  // 记录当前页面状态
    }
    // 根据通道号确定设置索引
    switch(channel_num) {
        case 0: powder_set = SET_POWDER; water_set = SET_WATER;  break;
        case 1: powder_set = SET_POWDER1; water_set = SET_WATER1; break;
        case 2: powder_set = SET_POWDER2; water_set = SET_WATER2; break;
        case 3: powder_set = SET_POWDER3; water_set = SET_WATER3; break;
        case 4: powder_set = SET_POWDER4; water_set = SET_WATER4; break;
        default: powder_set = SET_POWDER; water_set = SET_WATER;  break;
    }
    
    // 确定当前箭头位置
    if (setting_sub_index == powder_set) current_arrow_line = 2;
    else if (setting_sub_index == water_set) current_arrow_line = 4;
    else if (setting_sub_index == cup_set) current_arrow_line = 6;
    else current_arrow_line = 0;  // 无箭头
    
    // 绘制静态内容（标题、项目名称、冒号、初始数值）- 只在首次绘制或标题/通道改变时
    if (!static_drawn || strcmp(title, last_channel_title) != 0 || 
        last_channel_num != channel_num || first_draw) {
        
        // 清除整个显示区域
        OLED_Clear(0);
        
        // 绘制标题
//        GUI_ShowCHinese(0, 0, 16, title, 1);
//        GUI_ShowString(32,0,"        ",16,1);
					GUI_ShowString(0,0,title,16,1);
        // 绘制静态文本：项目名称和冒号
        // 粉量
//        GUI_ShowCHinese(8, 2, 16, "粉量", 1);
				GUI_ShowString(8,2,"Juice",16,1);
        GUI_ShowString(56, 2, ":", 16, 1);
        
        // 水量
//        GUI_ShowCHinese(8, 4, 16, "水量", 1);
				GUI_ShowString(8,4,"Water",16,1);
        GUI_ShowString(56, 4, ":", 16, 1);
        
//        // 可售杯数
//        GUI_ShowString(8, 6, "MaxCups",16, 1);
//        GUI_ShowString(64, 6, ":", 16, 1);
        
        // 绘制初始数值
        GUI_ShowNum(64, 2, powder_time[channel_num], 3, 16, 1);
        GUI_ShowNum(64, 4, water_time[channel_num], 3, 16, 1);
//        GUI_ShowNum(72, 6, max_cups[channel_num], 3, 16, 1);
        
        // 记录初始状态
        last_powder_time = powder_time[channel_num];
        last_water_time = water_time[channel_num];
//        last_max_cups = max_cups[channel_num];
        
        // 记录标题和通道号
        strcpy(last_channel_title, title);
        last_channel_num = channel_num;
        
        static_drawn = 1;
        first_draw = 0;
        
        // 重置箭头位置，强制绘制初始箭头
        last_arrow_line = 0xFF;
    }
    
    // 更新箭头位置（只更新变化的部分）
    if (last_arrow_line != current_arrow_line) {
        // 清除所有可能的箭头位置
        if (last_arrow_line == 2 || last_arrow_line == 4 || last_arrow_line == 6) {
            GUI_ShowString_Direct(0, last_arrow_line, " ", 16, 1);
        }
        
        // 清除新箭头位置可能的旧内容
        if (current_arrow_line == 2 || current_arrow_line == 4 || current_arrow_line == 6) {
            GUI_ShowString_Direct(0, current_arrow_line, " ", 16, 1);
        }
        
        // 绘制新箭头
        if (current_arrow_line > 0) {
            GUI_ShowString_Direct(0, current_arrow_line, ">", 16, 1);
        }
        
        last_arrow_line = current_arrow_line;
    }
    
    // 更新粉量数值（只更新变化的部分）
    if (last_powder_time != powder_time[channel_num]) {
        // 清除旧数值（使用空格覆盖）
        GUI_ShowNum_Direct(64, 2, 0, 3, 16, 0);
        
        // 绘制新数值
        GUI_ShowNum_Direct(64, 2, powder_time[channel_num], 3, 16, 1);
        
        last_powder_time = powder_time[channel_num];
    }
    
    // 更新水量数值（只更新变化的部分）
    if (last_water_time != water_time[channel_num]) {
        GUI_ShowNum_Direct(64, 4, 0, 3, 16, 0);
        GUI_ShowNum_Direct(64, 4, water_time[channel_num], 3, 16, 1);
        last_water_time = water_time[channel_num];
    }
    
//    // 更新可售杯数数值（只更新变化的部分）
//    if (last_max_cups != max_cups[channel_num]) {
//        GUI_ShowNum_Direct(72, 6, 0, 3, 16, 0);
//        GUI_ShowNum_Direct(72, 6, max_cups[channel_num], 3, 16, 1);
//        last_max_cups = max_cups[channel_num];
//    }
		 if (setting_mode_exited) {
        setting_mode_exited = 0;
    }
}

// 显示混合配方设置界面
void ShowMixRecipeSetting(uchar *title, uchar channel_num, uchar recipe_num)
{
    uint main_time, aux_time;
    uchar current_arrow_line = 0;
    
    // 静态变量声明（局部静态）
    static uchar last_channel = 0xFF;
    static uchar last_recipe = 0xFF;
    static uchar last_title[32] = {0};
    static bit static_drawn = 0;
    static bit first_draw = 1;
    static uchar last_arrow_line = 0xFF;
    static uint last_main_time = 0xFFFF;
    static uint last_aux_time = 0xFFFF;
    
    // 检查是否需要重置
    if (setting_mode_exited || last_page_state != setting_sub_state) {
        static_drawn = 0;
        first_draw = 1;
        last_arrow_line = 0xFF;
        last_main_time = 0xFFFF;
        last_aux_time = 0xFFFF;
        last_channel = 0xFF;
        last_recipe = 0xFF;
        memset(last_title, 0, sizeof(last_title));
        last_page_state = setting_sub_state;
        if (setting_mode_exited) {
            setting_mode_exited = 0;
        }
    }
    
    // 获取当前配方的时间参数
    main_time = mix_recipe_time[channel_num][recipe_num][0];
    aux_time = mix_recipe_time[channel_num][recipe_num][1];
    
    // 确定当前箭头位置
    switch(setting_sub_index) {
        case SET_MIX1_CH1_MAIN:
        case SET_MIX2_CH1_MAIN:
        case SET_MIX1_CH2_MAIN:
        case SET_MIX2_CH2_MAIN:
        case SET_MIX1_CH3_MAIN:
        case SET_MIX2_CH3_MAIN:
        case SET_MIX1_CH4_MAIN:
        case SET_MIX2_CH4_MAIN:
        case SET_MIX1_CH5_MAIN:
        case SET_MIX2_CH5_MAIN:
        case SET_MIX3_CH5_MAIN:
            current_arrow_line = 2;  // 主成分行
            break;
        case SET_MIX1_CH1_AUX:
        case SET_MIX2_CH1_AUX:
        case SET_MIX1_CH2_AUX:
        case SET_MIX2_CH2_AUX:
        case SET_MIX1_CH3_AUX:
        case SET_MIX2_CH3_AUX:
        case SET_MIX1_CH4_AUX:
        case SET_MIX2_CH4_AUX:
        case SET_MIX1_CH5_AUX:
        case SET_MIX2_CH5_AUX:
        case SET_MIX3_CH5_AUX:
            current_arrow_line = 4;  // 辅料行
            break;
        default:
            current_arrow_line = 0;
            break;
    }
    
    // 绘制静态内容
    if (!static_drawn || strcmp(title, last_title) != 0 || 
        last_channel != channel_num || last_recipe != recipe_num || first_draw) {
        
        OLED_Clear(0);
        
        // 显示标题
        GUI_ShowString(0, 0, title, 16, 1);
        
        // 显示主成分标签（根据通道类型显示不同的标签）
        if (channel_num == 0) {
            // 通道1：气泡水（水 + 气泡）
            GUI_ShowString(8, 2, "WaterTime", 16, 1);
        } else {
            // 通道2-5：果汁（果汁 + 水）
            GUI_ShowString(8, 2, "JuiceTime", 16, 1);
        }
        GUI_ShowString(88, 2, ":", 16, 1);
        
        // 显示辅料标签
        if (channel_num == 0) {
            // 通道1：气泡水辅料是气泡
            GUI_ShowString(8, 4, "BubbleTime", 16, 1);
        } else {
            // 通道2-5：果汁辅料是水
            GUI_ShowString(8, 4, "WaterTime", 16, 1);
        }
        GUI_ShowString(88, 4, ":", 16, 1);
        

        
        // 显示初始数值
        GUI_ShowNum(96, 2, main_time, 3, 16, 1);
        GUI_ShowNum(96, 4, aux_time, 3, 16, 1);
        
        // 记录初始状态
        last_main_time = main_time;
        last_aux_time = aux_time;
        last_channel = channel_num;
        last_recipe = recipe_num;
        strcpy(last_title, title);
        
        static_drawn = 1;
        first_draw = 0;
        last_arrow_line = 0xFF;  // 强制重绘箭头
    }
    
    // 更新箭头位置
    if (last_arrow_line != current_arrow_line) {
        // 清除旧箭头
        if (last_arrow_line == 2) {
            GUI_ShowString_Direct(0, 2, " ", 16, 1);
        } else if (last_arrow_line == 4) {
            GUI_ShowString_Direct(0, 4, " ", 16, 1);
        }
        
        // 绘制新箭头
        if (current_arrow_line == 2) {
            GUI_ShowString_Direct(0, 2, ">", 16, 1);
        } else if (current_arrow_line == 4) {
            GUI_ShowString_Direct(0, 4, ">", 16, 1);
        }
        
        last_arrow_line = current_arrow_line;
    }
    
    // 更新主成分时间
    if (last_main_time != main_time) {
        GUI_ShowNum_Direct(96, 2, 0, 3, 16, 0);
        GUI_ShowNum_Direct(96, 2, main_time, 3, 16, 1);
        last_main_time = main_time;
    }
    
    // 更新辅料时间
    if (last_aux_time != aux_time) {
        GUI_ShowNum_Direct(96, 4, 0, 3, 16, 0);
        GUI_ShowNum_Direct(96, 4, aux_time, 3, 16, 1);
        last_aux_time = aux_time;
    }
    
    if (setting_mode_exited) {
        setting_mode_exited = 0;
    }
}









//			GUI_ShowCHinese(0, 0, 16, title, 1);
//			GUI_ShowString(32,0,"        ",16,1);
//			// 粉量
//			GUI_ShowString(0, 2, setting_sub_index == powder_set ? ">" : " ", 16, 1);
//			GUI_ShowCHinese(8, 2, 16, "粉量", 1);
//			GUI_ShowString(40, 2, ":", 16, 1);
//			GUI_ShowNum(48, 2, powder_time[channel_num], 3, 16, 1);
//			
//			// 水量
//			GUI_ShowString(0, 4, setting_sub_index == water_set ? ">" : " ", 16, 1);
//			GUI_ShowCHinese(8, 4, 16, "水量", 1);
//			GUI_ShowString(40, 4, ":", 16, 1);
//			GUI_ShowNum(48, 4, water_time[channel_num], 3, 16, 1);
//			
//			// 可售杯数
//			GUI_ShowString(0, 6, setting_sub_index == cup_set ? ">" : " ", 16, 1);
//			GUI_ShowCHinese(8, 6, 16, "可售杯数", 1);
//			GUI_ShowString(72, 6, ":", 16, 1);
//			GUI_ShowNum(80, 6, max_cups[channel_num], 3, 16, 1);
//	}
//void ShowMachineSettings(void)
//{
//    uchar start_index = 0;
//    uchar end_index = 0;
//    uchar i, current_index, item_index;
//    uchar display_y = 0;
//    
//    // 根据当前页面确定起始和结束索引
//    switch(setting_sub_state) {
//        case MACHINE_SETTINGS_PAGE1:
//            start_index = SET_PASSWORD_FUNC;
//            end_index = SET_AUTO_CLEAN;
//            break;
//        case MACHINE_SETTINGS_PAGE2:
//            start_index = SET_COMPRESSOR;
//            end_index = SET_LIGHT_BOX;
//            break;
//        case MACHINE_SETTINGS_PAGE3:
//            start_index = SET_FAN1;
//            end_index = SET_FAN4;
//            break;
//        case MACHINE_SETTINGS_PAGE4:
//            start_index = SET_LOCK_POWDER1;
//            end_index = SET_LOCK_POWDER4;
//            break;
//        case MACHINE_SETTINGS_PAGE5:
//            start_index = SET_DELAY1;
//            end_index = SET_DELAY4;
//            break;
//        case MACHINE_SETTINGS_PAGE6:
//            start_index = SET_INTERMITTENT_POWDER1;
//            end_index = SET_INTERMITTENT_POWDER4;
//            break;
//    }
//    
//    // 显示当前页的设置项（每页最多显示4个）
//    for(i = 0; i < 4; i++) {
//        current_index = start_index + i;
//        if(current_index > end_index) break;
//        
//        item_index = current_index - SET_PASSWORD_FUNC;
//        display_y = i * 2;  // 每项占2行高度
//        
//        // 显示选择箭头
//        if(setting_sub_index == current_index) {
//            GUI_ShowString(0, display_y, ">", 16, 1);
//        } else {
//            GUI_ShowString(0, display_y, " ", 16, 1);
//        }
//        
//        // 显示设置项名称
//        switch(current_index) {
//            // 页面一
//            case SET_PASSWORD_FUNC:
//                GUI_ShowCHinese(8, display_y, 16, "密码", 1);
//                break;
//            case SET_CUP_CONTROL:
//                GUI_ShowCHinese(8, display_y, 16, "控杯", 1);
//                break;
//            case SET_AUTO_CLEAN:
//                GUI_ShowCHinese(8, display_y, 16, "清洗", 1);
//                break;
//                
//            // 页面二
//            case SET_COMPRESSOR:
//                GUI_ShowCHinese(8, display_y, 16, "压缩机", 1);
//                break;
//            case SET_WATER_PUMP:
//                GUI_ShowCHinese(8, display_y, 16, "水泵", 1);
//                break;
//            case SET_LIGHT_BOX:
//                GUI_ShowCHinese(8, display_y, 16, "灯箱", 1);
//                break;
//                
//            // 页面三
//            case SET_FAN1:
//                GUI_ShowCHinese(8, display_y, 16, "风扇一", 1);
//                break;
//            case SET_FAN2:
//                GUI_ShowCHinese(8, display_y, 16, "风扇二", 1);
//                break;
//            case SET_FAN3:
//                GUI_ShowCHinese(8, display_y, 16, "风扇三", 1);
//                break;
//            case SET_FAN4:
//                GUI_ShowCHinese(8, display_y, 16, "风扇四", 1);
//                break;
//                
//            // 页面四
//            case SET_LOCK_POWDER1:
//                GUI_ShowCHinese(8, display_y, 16, "锁粉一", 1);
//                break;
//            case SET_LOCK_POWDER2:
//                GUI_ShowCHinese(8, display_y, 16, "锁粉二", 1);
//                break;
//            case SET_LOCK_POWDER3:
//                GUI_ShowCHinese(8, display_y, 16, "锁粉三", 1);
//                break;
//            case SET_LOCK_POWDER4:
//                GUI_ShowCHinese(8, display_y, 16, "锁粉四", 1);
//                break;
//                
//            // 页面五
//            case SET_DELAY1:
//                GUI_ShowCHinese(8, display_y, 16, "延迟一", 1);
//                break;
//            case SET_DELAY2:
//                GUI_ShowCHinese(8, display_y, 16, "延迟二", 1);
//                break;
//            case SET_DELAY3:
//                GUI_ShowCHinese(8, display_y, 16, "延迟三", 1);
//                break;
//            case SET_DELAY4:
//                GUI_ShowCHinese(8, display_y, 16, "延迟四", 1);
//                break;
//                
//            // 页面六
//            case SET_INTERMITTENT_POWDER1:
//                GUI_ShowCHinese(8, display_y, 16, "断粉一", 1);
//                break;
//            case SET_INTERMITTENT_POWDER2:
//                GUI_ShowCHinese(8, display_y, 16, "断粉二", 1);
//                break;
//            case SET_INTERMITTENT_POWDER3:
//                GUI_ShowCHinese(8, display_y, 16, "断粉三", 1);
//                break;
//            case SET_INTERMITTENT_POWDER4:
//                GUI_ShowCHinese(8, display_y, 16, "断粉四", 1);
//                break;
//        }
//        GUI_ShowString(56, 4,"     ", 16, 1);
//        // 显示开关状态
//        if(item_index < MACHINE_SETTINGS_COUNT) {
//            if(machine_settings[item_index]) {
//                GUI_ShowCHinese(96, display_y, 16, "开", 1);
//            } else {
//                GUI_ShowCHinese(96, display_y, 16, "关", 1);
//            }
//        }
//    }
//}
//void ShowMachineSettings(void)
//{
//    static uchar last_page = 0xFF;  // 记录上次显示的页面
//    static uchar last_selected_item = 0xFF;  // 记录上次选中的项目
//    static uchar last_settings[MACHINE_SETTINGS_COUNT];  // 记录上次的设置状态
//    static bit static_drawn = 0;  // 静态内容是否已绘制
//    static bit first_draw = 1;    // 第一次绘制标志
//    
//    uchar start_index = 0;
//    uchar end_index = 0;
//    uchar i, current_index, item_index;
//    uchar display_y = 0;
//    if (setting_mode_exited||last_page_state != setting_sub_state) {
//        // 重置所有静态变量
//        static_drawn = 0;
//        first_draw = 1;
//        last_page = 0xFF;
//        last_selected_item = 0xFF;
//        // 不清除 last_settings 数组，因为需要记录设置状态
//        setting_mode_exited = 0;  // 清除退出标志
//				last_page_state = setting_sub_state;
//    }
//    // 根据当前页面确定起始和结束索引
//    switch(setting_sub_state) {
//        case MACHINE_SETTINGS_PAGE1:
//            start_index = SET_PASSWORD_FUNC;
//            end_index = SET_AUTO_CLEAN;
//            break;
//        case MACHINE_SETTINGS_PAGE2:
//            start_index = SET_COMPRESSOR;
//            end_index = SET_LIGHT_BOX;
//            break;
//        case MACHINE_SETTINGS_PAGE3:
//            start_index = SET_FAN1;
//            end_index = SET_FAN4;
//            break;
//        case MACHINE_SETTINGS_PAGE4:
//            start_index = SET_LOCK_POWDER1;
//            end_index = SET_LOCK_POWDER4;
//            break;
//        case MACHINE_SETTINGS_PAGE5:
//            start_index = SET_DELAY1;
//            end_index = SET_DELAY4;
//            break;
//        case MACHINE_SETTINGS_PAGE6:
//            start_index = SET_INTERMITTENT_POWDER1;
//            end_index = SET_INTERMITTENT_POWDER4;
//            break;
//    }
//    
//    // 页面切换时绘制静态内容（包括初次上电）
//    if (!static_drawn || last_page != setting_sub_state || first_draw) {
//        // 清除屏幕
//        OLED_Clear(0);
//        
//        // 绘制所有项目名称和初始状态
//        for(i = 0; i < 4; i++) {
//            current_index = start_index + i;
//            if(current_index > end_index) break;
//            
//            display_y = i * 2;  // 每项占2行高度
//            
//            // 绘制项目名称
//            switch(current_index) {
//                // 页面一
//                case SET_PASSWORD_FUNC:
////                    GUI_ShowCHinese(8, display_y, 16, "密码", 1);
//									GUI_ShowString(8,display_y,"PASSWORD",16,1);
//                    break;
//                case SET_CUP_CONTROL:
//										GUI_ShowString(8,display_y,"CupCtrl",16,1);
////                    GUI_ShowCHinese(8, display_y, 16, "CupCtrl", 1);
//										
//                    break;
//                case SET_AUTO_CLEAN:
////                    GUI_ShowCHinese(8, display_y, 16, "AutoClean", 1);
//										GUI_ShowString(8,display_y,"AutoClean",16,1);
//                    break;
//                    
//                // 页面二
//                case SET_COMPRESSOR:
////                    GUI_ShowCHinese(8, display_y, 16, "Compressor", 1);
//											GUI_ShowString(8,display_y,"Compressor",16,1);
//                    break;
//                case SET_WATER_PUMP:
////                    GUI_ShowCHinese(8, display_y, 16, "WaterPump", 1);
//										GUI_ShowString(8,display_y,"WaterPump",16,1);
//                    break;
//                case SET_LIGHT_BOX:
////                    GUI_ShowCHinese(8, display_y, 16, "Light Box", 1);
//								GUI_ShowString(8,display_y,"LightBox",16,1);
//                    break;
//                    
//                // 页面三
//                case SET_FAN1:
////                    GUI_ShowCHinese(8, display_y, 16, "Fan1", 1);
//								GUI_ShowString(8,display_y,"Fan1",16,1);
//                    break;
//                case SET_FAN2:
////                    GUI_ShowCHinese(8, display_y, 16, "Fan2", 1);
//								GUI_ShowString(8,display_y,"Fan2",16,1);
//                    break;
//                case SET_FAN3:
////                    GUI_ShowCHinese(8, display_y, 16, "Fan3", 1);
//								GUI_ShowString(8,display_y,"Fan3",16,1);
//                    break;
//                case SET_FAN4:
////                    GUI_ShowCHinese(8, display_y, 16, "Fan4", 1);
//								GUI_ShowString(8,display_y,"Fan4",16,1);
//                    break;
//                    
//                // 页面四
//                case SET_LOCK_POWDER1:
////                    GUI_ShowCHinese(8, display_y, 16, "LockP1", 1);
//								GUI_ShowString(8,display_y,"LockP1",16,1);
//                    break;
//                case SET_LOCK_POWDER2:
////                    GUI_ShowCHinese(8, display_y, 16, "LockP2", 1);
//								GUI_ShowString(8,display_y,"LockP2",16,1);
//                    break;
//                case SET_LOCK_POWDER3:
////                    GUI_ShowCHinese(8, display_y, 16, "LockP3", 1);
//								GUI_ShowString(8,display_y,"LockP3",16,1);
//                    break;
//                case SET_LOCK_POWDER4:
////                    GUI_ShowCHinese(8, display_y, 16, "LockP4", 1);
//								GUI_ShowString(8,display_y,"LockP4",16,1);
//                    break;
//                    
//                // 页面五
//                case SET_DELAY1:
////                    GUI_ShowCHinese(8, display_y, 16, "Delay1", 1);
//								GUI_ShowString(8,display_y,"Delay1",16,1);
//                    break;
//                case SET_DELAY2:
////                    GUI_ShowCHinese(8, display_y, 16, "Delay2", 1);
//								GUI_ShowString(8,display_y,"Delay2",16,1);
//                    break;
//                case SET_DELAY3:
////                    GUI_ShowCHinese(8, display_y, 16, "Delay3", 1);
//								GUI_ShowString(8,display_y,"Delay3",16,1);
//                    break;
//                case SET_DELAY4:
////                    GUI_ShowCHinese(8, display_y, 16, "Delay4", 1);
//								GUI_ShowString(8,display_y,"Delay4",16,1);
//                    break;
//                    
//                // 页面六
//                case SET_INTERMITTENT_POWDER1:
////                    GUI_ShowCHinese(8, display_y, 16, "IntP1", 1);
//								GUI_ShowString(8,display_y,"IntP1",16,1);
//                    break;
//                case SET_INTERMITTENT_POWDER2:
////                    GUI_ShowCHinese(8, display_y, 16, "IntP2", 1);
//								GUI_ShowString(8,display_y,"IntP2",16,1);
//                    break;
//                case SET_INTERMITTENT_POWDER3:
////                    GUI_ShowCHinese(8, display_y, 16, "IntP3", 1);
//								GUI_ShowString(8,display_y,"IntP3",16,1);
//                    break;
//                case SET_INTERMITTENT_POWDER4:
////                    GUI_ShowCHinese(8, display_y, 16, "IntP4", 1);
//								GUI_ShowString(8,display_y,"IntP4",16,1);
//                    break;
//            }
////            GUI_ShowString(56, 4,"     ", 16, 1);
//            // 绘制初始开关状态
//            item_index = current_index - SET_PASSWORD_FUNC;
//            if(item_index < MACHINE_SETTINGS_COUNT) {
//                if(machine_settings[item_index]) {
//                    GUI_ShowString(96, display_y, "ON ", 16,1);
//                } else {
//                    GUI_ShowString(96, display_y, "OFF",16,1);
//                }
//                
//                // 记录初始状态
//                last_settings[item_index] = machine_settings[item_index];
//            }
//        }
//        
//        // 绘制初始箭头
//        for(i = 0; i < 4; i++) {
//            current_index = start_index + i;
//            if(current_index > end_index) break;
//            
//            if(current_index == setting_sub_index) {
//                GUI_ShowString(0, i*2, ">", 16, 1);
//                last_selected_item = setting_sub_index;
//                break;
//            }
//        }
//        
//        static_drawn = 1;
//        last_page = setting_sub_state;
//        first_draw = 0;  // 清除第一次绘制标志
//    }
//    
//    // 更新箭头位置（只更新变化的部分）- 仅当选中项改变时才更新
//    if (last_selected_item != setting_sub_index) {
//        // 清除所有可能的箭头位置
//        for(i = 0; i < 4; i++) {
//            current_index = start_index + i;
//            if(current_index > end_index) break;
//            
//            GUI_ShowString_Direct(0, i*2, " ", 16, 1);
//        }
//        
//        // 绘制当前箭头
//        for(i = 0; i < 4; i++) {
//            current_index = start_index + i;
//            if(current_index > end_index) break;
//            
//            if(current_index == setting_sub_index) {
//                GUI_ShowString_Direct(0, i*2, ">", 16, 1);
//                last_selected_item = setting_sub_index;
//                break;
//            }
//        }
//    }
//    
//    // 更新开关状态（只更新变化的部分）- 使用直接绘制函数
//    for(i = 0; i < 4; i++) {
//        current_index = start_index + i;
//        if(current_index > end_index) break;
//        
//        item_index = current_index - SET_PASSWORD_FUNC;
//        display_y = i * 2;
//        
//        if(item_index < MACHINE_SETTINGS_COUNT) {
//            if(last_settings[item_index] != machine_settings[item_index]) {
//                // 清除旧状态
//                GUI_ShowString_Direct(96, display_y, "  ", 16, 1);  // 用两个空格清除
//                
//                // 绘制新状态
//                if(machine_settings[item_index]) {
//                    GUI_ShowString_Direct(96, display_y, "ON ", 16, 1);
//                } else {
//                    GUI_ShowString_Direct(96, display_y,  "OFF",16, 1);
//                }
//                
//                last_settings[item_index] = machine_settings[item_index];
//            }
//        }
//    }
//}




// 重置所有绘制标志的函数
void ResetAllDisplayFlags(void)
{
    // 重置温度设置标志
    setting_static_drawn = 0;
    last_setting_sub_state = 0xFF;
    last_arrow_position = 0xFF;
    
    // 重置显示值记录
    memset(last_display_values, 0, sizeof(last_display_values));
    
    // 重置设置显示标志
    setting_display_updated = 0;
    
    // 重置待机显示标志
    display_updated = 0;
    
    // 重置温度记录值
    last_cold_temp = 0xFF;
    last_cold1_temp = 0xFF;
    last_water_low_flag = 0xFF;
    last_hot_temp_low = 0xFF;
    last_cold_temp_high = 0xFF;
    last_hot_temp_state = 0xFF;
    last_cold_temp_state = 0xFF;
    // 设置退出标志
    setting_mode_exited = 1;
		OLED_Clear(0);
}

void Delay_us(uint us)
{
    while(us--)
    {
        _nop_();  // 一个NOP大约1us@16MHz
    }
}

void Delay_ms(uint ms)
{
    while(ms--)
    {
        Delay_us(1000);
    }
}