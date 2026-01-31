#include "Config.h"
#include "oled.h"
#include  "project.h"
#include "iic.h"
#include "gui.h"
extern bit F10ms;
uchar low_nibble;
uchar high_nibble; 
uchar addr; 
uint8_t temp=70;
void main(void)
{
	//MCU_Init()初始化函数，调用函数有WDT_Init()、Default_Set_IO()、
	//Init_IO()、Function_Init()。
	
	MCU_Init();
	OLED_Init(); // 初始化OLED
//  GUI_ShowCHinese(32,0,16, "欢迎使用",1);
//	GUI_ShowCHinese(40,2,16, "自检中",1);
	GUI_ShowString(40, 0, "Welcome", 16, 1);
	GUI_ShowString(32, 2, "checking", 16, 1);
	Delay_ms(500);
	while(1)
	{
		//清看门狗。
		WDT_CTRL = 7;
		
		#if SNS_NUM	
			#if VolDet_EN
			if(low_power == 0)//进入低电压中断时标记，low_power = 1时,不处理按键，低电压检测点根据实际项目配置
			#endif
			{
				//获取按键标志位
				BF7613BMXX_XXXX_Set_Touch_Flag();	
			}
		#endif
			
		//建议将项目功能函数定义在Project.c中或新建c文件。
			if(F10ms)
			{
				F10ms=0;
				Project();
				HandleLongPressContinuous();
			}
		

	}			
}