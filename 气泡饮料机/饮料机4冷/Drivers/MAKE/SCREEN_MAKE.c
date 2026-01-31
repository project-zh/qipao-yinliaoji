#include "SCREEN_MAKE.h"
#include "Make.h"   // 需要调用Make相关流程
#include "main.h"
#include "beep.h"
#include "wifi.h"
#include "usart.h"
#include "device.h"


uint8_t ScreenMakeEnable = 0;   // 屏幕批量使能
uint8_t ScreenMaking = 0;      // 屏幕批量制作占用标志
uint8_t ScreenMaking_channel = 0;
uint8_t ScreenTestEnable = 0; // 屏幕测试使能
uint8_t ScreenTest = 0; // 屏幕测试通道
extern uint8_t hot_temp_low,cold_temp_high;
extern uint8_t low1;
extern uint8_t low2;
// 屏幕下发自动制作启动
void Screen_Make_Start(uint8_t channel, uint8_t count)
{

    ScreenMakeEnable = 1;


}


void Screen_Make_Task(void)
{

    ScreenMaking_channel = Wifi_channel-1;
//    if (!ScreenMakeEnable) return;

    // 检查通道1/2是否被占用（如有手动正在制作，不允许屏幕批量制作）
    if ((making_flag & 0x03) && !ScreenMaking) { // 0x03表示通道1和2
        ScreenMakeEnable = 0;
        return; 
    }

    if (Remainder == 0) {
        ScreenMakeEnable = 0;
        // making_flag = 0;

        if(making_flag & (1<<ScreenMaking_channel) && ScreenMaking == 1)
        {
            water_off(ScreenMaking_channel);
            powder_stop(ScreenMaking_channel+1);
            cpump_off(2);
						uv_off(2);
            mixer_off(ScreenMaking_channel+1);
            beep_once();
            making_flag &= ~(1<<ScreenMaking_channel);
            Make_Keyboard_Send();
        }
        ScreenMaking = 0;


        return;
    }

    
    // 启动屏幕批量制作占用
    // ScreenMaking = 1;

    // 只允许通道1或2（这里你可自行扩展到其他通道）
    if (!(making_flag & (1 << ScreenMaking_channel)) && Make_allow(ScreenMaking_channel)&&cup_allow(ScreenMaking_channel)) {
        making_flag |= (1 << ScreenMaking_channel);
        channel_time[ScreenMaking_channel] = 0;
        ScreenMaking = 1;
        MakeCupProcess(ScreenMaking_channel);
        // beep_once();
    }

    if (finish_flag & (1 << ScreenMaking_channel)) {
        finish_flag &= ~(1 << ScreenMaking_channel);		
				if (Remainder > 0) Remainder--;
//				if((hot_temp_low==1&&ScreenMaking_channel==1)||(cold_temp_high==1&&ScreenMaking_channel==0))
//        Remainder=0;
        if (Remainder == 0) {
            ScreenMakeEnable = 0;
            ScreenMaking = 0;
        }
    }
}




void Screen_Make_Test(void)
{
    //    if (!ScreenMakeEnable) return;
    uint8_t channel = 0;
    uint8_t found = 0;

    //  如有手动正在制作，不允许屏幕测试
    if (making_flag != 0) { 
        ScreenTestEnable = 0;
        ScreenTest = 0;
        return; 
    }


    for(channel = 0; channel < 12; channel++)
    {
        if(save_mode[channel] != 0)
        {
            ScreenTestEnable = 1;
            ScreenTest = channel;   // 如只要记录一个，取最后一个；如需多个可改成数组
            making_flag |= (1 << channel);
            MakeCupProcess(channel);
            found = 1;
        }
    }

    if(!found)
    {
        ScreenTestEnable = 0;
        ScreenTest = 0;
    }

}


void Screen_Make_Test_Stop(void)
{
    uint8_t channel = 0;
    ScreenTestEnable = 0;
    ScreenTest = 0;
    for(channel = 0; channel < 12; channel++)
    {
        if(save_mode[channel] != 0)
        {
            save_mode[channel] = 0;
        }
    }
   
}
