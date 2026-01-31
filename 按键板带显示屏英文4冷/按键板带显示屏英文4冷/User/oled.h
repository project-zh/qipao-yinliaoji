
#ifndef __OLED_H
#define __OLED_H			  	 
#define USE_HORIZONTAL  	 0 //	设置显示方向：0-正常，1-旋转180度
#define COLOR_STATE        0 // 设置显示模式：0-正常显示，1-反色显示
 
//--------------OLED参数定义---------------------
#define PAGE_SIZE    8
#define XLevelL		   0x00
#define XLevelH		   0x10
#define YLevel       0xB0
#define	Brightness	 0xFF 
#define WIDTH 	     128
#define HEIGHT 	     64	

//-------------写命令和数据定义-------------------
#define OLED_CMD     0	//写命令
#define OLED_DATA    1	//写数据 
   						  
//OLED控制用函数
void OLED_WR_Byte(unsigned char dat,unsigned char cmd);     							   		    
void OLED_Display_On(void);
void OLED_Display_Off(void);
void OLED_Set_Pos(unsigned char x, unsigned char y);   							   		    
void OLED_Init(void);
void OLED_Set_Pixel(unsigned char x, unsigned char y,unsigned char color);
void OLED_Display(void);
void OLED_Clear(unsigned char dat);  
void OLED_Set_Direction(unsigned char dir);
void OLED_turn_color(unsigned char state);
#endif
