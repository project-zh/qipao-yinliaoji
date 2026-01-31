#ifndef __PROJECT_H__
#define __PROJECT_H__
#include "Config.h"
#define NK 	0x000000
#define K0 	0x000001
#define K1 	0x000002
#define K2 	0x000004
#define K3 	0x000008
#define K4 	0x000010
#define K5 	0x000020
#define K6 	0x000040
#define K7 	0x000080
#define K8 	0x000100
#define K9 	0x000200
#define K10 0x000400
#define K11 0x000800
#define K12 0x001000
#define K13 0x002000
#define K14 0x004000
#define K15	0x008000
#define K16	0x010000
#define K17	0x020000
#define K18	0x040000
#define K19	0x080000
#define K20	0x100000
#define K21	0x200000
#define K22	0x400000
#define K23	0x800000
#define K24	0x1000000
#define K25	0x2000000
#define K26	0x4000000
#define K27	0x8000000
#define K28	0x10000000
#define K29	0x20000000

/***************************IO???è??????*****************************/

/**********************PA??**********************/


#define SET_PA0_IO_IN TRISA |= 0x01
#define SET_PA1_IO_IN TRISA |= 0x02
#define SET_PA2_IO_IN TRISA |= 0x04
#define SET_PA3_IO_IN TRISA |= 0x08
#define SET_PA4_IO_IN TRISA |= 0x10
#define SET_PA5_IO_IN TRISA |= 0x20

#define SET_PA0_IO_OUT TRISA &= ~0x01
#define SET_PA1_IO_OUT TRISA &= ~0x02
#define SET_PA5_IO_OUT TRISA &= ~0x20

#define SET_PA0_L PA0 = 0
#define SET_PA1_L PA1 = 0

#define SET_PA0_H PA0 = 1
#define SET_PA1_H PA1 = 1
#define SET_PA5_H PA5 = 1

#define SET_PA0_PU_ON PU_PA |= 0x01
#define SET_PA1_PU_ON PU_PA |= 0x02

#define SET_PA0_PU_OFF PU_PA &= ~0x01
#define SET_PA1_PU_OFF PU_PA &= ~0x02
#define SET_PA2_PU_OFF PU_PA &= ~0x04
#define SET_PA3_PU_OFF PU_PA &= ~0x08
#define SET_PA4_PU_OFF PU_PA &= ~0x10



#define GET_PA0 (DATAA&0x01)
#define GET_PA1 (DATAA&0x02)
#define GET_PA2 (DATAA&0x04)
#define GET_PA3 (DATAA&0x08)
#define GET_PA4 (DATAA&0x10)


/**********************PA??**********************/

/**********************PB??**********************/

#define SET_PB0_IO_IN TRISB |= 0x01
#define SET_PB1_IO_IN TRISB |= 0x02
#define SET_PB2_IO_IN TRISB |= 0x04
#define SET_PB3_IO_IN TRISB |= 0x08
#define SET_PB4_IO_IN TRISB |= 0x10
#define SET_PB5_IO_IN TRISB |= 0x20
#define SET_PB6_IO_IN TRISB |= 0x40
#define SET_PB7_IO_IN TRISB |= 0x80

#define SET_PB0_IO_OUT TRISB &= ~0x01
#define SET_PB1_IO_OUT TRISB &= ~0x02
#define SET_PB2_IO_OUT TRISB &= ~0x04
#define SET_PB3_IO_OUT TRISB &= ~0x08
#define SET_PB4_IO_OUT TRISB &= ~0x10
#define SET_PB5_IO_OUT TRISB &= ~0x20
#define SET_PB6_IO_OUT TRISB &= ~0x40
#define SET_PB7_IO_OUT TRISB &= ~0x80


#define SET_PB0_L PB0 = 0
#define SET_PB1_L PB1 = 0
#define SET_PB2_L PB2 = 0
#define SET_PB3_L PB3 = 0
#define SET_PB4_L PB4	= 0
#define SET_PB5_L PB5 = 0
#define SET_PB6_L PB6 = 0
#define SET_PB7_L PB7	= 0

#define SET_PB0_H PB0 = 1
#define SET_PB1_H PB1 = 1
#define SET_PB2_H PB2 = 1
#define SET_PB3_H PB3 = 1
#define SET_PB4_H PB4	= 1
#define SET_PB5_H PB5 = 1
#define SET_PB6_H PB6 = 1
#define SET_PB7_H PB7	= 1


#define SET_PB0_PU_ON PU_PB |= 0x01
#define SET_PB1_PU_ON PU_PB |= 0x02
#define SET_PB2_PU_ON PU_PB |= 0x04
#define SET_PB3_PU_ON PU_PB |= 0x08
#define SET_PB4_PU_ON PU_PB |= 0x10
#define SET_PB5_PU_ON PU_PB |= 0x20
#define SET_PB6_PU_ON PU_PB |= 0x40
#define SET_PB7_PU_ON PU_PB |= 0x80

#define SET_PB0_PU_OFF PU_PB &= ~0x01
#define SET_PB1_PU_OFF PU_PB &= ~0x02
#define SET_PB2_PU_OFF PU_PB &= ~0x04
#define SET_PB3_PU_OFF PU_PB &= ~0x08
#define SET_PB4_PU_OFF PU_PB &= ~0x10
#define SET_PB5_PU_OFF PU_PB &= ~0x20
#define SET_PB6_PU_OFF PU_PB &= ~0x40
#define SET_PB7_PU_OFF PU_PB &= ~0x80

#define GET_PB0 (DATAB&0x01)
#define GET_PB1 (DATAB&0x02)
#define GET_PB2 (DATAB&0x04)
#define GET_PB3 (DATAB&0x08)
#define GET_PB4 (DATAB&0x10)
#define GET_PB5 (DATAB&0x20)
#define GET_PB6 (DATAB&0x40)
#define GET_PB7 (DATAB&0x80)


/**********************PB??**********************/

/**********************PC??**********************/

#define SET_PC0_IO_IN TRISC |= 0x01
#define SET_PC1_IO_IN TRISC |= 0x02
#define SET_PC2_IO_IN TRISC |= 0x04
#define SET_PC3_IO_IN TRISC |= 0x08
#define SET_PC4_IO_IN TRISC |= 0x10
#define SET_PC5_IO_IN TRISC |= 0x20
#define SET_PC6_IO_IN TRISC |= 0x40
#define SET_PC7_IO_IN TRISC |= 0x80

#define SET_PC0_IO_OUT TRISC &= ~0x01
#define SET_PC1_IO_OUT TRISC &= ~0x02
#define SET_PC2_IO_OUT TRISC &= ~0x04
#define SET_PC3_IO_OUT TRISC &= ~0x08
#define SET_PC4_IO_OUT TRISC &= ~0x10
#define SET_PC5_IO_OUT TRISC &= ~0x20
#define SET_PC6_IO_OUT TRISC &= ~0x40
#define SET_PC7_IO_OUT TRISC &= ~0x80



#define SET_PC0_L PC0 = 0
#define SET_PC1_L PC1 = 0
#define SET_PC2_L PC2 = 0
#define SET_PC3_L PC3 = 0
#define SET_PC4_L PC4	= 0
#define SET_PC5_L PC5 = 0
#define SET_PC6_L PC6 = 0
#define SET_PC7_L PC7	= 0

#define SET_PC0_H PC0 = 1
#define SET_PC1_H PC1 = 1
#define SET_PC2_H PC2 = 1
#define SET_PC3_H PC3 = 1
#define SET_PC4_H PC4	= 1
#define SET_PC5_H PC5 = 1
#define SET_PC6_H PC6 = 1
#define SET_PC7_H PC7	= 1


#define SET_PC0_PU_ON PU_PC |= 0x01
#define SET_PC1_PU_ON PU_PC |= 0x02
#define SET_PC2_PU_ON PU_PC |= 0x04
#define SET_PC3_PU_ON PU_PC |= 0x08
#define SET_PC4_PU_ON PU_PC |= 0x10
#define SET_PC5_PU_ON PU_PC |= 0x20
#define SET_PC6_PU_ON PU_PC |= 0x40
#define SET_PC7_PU_ON PU_PC |= 0x80

#define SET_PC0_PU_OFF PU_PC &= ~0x01
#define SET_PC1_PU_OFF PU_PC &= ~0x02
#define SET_PC2_PU_OFF PU_PC &= ~0x04
#define SET_PC3_PU_OFF PU_PC &= ~0x08
#define SET_PC4_PU_OFF PU_PC &= ~0x10
#define SET_PC5_PU_OFF PU_PC &= ~0x20
#define SET_PC6_PU_OFF PU_PC &= ~0x40
#define SET_PC7_PU_OFF PU_PC &= ~0x80

#define GET_PC0 (DATAC&0x01)
#define GET_PC1 (DATAC&0x02)
#define GET_PC2 (DATAC&0x04)
#define GET_PC3 (DATAC&0x08)
#define GET_PC4 (DATAC&0x10)
#define GET_PC5 (DATAC&0x20)
#define GET_PC6 (DATAC&0x40)
#define GET_PC7 (DATAC&0x80)

/**********************PC??**********************/

/**********************PD??*********************/

#define SET_PD0_IO_IN TRISD |= 0x01
#define SET_PD1_IO_IN TRISD |= 0x02
#define SET_PD2_IO_IN TRISD |= 0x04
#define SET_PD3_IO_IN TRISD |= 0x08
#define SET_PD4_IO_IN TRISD |= 0x10
#define SET_PD5_IO_IN TRISD |= 0x20
#define SET_PD6_IO_IN TRISD |= 0x40
#define SET_PD7_IO_IN TRISD |= 0x80

#define SET_PD0_IO_OUT TRISD &= ~0x01
#define SET_PD1_IO_OUT TRISD &= ~0x02
#define SET_PD2_IO_OUT TRISD &= ~0x04
#define SET_PD3_IO_OUT TRISD &= ~0x08
#define SET_PD4_IO_OUT TRISD &= ~0x10
#define SET_PD5_IO_OUT TRISD &= ~0x20
#define SET_PD6_IO_OUT TRISD &= ~0x40
#define SET_PD7_IO_OUT TRISD &= ~0x80


#define SET_PD0_L PD0 = 0
#define SET_PD1_L PD1 = 0
#define SET_PD2_L PD2 = 0
#define SET_PD3_L PD3 = 0
#define SET_PD4_L PD4	= 0
#define SET_PD5_L PD5 = 0
#define SET_PD6_L PD6 = 0
#define SET_PD7_L PD7	= 0

#define SET_PD0_H PD0 = 1
#define SET_PD1_H PD1 = 1
#define SET_PD2_H PD2 = 1
#define SET_PD3_H PD3 = 1
#define SET_PD4_H PD4	= 1
#define SET_PD5_H PD5 = 1
#define SET_PD6_H PD6 = 1
#define SET_PD7_H PD7	= 1

#define SET_PD0_PU_ON PU_PD |= 0x01
#define SET_PD1_PU_ON PU_PD |= 0x02
#define SET_PD2_PU_ON PU_PD |= 0x04
#define SET_PD3_PU_ON PU_PD |= 0x08
#define SET_PD4_PU_ON PU_PD |= 0x10
#define SET_PD5_PU_ON PU_PD |= 0x20
#define SET_PD6_PU_ON PU_PD |= 0x40
#define SET_PD7_PU_ON PU_PD |= 0x80

#define SET_PD0_PU_OFF PU_PD &= ~0x01
#define SET_PD1_PU_OFF PU_PD &= ~0x02
#define SET_PD2_PU_OFF PU_PD &= ~0x04
#define SET_PD3_PU_OFF PU_PD &= ~0x08
#define SET_PD4_PU_OFF PU_PD &= ~0x10
#define SET_PD5_PU_OFF PU_PD &= ~0x20
#define SET_PD6_PU_OFF PU_PD &= ~0x40
#define SET_PD7_PU_OFF PU_PD &= ~0x80

#define GET_PD0 (DATAD&0x01)
#define GET_PD1 (DATAD&0x02)
#define GET_PD2 (DATAD&0x04)
#define GET_PD3 (DATAD&0x08)
#define GET_PD4 (DATAD&0x10)
#define GET_PD5 (DATAD&0x20)
#define GET_PD6 (DATAD&0x40)
#define GET_PD7 (DATAD&0x80)

/**********************PD??**********************/

/***************************IO???è??????*****************************/


//IO????×?
#define TRUN_PA0 PA0 = ~PA0
#define TRUN_PA1 PA1 = ~PA1

#define TRUN_PB0 PB0 = ~PB0
#define TRUN_PB1 PB1 = ~PB1
#define TRUN_PB2 PB2 = ~PB2
#define TRUN_PB3 PB3 = ~PB3
#define TRUN_PB4 PB4 = ~PB4
#define TRUN_PB5 PB5 = ~PB5
#define TRUN_PB6 PB6 = ~PB6
#define TRUN_PB7 PB7 = ~PB7

#define TRUN_PC0 PC0 = ~PC0
#define TRUN_PC1 PC1 = ~PC1
#define TRUN_PC2 PC2 = ~PC2
#define TRUN_PC3 PC3 = ~PC3
#define TRUN_PC4 PC4 = ~PC4
#define TRUN_PC5 PC5 = ~PC5
#define TRUN_PC6 PC6 = ~PC6
#define TRUN_PC7 PC7 = ~PC7

#define TRUN_PD0 PD0 = ~PD0
#define TRUN_PD1 PD1 = ~PD1
#define TRUN_PD2 PD2 = ~PD2
#define TRUN_PD3 PD3 = ~PD3
#define TRUN_PD4 PD4 = ~PD4
#define TRUN_PD5 PD5 = ~PD5
#define TRUN_PD6 PD6 = ~PD6
#define TRUN_PD7 PD7 = ~PD7

//????°??üLED

#define LED1     PB3    //??1
#define LED2     PB4    //??1
#define LED3     PB6    //??2
#define LED4     PB7    //??3
#define LED5     PA5    //??4
#define LED6     PC2		//??5
#define LED7     PC4    //??6
#define LED8     PC5    //??6
#define LED9     PC6		//??7
#define LED10     PD0			//??7


#define CMD_DATA_READ       0x42   // 
#define CMD_DISPLAY_MODE    0x03   // 
#define CMD_DATA_SET        0x44   // 
#define CMD_ADDRESS_SET     0xC6   // 
#define CMD_DISPLAY_CTRL    0x8F   // 

#define DIO_PIN     PA4     //
#define CLK_PIN     PA3     // 
#define STB_PIN     PA2     // 

#define num0 0xEB
#define num1 0x88
#define num2 0xE5
#define num3 0xAD
#define num4 0x8E
#define num5 0x2F
#define num6 0x6F
#define num7 0x89
#define num8 0xEF
#define num9 0xAF

#define num10 0xE8
#define num11 0x88
#define num12 0xE4
#define num13 0xAC
#define num14 0x8C
#define num15 0x2C
#define num16 0x6C
#define num17 0x88
#define num18 0xEC
#define num19 0xAC

#define num20 0x03
#define num21 0x00
#define num22 0x01
#define num23 0x01
#define num24 0x02
#define num25 0x03
#define num26 0x03
#define num27 0x01
#define num28 0x03
#define num29 0x03

#define num100 0x63
#define num101 0x60
#define num102 0x03
#define num103 0x04
#define num104 0x00

#define LED1_trun  PB3 = ~PB3;
#define LED2_trun  PB4 = ~PB4;
#define LED3_trun  PB6 = ~PB6;
#define LED4_trun  PB7 = ~PB7;
#define LED5_trun  PA5 = ~PA5;
#define LED6_trun  PC2 = ~PC2;
#define LED7_trun  PC4 = ~PC4;
#define LED8_trun  PC5 = ~PC5;
#define LED9_trun  PC6 = ~PC6;
#define LED10_trun  PD0 = ~PD0;

#define KEY_HEAT1        1
#define KEY_COLD1        2
#define KEY_HEAT2        3
#define KEY_COLD2        4
#define KEY_HEAT3        5
#define KEY_COLD3        6
#define KEY_HEAT4        7
#define KEY_COLD4        8
#define KEY_HEAT5        9
#define KEY_COLD5        10
#define KEY_HEAT6        11
#define KEY_COLD6        12
#define CLEAN_START      13

// 系统状态
#define SYSTEM_STANDBY     0
#define SYSTEM_SETTING     1
#define SYSTEM_ALARM       2
#define SYSTEM_PASSWORD    3
#define SYSTEM_CLEANING    4


// 按键事件定义
#define KEY_EVENT_NONE       0
#define KEY_EVENT_SHORT      1
#define KEY_EVENT_LONG       2
// 设置子状态定义
#define SETTING_HEAT_TEMP     1
#define SETTING_COLD_TEMP     2
#define SETTING_COLD1_TEMP    3
#define SETTING_HEAT1_SETTING 4
#define SETTING_COLD1_SETTING 5
#define SETTING_HEAT2_SETTING 6
#define SETTING_COLD2_SETTING 7
#define SETTING_HEAT3_SETTING 8
#define SETTING_MIX1_CH1          9  // 1混1：气泡水配方1（水时间+气泡时间）
#define SETTING_MIX2_CH1          10  // 1混2：气泡水配方2（水时间+气泡时间）
#define SETTING_MIX1_CH2          11  // 2混1：果汁1配方1（果汁时间+水时间）
#define SETTING_MIX2_CH2          12  // 2混2：果汁1配方2（果汁时间+水时间）
#define SETTING_MIX1_CH3          13  // 3混1：果汁2配方1（果汁时间+水时间）
#define SETTING_MIX2_CH3          14  // 3混2：果汁2配方2（果汁时间+水时间）
#define SETTING_MIX1_CH4          15  // 4混1：果汁3配方1（果汁时间+水时间）
#define SETTING_MIX2_CH4          16  // 4混2：果汁3配方2（果汁时间+水时间）
#define SETTING_MIX1_CH5          17  // 5混1：果汁4配方1（果汁时间+水时间）
#define SETTING_MIX2_CH5          18  // 5混2：果汁4配方2（果汁时间+水时间）
#define SETTING_MIX3_CH5          19  // 5混3：果汁4配方3（果汁时间+水时间）
//// 新增：延时设置页面（分三页）
//#define SETTING_DELAY_POWDER  12  // 延时出粉设置（4个通道）
//#define SETTING_DELAY_IDLE    13  // 延时空闲设置（4个通道）
//#define SETTING_DELAY_WATER   14  // 延时出水设置（4个通道）
// 机器设置页面
#define MACHINE_SETTINGS_PAGE1      20
//#define MACHINE_SETTINGS_PAGE2      16
//#define MACHINE_SETTINGS_PAGE3      17
//#define MACHINE_SETTINGS_PAGE4      18
//#define MACHINE_SETTINGS_PAGE5      19
//#define MACHINE_SETTINGS_PAGE6      20

// 设置子项定义
#define SET_HEAT_TEMP_UPPER   0
#define SET_HEAT_TEMP_LOWER   1
#define SET_COLD_TEMP_UPPER   2
#define SET_COLD_TEMP_LOWER   3
#define SET_COLD1_TEMP_UPPER   4
#define SET_COLD1_TEMP_LOWER   5
#define SET_POWDER            6
#define SET_WATER             7
#define SET_POWDER1            8
#define SET_WATER1             9
#define SET_POWDER2            10
#define SET_WATER2             11
#define SET_POWDER3            12
#define SET_WATER3             13
#define SET_POWDER4            14
#define SET_WATER4             15
#define SET_MIX1_CH1_MAIN         16  // 1混1主成分（水）时间
#define SET_MIX1_CH1_AUX          17  // 1混1辅料（气泡）时间
#define SET_MIX2_CH1_MAIN         18  // 1混2主成分（水）时间
#define SET_MIX2_CH1_AUX          19  // 1混2辅料（气泡）时间
#define SET_MIX1_CH2_MAIN         20  // 2混1主成分（果汁1）时间
#define SET_MIX1_CH2_AUX          21  // 2混1辅料（水）时间
#define SET_MIX2_CH2_MAIN         22  // 2混2主成分（果汁1）时间
#define SET_MIX2_CH2_AUX          23  // 2混2辅料（水）时间
#define SET_MIX1_CH3_MAIN         24  // 3混1主成分（果汁2）时间
#define SET_MIX1_CH3_AUX          25  // 3混1辅料（水）时间
#define SET_MIX2_CH3_MAIN         26  // 3混2主成分（果汁2）时间
#define SET_MIX2_CH3_AUX          27  // 3混2辅料（水）时间
#define SET_MIX1_CH4_MAIN         28  // 4混1主成分（果汁3）时间
#define SET_MIX1_CH4_AUX          29  // 4混1辅料（水）时间
#define SET_MIX2_CH4_MAIN         30  // 4混2主成分（果汁3）时间
#define SET_MIX2_CH4_AUX          31  // 4混2辅料（水）时间
#define SET_MIX1_CH5_MAIN         32  // 5混1主成分（果汁4）时间
#define SET_MIX1_CH5_AUX          33  // 5混1辅料（水）时间
#define SET_MIX2_CH5_MAIN         34  // 5混2主成分（果汁4）时间
#define SET_MIX2_CH5_AUX          35  // 5混2辅料（水）时间
#define SET_MIX3_CH5_MAIN         36  // 5混3主成分（果汁4）时间
#define SET_MIX3_CH5_AUX          37  // 5混3辅料（水）时间


//#define SET_DELAY_POWDER_CH1   30  // 通道1延时出粉时间
//#define SET_DELAY_POWDER_CH2   31  // 通道2延时出粉时间
//#define SET_DELAY_POWDER_CH3   32  // 通道3延时出粉时间
//#define SET_DELAY_POWDER_CH4   33  // 通道4延时出粉时间
//// 延时空闲设置索引（4个通道）
//#define SET_DELAY_IDLE_CH1     34  // 通道1延时空闲时间
//#define SET_DELAY_IDLE_CH2     35  // 通道2延时空闲时间
//#define SET_DELAY_IDLE_CH3     36  // 通道3延时空闲时间
//#define SET_DELAY_IDLE_CH4     37  // 通道4延时空闲时间
//// 延时出水设置索引（4个通道）
//#define SET_DELAY_WATER_CH1    38  // 通道1延时出水时间
//#define SET_DELAY_WATER_CH2    39  // 通道2延时出水时间
//#define SET_DELAY_WATER_CH3    40  // 通道3延时出水时间
//#define SET_DELAY_WATER_CH4    41  // 通道4延时出水时间

//#define SET_PASSWORD_FUNC           42
//#define SET_CUP_CONTROL             43
//#define SET_AUTO_CLEAN              44
//#define SET_COMPRESSOR              45
//#define SET_WATER_PUMP              46
//#define SET_LIGHT_BOX               47
//#define SET_FAN1                    48
//#define SET_FAN2                    49
//#define SET_FAN3                    50
//#define SET_FAN4                    51
//#define SET_LOCK_POWDER1            52
//#define SET_LOCK_POWDER2            53
//#define SET_LOCK_POWDER3            54
//#define SET_LOCK_POWDER4            55
//#define SET_DELAY1                  56
//#define SET_DELAY2                  57
//#define SET_DELAY3                  58
//#define SET_DELAY4                  59
//#define SET_INTERMITTENT_POWDER1    60
//#define SET_INTERMITTENT_POWDER2    61
//#define SET_INTERMITTENT_POWDER3    62
//#define SET_INTERMITTENT_POWDER4    63


#define MACHINE_SETTINGS_COUNT      22
#define PASSWORD_LENGTH 3
#define PASSWORD_TIMEOUT 3000  // 30秒超时（假设每10ms调用一次）
// 密码输入状态
#define PASSWORD_INPUT 0
#define PASSWORD_VERIFY 1

// 添加密码状态变量声明
extern uchar password_input[PASSWORD_LENGTH];
extern uchar password_index;
extern uchar password_state;
extern bit password_correct;
// ????±????ù?÷
extern uchar system_state;
extern uchar current_page;
extern uchar current_channel;
extern uchar password_attempts;
extern uchar password_locked;  // ???? uchar
//extern uchar led_enabled;      // ???? uchar
extern uchar auto_clean_enabled;
extern uchar cup_control_enabled;


// ?????à??
extern uint display_left;
extern uint display_right;
extern uchar display_mode;

// °??ü?à??
extern unsigned char KEY_NUM;
extern uint key_press_time;




extern void Project(void);
extern bit IsTouch;
extern uchar UART0_Send_Data;


extern uchar KEY_NUM;
extern uint number_data[11];
extern xdata uchar powder[8];
extern xdata uchar water[8];
extern uchar keys_data;
extern uchar k_f;
extern uchar send_once;
extern uchar led_flash;
extern uchar run_flag;
extern uchar led1_flash;
extern uchar led2_flash;
extern uchar led3_flash;
extern uchar led4_flash;
extern uchar led5_flash;
extern uchar led6_flash;
extern uchar led7_flash;
extern uchar led8_flash;
extern uchar led9_flash;
extern uchar led10_flash;
void KEY_SCAN(void);
void KeyProcessHandler(void);
void HandleShortPress(uchar keyValue);
void HandleLongPressStart(uchar keyValue);
void HandleLongPressRelease(uchar keyValue);
void HandleLongPressContinuous(void);
void Delay_us(uint us);
void Delay_ms(uint ms);
void Send_massage(void);
void HandleStandbyState(void);
void HandleSettingState(void);
void HandlePasswordState(void);
void HandleCleanState(void);
void sys_chose(void);
void UpdateSettingDisplay(void);
void ChangeSettingValue(uint change);
void ShowTempSetting(uchar *title, uchar upper_value, uchar lower_value,uchar real_temp);
void ShowChannelSetting(uchar *title, uchar channel_num);
// 新增：显示延时设置函数（分三页）
void ShowDelayPowderSetting(void);
void ShowDelayIdleSetting(void);
void ShowDelayWaterSetting(void);
void ShowMachineSettings(void);
void ResetAllDisplayFlags(void);
void HandleMixRecipeChange(uint change);
void ShowMixRecipeSetting(uchar *title, uchar channel_num, uchar recipe_num);
#endif