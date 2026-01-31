
#include "oled.h"
#include "string.h"
#include "oledfont.h" 
#include "gui.h"
void GUI_Fill(unsigned char sx,unsigned char sy,unsigned char ex,unsigned char ey,unsigned char color)
{  	
	unsigned char i,j,dat;			
	unsigned char width=ex-sx+1; 		//得到填充的宽度
	unsigned char height=ey-sy+1;		//高度
	if(color)
	{
		dat = 0xff;
	}
	else
	{
		dat = 0;
	}
	for(i=0;i<height;i++)
	{
		OLED_Set_Pos(sx, sy+i); 
		for(j=0;j<width;j++)
		{
				OLED_WR_Byte(dat,OLED_DATA);
		}		
	}
}

void GUI_ShowChar(unsigned char x,unsigned char y,unsigned char chr,unsigned char Char_Size,unsigned char mode)
{      	
	  unsigned char c=0,i=0,j=0;	
		c=chr-' ';//得到偏移后的值			
		if(x>WIDTH-1)
		{
			x=0;
			y=y+2;
		}
		if(Char_Size ==16)
		{
		  for(j=0;j<2;j++)
			{
				OLED_Set_Pos(x,y+j);
				for(i=0;i<8;i++)
				{
					if(mode)
					{
						OLED_WR_Byte(F8X16[c*16+i+j*8],OLED_DATA);
					}
					else
					{
						OLED_WR_Byte(~(F8X16[c*16+i+j*8]),OLED_DATA);
					}
				}
			}
		 }
		 else 
		 {	
				OLED_Set_Pos(x,y);
				for(i=0;i<6;i++)
				{
				  if(mode)
					{
						OLED_WR_Byte(F6x8[c][i],OLED_DATA);
					}
					else
					{
						OLED_WR_Byte(~(F6x8[c][i]),OLED_DATA);
					}
				}
		}
}

void GUI_ShowString(unsigned char x,unsigned char y,unsigned char *chr,unsigned char Char_Size,unsigned char mode)
{
	unsigned char j=0,csize;
	if(Char_Size == 16)
  {
	  csize = Char_Size/2;
	}
  else if(Char_Size == 8)
  {
	  csize = Char_Size/2+2;
	}
	else
	{
		return;
	}
	while (chr[j]!='\0')
	{		
		GUI_ShowChar(x,y,chr[j],Char_Size,mode);
		x+=csize;
		if(x>120)
		{
			x=0;
			y+=Char_Size/8;
		}
		j++;
	}
}


static unsigned long mypow(unsigned char m,unsigned char n)
{
	unsigned long result=1;	 
   while(n--) {
        result *= m;
        // 防止溢出，如果结果太大就返回最大值
        if(result > 1000000000UL) {
            return 1000000000UL;
        }
    } 
	return result;
}

	 
void GUI_ShowNum(unsigned char x, unsigned char y, unsigned long num, unsigned char len, unsigned char Size, unsigned char mode)
{         
    unsigned char t, temp;
    unsigned char enshow = 0, csize;
    unsigned long divisor = 1;
    unsigned char i;
    
    if(Size == 16) {
        csize = Size/2;
    } else if(Size == 8) {
        csize = Size/2 + 2;
    } else {
        return;
    }
    
    // 计算除数
    for(i = 1; i < len; i++) {
        divisor *= 10;
    }
    
    for(t = 0; t < len; t++) {
        temp = (num / divisor) % 10;
        divisor /= 10;
        
        if(enshow == 0 && t < (len - 1)) {
            if(temp == 0) {
                GUI_ShowChar(x + csize * t, y, ' ', Size, mode);
                continue;
            } else {
                enshow = 1;
            }
        }
        GUI_ShowChar(x + csize * t, y, temp + '0', Size, mode);
    }
}

void GUI_ShowFont16(unsigned char x,unsigned char y,unsigned char *s,unsigned char mode)
{
	unsigned char i,j,k,tmp;
	unsigned int num;
	num = sizeof(cfont16)/sizeof(typFNT_GB16);
  for(i=0;i<num;i++)
	{
		if((cfont16[i].Index[0]==*s)&&(cfont16[i].Index[1]==*(s+1)))
		{
			for(k=0;k<2;k++)
			{
			  OLED_Set_Pos(x,y+k);
				for(j=0;j<16;j++)
				{
					if(mode)
					{
						tmp = cfont16[i].Msk[j+k*16];
					}
					else
					{
						tmp = ~(cfont16[i].Msk[j+k*16]);
					}
					OLED_WR_Byte(tmp,OLED_DATA);
				}
			}	
			break;
		}	
	}
}

void GUI_ShowFont24(unsigned char x,unsigned char y,unsigned char *s,unsigned char mode)
{
	unsigned char i,j,k,tmp;
	unsigned int num;
	num = sizeof(cfont24)/sizeof(typFNT_GB24);
  for(i=0;i<num;i++)
	{
		if((cfont24[i].Index[0]==*s)&&(cfont24[i].Index[1]==*(s+1)))
		{
			for(k=0;k<3;k++)
			{
			  OLED_Set_Pos(x,y+k);
				for(j=0;j<24;j++)
				{
					if(mode)
					{
						tmp = cfont24[i].Msk[j+k*24];
					}
					else
					{
						tmp = ~(cfont24[i].Msk[j+k*24]);
					}
					OLED_WR_Byte(tmp,OLED_DATA);
				}
			}	
			break;
		}	
	}
}

void GUI_ShowFont32(unsigned char x,unsigned char y,unsigned char *s,unsigned char mode)
{
	unsigned char i,j,k,tmp;
	unsigned int num;
	num = sizeof(cfont32)/sizeof(typFNT_GB32);
  for(i=0;i<num;i++)
	{
		if((cfont32[i].Index[0]==*s)&&(cfont32[i].Index[1]==*(s+1)))
		{
			for(k=0;k<4;k++)
			{
			  OLED_Set_Pos(x,y+k);
				for(j=0;j<32;j++)
				{
					if(mode)
					{
						tmp = cfont32[i].Msk[j+k*32];
					}
					else
					{
						tmp = ~(cfont32[i].Msk[j+k*32]);
					}
					OLED_WR_Byte(tmp,OLED_DATA);
				}
			}	
			break;
		}	
	}
}

  		   
void GUI_ShowCHinese(unsigned char x,unsigned char y,unsigned char hsize,unsigned char *str,unsigned char mode)
{ 
	while(*str!='\0')
	{
		if(hsize == 16)
		{
			GUI_ShowFont16(x,y,str,mode);
		}
		else if(hsize == 24)
		{
			GUI_ShowFont24(x,y,str,mode);
		}
		else if(hsize == 32)
		{
			GUI_ShowFont32(x,y,str,mode);
		}
		else
		{
			return;
		}
		x+=hsize;
		if(x>WIDTH-hsize)
		{
			x=0;
			y+=hsize/8;
		}
		str+=2;
	}			
}

void GUI_DrawBMP(unsigned char x,unsigned char y,unsigned char width, unsigned char height, unsigned char BMP[], unsigned char mode)
{ 	
 unsigned char i,j;
 unsigned char tmp;
 for(i=0;i<(height+7)/8;i++)
 {
		OLED_Set_Pos(x,y+i);
		for(j=0;j<width;j++)
		{
		    if(mode)
				{
					tmp = BMP[i*width+j];
				}
				else
				{
					tmp = ~(BMP[i*width+j]);
				}
				OLED_WR_Byte(tmp,OLED_DATA);
		}
 } 
}
// 清除指定矩形区域
void GUI_ClearRect(unsigned char x, unsigned char y, unsigned char width, unsigned char height)
{  	
    unsigned char i,j,dat=0x00;			
    for(i=0;i<height;i++)
    {
        OLED_Set_Pos(x, y+i); 
        for(j=0;j<width;j++)
        {
            OLED_WR_Byte(dat,OLED_DATA);
        }		
    }
}

// 直接绘制字符（用于局部刷新）
void GUI_ShowChar_Direct(unsigned char x, unsigned char y, unsigned char chr, unsigned char Char_Size, unsigned char mode)
{      	
	  unsigned char c=0,i=0,j=0;	
		c=chr-' ';			
		if(Char_Size ==16)
		{
		  for(j=0;j<2;j++)
			{
				OLED_Set_Pos(x,y+j);
				for(i=0;i<8;i++)
				{
					if(mode)
					{
						OLED_WR_Byte(F8X16[c*16+i+j*8],OLED_DATA);
					}
					else
					{
						OLED_WR_Byte(~(F8X16[c*16+i+j*8]),OLED_DATA);
					}
				}
			}
		 }
		 else 
		 {	
				OLED_Set_Pos(x,y);
				for(i=0;i<6;i++)
				{
				  if(mode)
					{
						OLED_WR_Byte(F6x8[c][i],OLED_DATA);
					}
					else
					{
						OLED_WR_Byte(~(F6x8[c][i]),OLED_DATA);
					}
				}
		}
}

// 直接绘制字符串
void GUI_ShowString_Direct(unsigned char x, unsigned char y, unsigned char *chr, unsigned char Char_Size, unsigned char mode)
{
	unsigned char j=0,csize;
	if(Char_Size == 16)
  {
	  csize = Char_Size/2;
	}
  else if(Char_Size == 8)
  {
	  csize = Char_Size/2+2;
	}
	else
	{
		return;
	}
	while (chr[j]!='\0')
	{		
		GUI_ShowChar_Direct(x,y,chr[j],Char_Size,mode);
		x+=csize;
		if(x>120)
		{
			x=0;
			y+=Char_Size/8;
		}
		j++;
	}
}

// 直接显示数字（用于局部刷新）
void GUI_ShowNum_Direct(unsigned char x, unsigned char y, unsigned long num, unsigned char len, unsigned char Size, unsigned char mode)
{         
    unsigned char t, temp;
    unsigned char enshow = 0, csize;
    unsigned long divisor = 1;
    unsigned char i;
    
    if(Size == 16) {
        csize = Size/2;
    } else if(Size == 8) {
        csize = Size/2 + 2;
    } else {
        return;
    }
    
    // 计算除数
    for(i = 1; i < len; i++) {
        divisor *= 10;
    }
    
    for(t = 0; t < len; t++) {
        temp = (num / divisor) % 10;
        divisor /= 10;
        
        if(enshow == 0 && t < (len - 1)) {
            if(temp == 0) {
                GUI_ShowChar_Direct(x + csize * t, y, ' ', Size, mode);
                continue;
            } else {
                enshow = 1;
            }
        }
        GUI_ShowChar_Direct(x + csize * t, y, temp + '0', Size, mode);
    }
}

// 直接显示汉字（用于局部刷新）
void GUI_ShowCHinese_Direct(unsigned char x,unsigned char y,unsigned char hsize,unsigned char *str,unsigned char mode)
{ 
	while(*str!='\0')
	{
		if(hsize == 16)
		{
			GUI_ShowFont16(x,y,str,mode);
		}
		else if(hsize == 24)
		{
			GUI_ShowFont24(x,y,str,mode);
		}
		else if(hsize == 32)
		{
			GUI_ShowFont32(x,y,str,mode);
		}
		else
		{
			return;
		}
		x+=hsize;
		if(x>WIDTH-hsize)
		{
			x=0;
			y+=hsize/8;
		}
		str+=2;
	}			
}

// 更新数值（局部刷新专用）
void GUI_UpdateValue(unsigned char x, unsigned char y, unsigned long value, unsigned char len, unsigned char size, unsigned char mode)
{
    // 清除原有数值区域
    unsigned char csize;
    if(size == 16) {
        csize = size/2;
    } else if(size == 8) {
        csize = size/2 + 2;
    } else {
        return;
    }
    
    // 清除区域
    GUI_ClearRect(x, y, csize * len, 16);
    
    // 显示新数值
    GUI_ShowNum_Direct(x, y, value, len, size, mode);
}

