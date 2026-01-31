#include "Config.h"
#include "oled.h"
#include "string.h"
bit F10ms;
uchar xdata Tim10ms=0;
extern unsigned int T = 0;
unsigned int T1 = 0;
unsigned int T2 = 0;
unsigned int T_LED = 0;
unsigned int T_LED10=0;
unsigned int clean_counter = 0;  // 清洗模式计数器
extern uchar LED_wait;
extern unsigned int ui_timer_counter ;  // 界面切换计时器
extern bit ui_show_result ;            // 显示结果标志
extern bit ui_result_correct ;         // 结果是否正确
extern unsigned int ui_result_timer ;   // 结果显示计时
extern bit display_updated ;
extern unsigned long password_timeout_timer ;  // 密码输入超时计时器
extern unsigned long unlock_timer ;  // 解锁后无操作计时器
extern bit password_input_mode;
extern bit unlocked;  // 解锁标志，0=锁定，1=解锁
uchar clean_step = 0;  // 清洗步骤：0=LED2，1=LED4，2=LED6，3=LED8
extern uchar xdata Key_Event; 
extern uchar xdata Current_Key; // 当前处理的按键
extern uchar keys_data;
extern uchar xdata Key_Data;  // 当前按键值

extern bit long_press_active ;
extern uchar long_press_key ;
extern uint long_press_counter ;
#if Timer0_EN
uchar TH0_Reload = 0;
uchar TL0_Reload = 0;

#ifdef SNS_NUM
	#if SNS_NUM
	unsigned int 	xdata ctk_soft_reset_count = 0;
	uint xdata ctk_soft_reset_max_count = 30000;
	#endif
	void Reset_Cnt_Add(void);
#endif

#ifdef IICS_EN
	#if IICS_EN
	uint xdata sclen_soft_reset_count = 0;
	uint xdata sclen_soft_reset_max_count = 0;
	void Set_SCLEN(void);
	#endif
#endif




#endif 

#if Timer1_EN
	uchar TH1_Reload = 0;
	uchar TL1_Reload = 0;
#endif


//-----------------------------------------------------------------//
//函数名称： void Timer0_Init(uint Timer0Us)
//函数功能： 定时器0初始化
//输入参数： uint Timer0Us:定时Timer0Us us时间，Timer0Us取值范围1~10000 
//输出参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//
#if Timer0_EN

	#pragma message "编译，void Timer0_Init(uint Timer0Us)函数"
	void Timer0_Init(uint Timer0Us)
	{
		EA = 0;//关总中断；
	
		T0_IP_SET;//根据实际应运设置优先级
		T0_INT_FLAG_CLR;//清除Timer0中断标志
		T0_CT_MODE(0); //Timer0定时/计数模式选择0为定时模式，1为计数模式
		T0_MODE_SET(1); //Timer0定时模式选择：0：13bit定时或计数模式，1：16bit定时，2：8bit重载定时或计数模式，3：8bit定时或计数和8bit定时模式 tiemr0_clk=(1/12)*sys_clk
		
		TH0 = (65536 - ((uint)((Timer0Us*1.0)*((12*1.0)/12.0))))>>8;
		TL0 = (65536 - ((uint)((Timer0Us*1.0)*((12*1.0)/12.0))));
	
		
		TH0_Reload = TH0;
		TL0_Reload = TL0;
		
		#ifdef SNS_NUM
			#if SNS_NUM
				ctk_soft_reset_max_count = (500000 / Timer0Us);//计算定时500ms的次数
			#endif
		#endif
		
		#ifdef IICS_EN
			#if IICS_EN
				sclen_soft_reset_max_count = (500000 / Timer0Us);//计算定时500ms的次数
			#endif
		#endif
		
		#ifdef IDLE_MODE
			#if IDLE_MODE
				Idle_Time_Count =  (1000 / Timer0Us);//计算定时1ms的次数
			#endif
		#endif
		
		#ifdef ADC_IS_OPEN
			#if ADC_IS_OPEN
					#if ADC_MODE
					ADC_Rest_Max_Count = (100000 / Timer0Us);//计算定时100ms的次数
					#endif
			#endif
		#endif
		
		T0_IE_SET;//使能Timer0中断 
		T0_RUN;//开启Timer0
		EA = 1;//开总中断	  
	}
//-----------------------------------------------------------------//
//函数名称： void Timer0_ISR() interrupt 1
//函数功能： 定时器0中断子函数
//输入参数： 无
//输出参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//
void Timer0_ISR() interrupt 1
{
	static uchar xdata addr_bak = 0;
	PUSH_REG_ADDR_SFR();
	TH0 = TH0+TH0_Reload;   
	TL0 = TL0+TL0_Reload;
	T0_INT_FLAG_CLR;//清除Timer0中断标志
	if(++Tim10ms>=10)
	{
		Tim10ms=0;
		F10ms=1;
	}
	#ifdef SNS_NUM
		#if SNS_NUM
			Reset_Cnt_Add();
			if(keys_flag != 0)
			{
				long_key_clear_count++;	
			}
			else
			{
				long_key_clear_count = 0;
			}
			
			#ifdef IDLE_MODE
				#if IDLE_MODE
					if(keys_flag == 0)
					{
						
						if(Idle_Flag == 0)
						{
							Idle_Time_Count1++;
							if(Idle_Time_Count1 >= Idle_Time_Count)
							{
								Idle_Time_Count1 = 0;
								Idle_Wait_Count++;
								if(Idle_Wait_Count > (Step_In_Idle_Time-50))
								{
										parallel_mode = 1;
										
								}
								if(Idle_Wait_Count > Step_In_Idle_Time)
								{
									
									Idle_Wait_Count = 0;
									
									Idle_Flag = 1;
																													
								}
							}
						}
						else
						{
								
						}
					}
					else
					{
							Idle_Flag = 0;
							Idle_Time_Count1 = 0;
							Idle_Wait_Count = 0;
					}
				
				#endif
			#endif
		#endif
	#endif
		
	#ifdef IICS_EN
		#if IICS_EN
			Set_SCLEN();
		#endif
	#endif
	
	#ifdef ADC_IS_OPEN
		#if ADC_IS_OPEN
			#if ADC_MODE
				ADC_Reset_Count();
			#endif
		#endif
	#endif
	
	
	
	#ifdef VolDet_EN
		#if(VolDet_EN == 1)
		if(Low_Volotage_Flag == 1)
		{
			if(Low_Volotage_Flag_Count < 10000)
			{
				Low_Volotage_Flag_Count++;
				if(Low_Volotage_Flag_Count > 10)//根据实际项目调试确认次数
				{
					Low_Volotage_Flag = 0;
					Low_Volotage_Flag_Count = 0;
					Low_Volotage_Flag_Confirm = 1;//VolDet_COUNT*(timer0定时)
				}
			}	
		}
		if(Low_Volotage_Flag_Confirm == 1)
		{
			Low_Volotage_Flag_Confirm_count++;
			if(Low_Volotage_Flag_Confirm_count >= 30000)//若定时器定时为1ms，30000对应30s计数清零，Low_Volotage_Flag_Confirm清0，根据实际项目调试
			{
				Low_Volotage_Flag_Confirm_count = 0;
				Low_Volotage_Flag_Confirm = 0;
				low_power = 0;
			}
		}
		#endif
	#endif
	POP_REG_ADDR_SFR();
}
#endif

//-----------------------------------------------------------------//
//函数名称： void Timer1_Init(uint Timer1Us)
//函数功能： 定时器0初始化
//输入参数： uint Timer1Us:定时Timer1Us us时间，Timer1Us取值范围1~10000 
//输出参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//
#if ((Timer1_EN == 1))
#pragma message "编译，void Timer1_Init(uint Timer1Us)函数"
void Timer1_Init(uint Timer1Us)
{
	EA = 0;//关总中断；
	T1_IP_SET;//根据实际应运设置优先级
	T1_INT_FLAG_CLR;//清除Timer1中断标志
	T1_CT_MODE(0); //Timer1定时/计数模式选择0为定时模式，1为计数模式 
	T1_MODE_SET(1); //设置为16位计算器，tiemr1_clk=(1/12)*sys_clk

	
//	TH1 = (65536 - ((uint)((Timer1Us*1.0)*((SYSCLK*1.0)/12.0))))>>8;//
//	TL1 = (65536 - ((uint)((Timer1Us*1.0)*((SYSCLK*1.0)/12.0))));//
	
	TH1 = (65536 - ((uint)((Timer1Us*1.0)*((12*1.0)/12.0))))>>8;//SYSCLK=12MHz
	TL1 = (65536 - ((uint)((Timer1Us*1.0)*((12*1.0)/12.0))));//SYSCLK=12MHz
	
	
	TH1_Reload = TH1;
	TL1_Reload = TL1;

	T1_IE_SET;//开Timer1中断使能 
	T1_RUN;//开启Timer1
	EA = 1;//开总中断	  
}
//-----------------------------------------------------------------//
//函数名称： void Timer1_ISR() interrupt 3
//函数功能： 定时器1中断子函数
//输入参数： 无
//输出参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//
void Timer1_ISR() interrupt 3
{	
	static uchar xdata addr_bak = 0;
	uchar p=0;
	PUSH_REG_ADDR_SFR();
	TH1 = TH1_Reload;   
	TL1 = TL1_Reload; 
	T1_INT_FLAG_CLR;//清除Timer1中断标志
	if (ui_show_result) {
		ui_result_timer++;
		if (ui_result_timer >= 2000) {  // 3000ms = 3秒
			ui_show_result = 0;
			ui_result_timer = 0;
			
			// 返回待机状态
			if (system_state == SYSTEM_PASSWORD) {
				system_state = SYSTEM_STANDBY;
				display_updated = 0;
				ResetAllDisplayFlags();
				password_input_mode = 0;
				OLED_Clear(0);
			}
		}
	}
	
	// 密码输入超时计时器递增
	if (system_state == SYSTEM_PASSWORD) {
		password_timeout_timer++;
		if (password_timeout_timer >= 30000) {  // 30秒超时 (3000 * 10ms)
			password_timeout_timer = 0;
			if (!ui_show_result) {  // 如果不是在显示结果状态
				system_state = SYSTEM_STANDBY;
				display_updated = 0;
				ResetAllDisplayFlags();
				password_input_mode = 0;
				OLED_Clear(0);
			}
		}
	}
	
	// 解锁超时计时器递增
	if (unlocked) {
		unlock_timer++;
		if (unlock_timer >= 60000) {  // 60秒超时 (6000 * 10ms = 60秒)
			unlocked = 0;  // 自动上锁
			unlock_timer = 0;
			display_updated = 0;  // 刷新显示
			       // 彻底重置所有与按键和密码相关的状态
        Key_Event = KEY_EVENT_NONE;
        Current_Key = 0;
        Key_Data = 0;
        long_press_active = 0;
        long_press_key = 0;
        long_press_counter = 0;
        
        // 重置密码相关状态
        password_input_mode = 0;
        password_index = 0;
        memset(password_input, 0, PASSWORD_LENGTH);
        ui_show_result = 0;
        ui_result_timer = 0;
		}
	}
	if(led10_flash)
	{
		clean_counter++;
		T_LED10++;
		if (T_LED10 >= 1000) {  // 假设每1ms调用一次Project
            LED10 = ~LED10;  // 翻转LED10状态
            T_LED10 = 0;
        }
		switch(clean_step)
		{
			case 0:  // LED2闪烁5秒
				if(clean_counter % 1000 < 500)  // 500ms亮，500ms灭，1秒周期
				{
					LED2 = 1;  // LED2亮
				}
				else
				{
					LED2 = 0;  // LED2灭
				}
				// 其他LED都熄灭
				LED1 = 1; LED3 = 1; LED4 = 1; LED5 = 1; 
				LED6 = 1; LED7 = 1; LED8 = 1; LED9 = 1;
				
				if(clean_counter >= 4500)  // 5秒后进入下一步（假设中断周期1ms）
				{
					clean_counter = 0;
					clean_step = 1;
					LED2 = 1;  // 确保LED2熄灭
				}
				break;
				
			case 1:  // LED4闪烁5秒
				if(clean_counter % 1000 < 500)  // 500ms亮，500ms灭，1秒周期
				{
					LED4 = 0;  // LED4亮
				}
				else
				{
					LED4 = 1;  // LED4灭
				}
				// 其他LED都熄灭
				LED1 = 1; LED2 = 1; LED3 = 1; LED5 = 1; 
				LED6 = 1; LED7 = 1; LED8 = 1; LED9 = 1;
				
				if(clean_counter >= 5000)  // 5秒后进入下一步
				{
					clean_counter = 0;
					clean_step = 2;
					LED4 = 1;  // 确保LED4熄灭
				}
				break;
				
			case 2:  // LED6闪烁5秒
				if(clean_counter % 1000 < 500)  // 500ms亮，500ms灭，1秒周期
				{
					LED6 = 0;  // LED6亮
				}
				else
				{
					LED6 = 1;  // LED6灭
				}
				// 其他LED都熄灭
				LED1 = 1; LED2 = 1; LED3 = 1; LED4 = 1; 
				LED5 = 1; LED7 = 1; LED8 = 1; LED9 = 1;
				
				if(clean_counter >= 5000)  // 5秒后进入下一步
				{
					clean_counter = 0;
					clean_step = 3;
					LED6 = 1;  // 确保LED6熄灭
				}
				break;
				
			case 3:  // LED8闪烁5秒
				if(clean_counter % 1000 < 500)  // 500ms亮，500ms灭，1秒周期
				{
					LED8 = 0;  // LED8亮
				}
				else
				{
					LED8 = 1;  // LED8灭
				}
				// 其他LED都熄灭
				LED1 = 1; LED2 = 1; LED3 = 1; LED4 = 1; 
				LED5 = 1; LED6 = 1; LED7 = 1; LED9 = 1;
				
				if(clean_counter >= 5000)  // 5秒后完成一轮
				{
					clean_counter = 0;
					clean_step = 0;  // 回到第一步，继续循环
					LED8 = 1;  // 确保LED8熄灭
					// 这里可以添加清洗模式完成后的处理
					 led10_flash = 0; // 如果只执行一轮，可以清除清洗模式标志
					
				}
				break;
		}
		
		// 清洗模式下，不使用原来的LED控制逻辑
		led_flash = 0;  // 确保原来的LED控制逻辑不干扰
	}				
	else{LED10=0;T_LED10=0;
	
	if(led_flash==0)
	{
			LED1=0;					//待机状态下全亮
			LED2=0;
			LED3=0;
			LED4=0;
			LED5=0;
			LED6=0;
			LED7=0;
			LED8=0;
			LED9=0;
			//LED10=0;
			T_LED=0;
	}
	else
	{
		T_LED++;
		if((T_LED>=1500)&&(T_LED<3000))
		{
			LED1=(LED_wait&0x01)?0:1;					//全灭
			LED2=(LED_wait&0x02)?0:1;
			LED3=(LED_wait&0x04)?0:1;
			LED4=(LED_wait&0x08)?0:1;
			LED5=(LED_wait&0x10)?0:1;
			LED6=(LED_wait&0x20)?0:1;
			LED7=(LED_wait&0x40)?0:1;
			LED8=(LED_wait&0x80)?0:1;
		}
		if(T_LED<1500)    //判断哪个通道亮
		{
			if(led1_flash||LED_wait&0x01){LED1=0;}else{LED1=1;}
			if(led2_flash||LED_wait&0x02){LED2=0;}else{LED2=1;}
			if(led3_flash||LED_wait&0x04){LED3=0;}else{LED3=1;}
			if(led4_flash||LED_wait&0x08){LED4=0;}else{LED4=1;}
			if(led5_flash||LED_wait&0x10){LED5=0;}else{LED5=1;}
			if(led6_flash||LED_wait&0x20){LED6=0;}else{LED6=1;}
			if(led7_flash||LED_wait&0x40){LED7=0;}else{LED7=1;}
			if(led8_flash||LED_wait&0x80){LED8=0;}else{LED8=1;}
		}
		if(T_LED==3000){T_LED=0;}
	}
	
}
	
	POP_REG_ADDR_SFR();
	
}
#endif



//-----------------------------------------------------------------//
//函数名称： void Timer2_Init(unsigned int Timer2Ms)
//函数功能： 定时器2初始化
//输入参数： unsigned int Timer2Ms:定时ims时间，i取值范围1~1999
//输出参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//
#if Timer2_EN

	#pragma message "编译，void Timer2_Init(uint Timer2Ms)函数"
	void Timer2_Init(unsigned int Timer2Ms)
	{
		unsigned int data dat;
				
		EA = 0;//关总中断；
		
		T2_IP_SET;//根据实际应运设置优先级
		T2_INT_FLAG_CLR;//清除Timer2中断标志
		T2_STOP;//bit0为0时停止计时，bit0为1时开启计时
		dat = (Timer2Ms * 32.768)-1;//内部LIRC32K
		
		
		TIMER2_SET_H = dat/256;
		TIMER2_SET_L = dat%256;
		
		T2_MODE_SET(1);//bit1为0时手动重载模式，bit[1] 1为时自动重载模式  	
		T2_CNT_MODE_SET(0);//Timer2计数步进模式选择：0：1个时钟计数步进，1：65536个时钟计数步进
		
		#if (TIMER2_CLK_SEL == 0)//0为内部LIRC32K

			T2_XTAL_SET(1);//Timer2 外部晶振开关,1为关，0为开
			T2_CLK_SET(0);//Timer2定时时钟选择：0：内部LIRC32K，1：外部晶振
		
		#elif (TIMER2_CLK_SEL == 1)//1为外部晶振32768Hz
			TRISD |= 0x0C;
			T2_XTAL_SET(0);//Timer2 外部晶振开关,1为关，0为开
			T2_CLK_SET(1);//Timer2定时时钟选择：0：内部LIRC32K，1：外部晶振	
		#else
		
		#endif
		
		T2_IE_SET;//开启Timer2中断使能
		T2_RUN;//开启Timer2
		EA = 1;//开总中断	
	
	}
#endif
//-----------------------------------------------------------------//
//函数名称： void Timer2_WDT_ISR() interrupt 14
//函数功能： Timer2_WDT_ISR中断子函数
//输入参数： 无
//输出参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//
void Timer2_WDT_ISR() interrupt 14
{
	static uchar xdata addr_bak = 0;
	PUSH_REG_ADDR_SFR();
	if(INT_PE_STAT & 0x02)
	{
			INT_PE_STAT &= ~0x02;IRCON1 &= ~0x80;//清除看门狗中断标志	
			
	}
	if(INT_PE_STAT & 0x01)
	{

			T2_INT_FLAG_CLR;//清除Timer2中断标志位
			
	}
	POP_REG_ADDR_SFR();
}


//-----------------------------------------------------------------//
//函数名称： void Reset_Cnt_Add()
//函数功能： CTK/IIC/外部中断出错计数器累加函数
//输入参数： 无
//输出参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//
	#if Timer0_EN
	#ifdef SNS_NUM
		#if SNS_NUM
		void Reset_Cnt_Add()
		{
				ctk_soft_reset_count++;
		
				if(ctk_soft_reset_count >= ctk_soft_reset_max_count)
				{
					ctk_soft_reset_count = 0;
					SOFT_RST = 0x55;
				}
		}
		#endif
	#endif
	#endif

//-----------------------------------------------------------------//
//函数名称： void Set_SCLEN(void)
//函数功能： 计数判断恢复SCLEN，定时器0开启有效，建议定时时间设置为1Ms
//输入参数： 无
//输出参数： 无
//返 回 值： 无
//-----------------------------------------------------------------//
#if Timer0_EN
#ifdef IICS_EN
	#if IICS_EN
	void Set_SCLEN(void)
	{

			if(SCLEN == 0)
			{
				sclen_soft_reset_count++;//SCLEN未释放计数
				if(sclen_soft_reset_count >= sclen_soft_reset_max_count)
				{
					SCLEN_SET;
					sclen_soft_reset_count = 0;							
				}					
			}
			else
			{
				sclen_soft_reset_count = 0;	
			}
			
	}
	#endif
#endif
#endif

