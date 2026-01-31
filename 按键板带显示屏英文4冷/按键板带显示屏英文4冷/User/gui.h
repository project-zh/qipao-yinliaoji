
#ifndef __GUI_H__
#define __GUI_H__


void GUI_Fill(unsigned char sx,unsigned char sy,unsigned char ex,unsigned char ey,unsigned char color);
void GUI_ShowChar(unsigned char x,unsigned char y,unsigned char chr,unsigned char Char_Size,unsigned char mode);
void GUI_ShowNum(unsigned char x,unsigned char y,unsigned long num,unsigned char len,unsigned char Size,unsigned char mode);
void GUI_ShowString(unsigned char x,unsigned char y,unsigned char *chr,unsigned char Char_Size,unsigned char mode);
void GUI_ShowFont16(unsigned char x,unsigned char y,unsigned char *s,unsigned char mode);
void GUI_ShowFont24(unsigned char x,unsigned char y,unsigned char *s,unsigned char mode);
void GUI_ShowFont32(unsigned char x,unsigned char y,unsigned char *s,unsigned char mode);
void GUI_ShowCHinese(unsigned char x,unsigned char y,unsigned char hsize,unsigned char *str,unsigned char mode);
void GUI_DrawBMP(unsigned char x,unsigned char y,unsigned char width, unsigned char height, unsigned char BMP[], unsigned char mode); 
void GUI_ClearRect(unsigned char x, unsigned char y, unsigned char width, unsigned char height);
void GUI_UpdateValue(unsigned char x, unsigned char y, unsigned long value, unsigned char len, unsigned char size, unsigned char mode);
// 添加局部刷新函数声明
void GUI_ShowChar_Direct(unsigned char x, unsigned char y, unsigned char chr, unsigned char Char_Size, unsigned char mode);
void GUI_ShowNum_Direct(unsigned char x, unsigned char y, unsigned long num, unsigned char len, unsigned char Size, unsigned char mode);
void GUI_ShowString_Direct(unsigned char x, unsigned char y, unsigned char *chr, unsigned char Char_Size, unsigned char mode);
void GUI_ShowCHinese_Direct(unsigned char x, unsigned char y, unsigned char hsize, unsigned char *str, unsigned char mode);
#endif

