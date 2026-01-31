#include "wifi.h"
#include "adc.h"
#include "adc_m.h"
#include "water_level.h"
#include "usart.h"
#include "communication.h"
#include "tim.h"
#define WifiTxBuff			Uart0TxBuff
#define WIFI_UartTxMax			UART0_TxBuffMax 
#define MCU_SEND_BUF_SIZE 256
unsigned char MCU_SEND_BUF[256];
unsigned char Wifi_channel = 0;
unsigned char clean_state=0;
#define WIFI_Ack   0xA5
#define WIFI_Send  0x5A
uint8_t Cmd_rst=0;
uint8_t Cmd_lock=0;
extern uint8_t cold_temp_min, cold_temp_max, hot_temp_min, hot_temp_max, cold_temp_min1, cold_temp_max1;
extern uint8_t hot_temp_low,cold_temp_high;
extern int temp_hot,temp_cold,temp_cold1,temp_cold2;
extern uint16_t hot_temp_state,cold_temp_state;
extern uint8_t WriteICfBuf;
typedef struct {
	unsigned char Cmd;
	unsigned char Code;
} St_WifiTable;
St_WifiTable WifiTable[] = {
	{ WIFI_Ack,  0xa0 },
	{ WIFI_Ack,  0xb1 },
	{ WIFI_Ack,  0xb2 },
	{ WIFI_Ack,  0xc0 },
	{ WIFI_Ack,  0xc2 },
	{ WIFI_Ack,  0xd0 },
	{ WIFI_Ack,  0xc1 },
	{ WIFI_Ack,  0xc3 },
	{ WIFI_Ack,  0xc4 },
	{	WIFI_Ack,	 0xb3 },
	{	WIFI_Ack,	 0xc5 },
	{	WIFI_Ack,	 0xc6 },
	{	WIFI_Ack,	 0xd1 },
	{	WIFI_Ack,	 0xA1 },
	{	WIFI_Ack,	 0xA2 },
	{	WIFI_Ack,	 0xA3 },
};
#define WIFI_TableMax (sizeof(WifiTable)/sizeof(WifiTable[0]))

extern uint16_t powder_time[12];
extern uint16_t water_time[12];
extern uint8_t making_flag;
unsigned char Clean_flag = 0;
extern uint16_t Clean_channel;
unsigned char CleanState_flag = 0;//1为全部清洗，2为单通道清洗
//unsigned char C_fan_1 = 0, C_fan_2 = 0, C_fan_3 = 0, C_fan_4 = 0,C_fan_5 = 0, C_fan_6 = 0;
unsigned char pump_flag = 0, powder_flag = 0, mix_flag = 0;
unsigned char powder_onflag[12] ={1,1,1,1,1,1,1,1,1,1,1,1};//锁粉
unsigned char water_interflag[12]={1,1,1,1,1,1,1,1,1,1,1,1};
unsigned char powder_interflag[12]={1,1,1,1,1,1,1,1,1,1,1,1};
unsigned char AUTO_Clean_flag = 0;
unsigned char compressor_flag = 1;
unsigned char stop_run = 0;
unsigned char mec_state = 0;
unsigned char key_channel = 0;
unsigned char speed_mixdelay[12]={5,5,5,10,10,10,10,10,10,10,10,10} ;
unsigned char make_mode[12]={0,0,0,0,0,0,0,0,0,0,0,0};
unsigned char allow_cup[12]={10,10,10,10,10,10,100,10,10,10,10,10};
unsigned char hot_run = 0;
unsigned char cold_run = 0;
uint16_t save_mode[12];
unsigned int crc = 0;
unsigned char Remainder=0;
// 命令枚举与命令码对应关系表
// 枚举值         | 命令码/功能码 | 说明
// --------------------------------------
// WIFI_CmdTim    | 0xa0          | 心跳
// WIFI_CmdSet    | 0xb1          | 设置参数
// WIFI_CmdRead   | 0xb2          | 读取参数
// WIFI_CmdWork   | 0xc0          | 制作
// MCU_Require    | 0xc2          | MCU请求
// WIFI_CmdMode   | 0xd0          | 模式
// WIFI_CmdWash   | 0xc1          | 清洗
// WIFI_CmdFanEn  | 0xc3          | 风扇
// WIFI_CmddmFEn  | 0xc4          | 多风扇
// WIFI_CmdSave   | 0xb3          | 保存
// WIFI_CmdCIP    | 0xc5          | 杀菌
// WIFI_CmdConsec | 0xc6          | 连续出杯
// WIFI_CmdUp     | 0xd1          | 升级
//

typedef enum
{
	WIFI_CmdTim ,	//心跳
	WIFI_CmdSet ,	//设置参数
	WIFI_CmdRead,  //读取参数
	WIFI_CmdWork,	//制作 
	MCU_Require ,     
	WIFI_CmdMode,	//模式
	WIFI_CmdWash,  //清洗
	WIFI_CmdFanEn,//风扇
	WIFI_CmddmFEn,
	WIFI_CmdSave,//保存
	WIFI_CmdCIP,//杀菌
	WIFI_CmdConsec,//连续出杯
	WIFI_CmdUp,
	WIFI_CUP,
	WIFI_RST,
	WIFI_Lock,
}En_WifiCmd;
void WIFIDeal(void)
{
	 WIFIRec();	//WIFI接收处理
	 MCU_SEND();	//WIFI发送处理
}

void WIFIRec(void)
{
	unsigned int i;

	for (i = 0; i < WIFI_TableMax; i++)
	{
		if (WifiTable[i].Code != Uart1RxBuff[8])
			continue;
		switch (i)
		{
		case WIFI_CmdTim:
			if(Uart1RxBuff[18]&0x01){allow_cup[0]=1;}else{allow_cup[0]=0;}
			if(Uart1RxBuff[18]&0x02){allow_cup[1]=1;}else{allow_cup[1]=0;}
			if(Uart1RxBuff[18]&0x04){allow_cup[2]=1;}else{allow_cup[2]=0;}
			if(Uart1RxBuff[18]&0x08){allow_cup[3]=1;}else{allow_cup[3]=0;}
			if(Uart1RxBuff[18]&0x10){allow_cup[4]=1;}else{allow_cup[4]=0;}
			if(Uart1RxBuff[18]&0x20){allow_cup[5]=1;}else{allow_cup[5]=0;}
			if(Uart1RxBuff[18]&0x40){allow_cup[6]=1;}else{allow_cup[6]=0;}
			break;
		case WIFI_CmdSet:
			if((Uart1RxBuff[60]>=0)&&(Uart1RxBuff[62]>=0)&&(Uart1RxBuff[64]>=0)&&
				(Uart1RxBuff[66]>=0)&&(Uart1RxBuff[60]<=100)&&(Uart1RxBuff[62]<=100)&&
			(Uart1RxBuff[64]<=100)&&(Uart1RxBuff[66]<=100)&&(Uart1RxBuff[68]>=0)&&
			(Uart1RxBuff[68]<=100)&&(Uart1RxBuff[70]>=0)&&(Uart1RxBuff[70]<=100))
			{
			   	cold_temp_min=Uart1RxBuff[60];
			   	cold_temp_max=Uart1RxBuff[62];//热水
			   	hot_temp_min=Uart1RxBuff[64];
			   	hot_temp_max=Uart1RxBuff[66];//冷水
				cold_temp_min1=Uart1RxBuff[68];
				cold_temp_max1=Uart1RxBuff[70];//冷藏
			}
			break;
		case WIFI_CmdRead:
			break;
		case WIFI_CmdWork:
			Wifi_channel = Uart1RxBuff[12];
			if(Wifi_channel==1||Wifi_channel==2)
			{
				mixdelay[Wifi_channel-1]=(Uart1RxBuff[15]);
				mixdelay_block[Wifi_channel-1]=(Uart1RxBuff[13]);
				washdelay[Wifi_channel-1]=(Uart1RxBuff[11]);
				water_time[Wifi_channel-1] = (Uart1RxBuff[16]);
				powder_time[Wifi_channel-1] = (Uart1RxBuff[14]);
				speed_mixdelay[Wifi_channel-1]=(Uart1RxBuff[18]);
				//speed_mixdelay[1]=(Uart1RxBuff[18]);
			}
			if(Wifi_channel==4)
			{
				water_time[2] = Uart1RxBuff[16];
				powder_time[2] = Uart1RxBuff[14];
				mixdelay[2]=Uart1RxBuff[15];
				mixdelay_block[2]=(Uart1RxBuff[13]);
				washdelay[2]=(Uart1RxBuff[11]);
				speed_mixdelay[2]=(Uart1RxBuff[18]);
			}
			if(Wifi_channel==6)
			{
				water_time[3] = Uart1RxBuff[16];
				powder_time[3] = Uart1RxBuff[14];
				mixdelay[3]=Uart1RxBuff[15];
				mixdelay_block[3]=(Uart1RxBuff[13]);
				washdelay[3]=(Uart1RxBuff[11]);
				speed_mixdelay[3]=(Uart1RxBuff[18]);
			}
			if(Wifi_channel==8)
			{
				water_time[4] = Uart1RxBuff[16];
				powder_time[4] = Uart1RxBuff[14];
				mixdelay[4]=(Uart1RxBuff[15]);
				mixdelay_block[4]=(Uart1RxBuff[13]);
				washdelay[4]=(Uart1RxBuff[11]);
				speed_mixdelay[4]=(Uart1RxBuff[18]);
			}
			if(Wifi_channel==10)
			{
				water_time[5] = Uart1RxBuff[16];
				powder_time[5] = Uart1RxBuff[14];
				mixdelay[5]=(Uart1RxBuff[15]);
				mixdelay_block[5]=(Uart1RxBuff[13]);
				washdelay[5]=(Uart1RxBuff[11]);
				speed_mixdelay[5]=(Uart1RxBuff[18]);
			}
		
		
			break;
		case MCU_Require:
			break;
		case WIFI_CmdMode:
			break;
		case WIFI_CmdWash:
			if(Uart1RxBuff[12]==0)
			{
				Emergency_Stop();
				//紧急停止
			}
			else if(Uart1RxBuff[12]==1)
			{
				Clean_flag = 1;
				Clean_channel =0;
				CleanState_flag=ORDALLWISH;//普通全通道清洗
				//开早清洗
			}
			else if(Uart1RxBuff[12]==2)
			{
				clean_state|=0x01;
				Clean_flag = 1;
				EverydayCleanFlag.delay=0;
				EverydayCleanFlag.step=STATE_STEP0_READY;//开始
				CleanState_flag=EVERYWISH;//打烊清洗
				//打烊清洗
			}
			else if(Uart1RxBuff[12]==3)
			{
				Clean_flag = 1;
				WeekCleanFlag.delay=0;
				WeekCleanFlag.step=STATE_STEP0_READY;//开始
				CleanState_flag=WEEKWISH;//打烊清洗
				clean_state|=0x01;
				//周清洗
			}
			else if(Uart1RxBuff[12]==1)
			{
				//预混壶清洗
			}
			if(Uart1RxBuff[14]==1)
			{
				Clean_flag = 1;
				CleanState_flag=ORDSIGLEWISH;//普通单通道清洗
				Clean_channel=0;//我这边从0开始为通道一
				//清洗通道1
			}
			else if(Uart1RxBuff[14]==2)
			{
				Clean_flag = 1;
				CleanState_flag=ORDSIGLEWISH;//普通单通道清洗
				Clean_channel=1;
				//清洗通道2
			}
			else if(Uart1RxBuff[14]==3)
			{
				Clean_flag = 1;
				CleanState_flag=ORDSIGLEWISH;//普通单通道清洗
				Clean_channel=2;
				//清洗通道3
			}
			else if(Uart1RxBuff[14]==4)
			{
				Clean_flag = 1;
				CleanState_flag=ORDSIGLEWISH;//普通单通道清洗
				Clean_channel=3;
				//清洗通道4
			}
			else if(Uart1RxBuff[14]==5)
			{
				Clean_flag = 1;
				CleanState_flag=ORDSIGLEWISH;//普通单通道清洗
				Clean_channel=4;
				//清洗通道5
			}
			else if(Uart1RxBuff[14]==6)
			{
				Clean_flag = 1;
				CleanState_flag=ORDSIGLEWISH;//普通单通道清洗
				Clean_channel=5;
				//清洗通道6
			}
			else if(Uart1RxBuff[14]==7)
			{
				Clean_flag = 1;
				Clean_channel =0;
				CleanState_flag=ORDALLWISH;//普通全通道清洗
				//清洗全部通道
			}
//			if(Uart1RxBuff[12]==1)
//			{
//				Clean_flag = 1;
//				DealReciveData(ALLWISH);
//			}
			
			break;
		case WIFI_CmdFanEn:
			if(Uart1RxBuff[11]==0)
			{
			}
			else
			{
				if(Uart1RxBuff[12]&0x01) C_fan_1 = 1; else C_fan_1 = 0;
				if(Uart1RxBuff[12]&0x02) C_fan_2 = 1; else C_fan_2 = 0;
				if(Uart1RxBuff[12]&0x04) C_fan_3 = 1; else C_fan_3 = 0;
				if(Uart1RxBuff[12]&0x08) C_fan_4 = 1; else C_fan_4 = 0;
				if(Uart1RxBuff[12]&0x10) C_fan_5 = 1; else C_fan_5 = 0;
				if(Uart1RxBuff[12]&0x20) C_fan_6 = 1; else C_fan_6 = 0;//风扇
				if(Uart1RxBuff[12]&0x40) AUTO_Clean_flag= 1; else AUTO_Clean_flag = 0;//自动清洗
				
				
				if(Uart1RxBuff[13]&0x01){ powder_onflag[0]=1;powder_onflag[1]=1;} else{ powder_onflag[0]=0;powder_onflag[1]=0;}
				if(Uart1RxBuff[13]&0x02) powder_onflag[2]=1; else powder_onflag[2]=0;
				if(Uart1RxBuff[13]&0x04) powder_onflag[3]=1; else powder_onflag[3]=0;
				if(Uart1RxBuff[13]&0x08) powder_onflag[4]=1; else powder_onflag[4]=0;
				if(Uart1RxBuff[13]&0x10) powder_onflag[5]=1; else powder_onflag[5]=0;
				if(Uart1RxBuff[13]&0x20) powder_onflag[6]=1; else powder_onflag[6]=0;//锁粉通道开关
				if(Uart1RxBuff[13]&0x40) pump_flag=1; else pump_flag=0;//水泵
				
				
				if(Uart1RxBuff[14]&0x01) {powder_interflag[0]=1; powder_interflag[1]=1;}else{ powder_interflag[0]=0; powder_interflag[1]=0;}
				if(Uart1RxBuff[14]&0x02) powder_interflag[2]=1; else powder_interflag[2]=0;
				if(Uart1RxBuff[14]&0x04) powder_interflag[3]=1; else powder_interflag[3]=0;
				if(Uart1RxBuff[14]&0x08) powder_interflag[4]=1; else powder_interflag[4]=0;
				if(Uart1RxBuff[14]&0x10) powder_interflag[5]=1; else powder_interflag[5]=0;
				if(Uart1RxBuff[14]&0x20) powder_interflag[6]=1; else powder_interflag[6]=0;//断续出粉
				if(Uart1RxBuff[14]&0x40) compressor_flag=1; else compressor_flag=0;//压缩机
				
	
				if(Uart1RxBuff[15]&0x01) {water_interflag[0]=1;water_interflag[1]=1;} else {water_interflag[0]=0;water_interflag[1]=0;}
				if(Uart1RxBuff[15]&0x02) water_interflag[2]=1; else water_interflag[2]=0;
				if(Uart1RxBuff[15]&0x04) water_interflag[3]=1; else water_interflag[3]=0;
				if(Uart1RxBuff[15]&0x08) water_interflag[4]=1; else water_interflag[4]=0;
				if(Uart1RxBuff[15]&0x10) water_interflag[5]=1; else water_interflag[5]=0;
				if(Uart1RxBuff[15]&0x20) water_interflag[6]=1; else water_interflag[6]=0;//断续出水
				if(Uart1RxBuff[15]&0x40) mix_flag=1; else mix_flag=0;//搅拌
			}
			break;
		case WIFI_CmddmFEn:
			break;
		case WIFI_CmdSave:
			Wifi_channel = Uart1RxBuff[12];
			if(Wifi_channel==1||Wifi_channel==2)
			{
				mixdelay[Wifi_channel-1]=(Uart1RxBuff[15]);
				mixdelay_block[Wifi_channel-1]=(Uart1RxBuff[13]);
				washdelay[Wifi_channel-1]=(Uart1RxBuff[11]);
				water_time[Wifi_channel-1] = (Uart1RxBuff[16]);
				powder_time[Wifi_channel-1] = (Uart1RxBuff[14]);
				save_mode[Wifi_channel-1]=Uart1RxBuff[17];
				speed_mixdelay[0]=(Uart1RxBuff[18]);
				speed_mixdelay[1]=(Uart1RxBuff[18]);
			}
			if(Wifi_channel==4)
			{
				water_time[2] = Uart1RxBuff[16];
				powder_time[2] = Uart1RxBuff[14];
				mixdelay[2]=Uart1RxBuff[15];
				mixdelay_block[2]=(Uart1RxBuff[13]);
				washdelay[2]=(Uart1RxBuff[11]);
				save_mode[2]=Uart1RxBuff[17];
				speed_mixdelay[2]=(Uart1RxBuff[18]);
			}
			if(Wifi_channel==6)
			{
				water_time[3] = Uart1RxBuff[16];
				powder_time[3] = Uart1RxBuff[14];
				mixdelay[3]=Uart1RxBuff[15];
				mixdelay_block[3]=(Uart1RxBuff[13]);
				washdelay[3]=(Uart1RxBuff[11]);
				save_mode[3]=Uart1RxBuff[17];
				speed_mixdelay[3]=(Uart1RxBuff[18]);
			}
			if(Wifi_channel==8)
			{
				water_time[4] = Uart1RxBuff[16];
				powder_time[4] = Uart1RxBuff[14];
				mixdelay[4]=(Uart1RxBuff[15]);
				mixdelay_block[4]=(Uart1RxBuff[13]);
				washdelay[4]=(Uart1RxBuff[11]);
				save_mode[4]=Uart1RxBuff[17];
				speed_mixdelay[4]=(Uart1RxBuff[18]);
			}
			if(Wifi_channel==10)
			{
				water_time[5] = Uart1RxBuff[16];
				powder_time[5] = Uart1RxBuff[14];
				mixdelay[5]=(Uart1RxBuff[15]);
				mixdelay_block[5]=(Uart1RxBuff[13]);
				washdelay[5]=(Uart1RxBuff[11]);
				save_mode[5]=Uart1RxBuff[17];
				speed_mixdelay[5]=(Uart1RxBuff[18]);
			}
			if(Wifi_channel==11)
			{
				water_time[6] = Uart1RxBuff[16];
			}
			break;
		case WIFI_CmdCIP:
			break;
		case WIFI_CmdConsec:
			Wifi_channel = Uart1RxBuff[11];
		Remainder	=Uart1RxBuff[12];
		cnt_10s=0;
			break;
		case WIFI_CUP:
			allow_cup[0]=Uart1RxBuff[11];
			allow_cup[1]=Uart1RxBuff[12];
			allow_cup[2]=Uart1RxBuff[14];
			allow_cup[3]=Uart1RxBuff[16];
			allow_cup[4]=Uart1RxBuff[18];
			allow_cup[5]=Uart1RxBuff[20];
		case WIFI_RST:
			Cmd_rst=Uart1RxBuff[12];
		break;
		case WIFI_Lock:
			Cmd_lock=Uart1RxBuff[12];
			break;
		default:	
			break;
		}
	}
}






void MCU_SEND(void)
{
	int i;
	MCU_SEND_BUF[200]=0;
	for (i = 0; i < WIFI_TableMax; i++)
	{
		if (WifiTable[i].Code != Uart1RxBuff[8])
		continue;
		
		
		switch(i)
{
		case WIFI_CmdTim:
   {
		int j;
		MCU_SEND_BUF[0]=0xCC;
		MCU_SEND_BUF[1]=0x00;
		MCU_SEND_BUF[2]=0x00;
		MCU_SEND_BUF[3]=0x00;
		MCU_SEND_BUF[4]=0x00;
		MCU_SEND_BUF[5]=0x00;
		MCU_SEND_BUF[6]=0x65;
		MCU_SEND_BUF[7]=Uart1RxBuff[7];
		//MCU_SEND_BUF[7]=0;
		MCU_SEND_BUF[8]=0xA0;
		MCU_SEND_BUF[9]=0x00;
		MCU_SEND_BUF[10]=0x61;
		MCU_SEND_BUF[11]=0x00; 
		MCU_SEND_BUF[12]=0x00;
		MCU_SEND_BUF[13]=0x00;
		MCU_SEND_BUF[14]=0x0A;  
		MCU_SEND_BUF[15]=0x6B;
		MCU_SEND_BUF[16]=0xD3;
		MCU_SEND_BUF[17]=0x56;
		MCU_SEND_BUF[18]=0x72;  
		MCU_SEND_BUF[19]=0x28;
		MCU_SEND_BUF[20]=0x4C;
		MCU_SEND_BUF[21]=0x41;
		MCU_SEND_BUF[22]=0x23;  
		MCU_SEND_BUF[23]=0xAA;
		MCU_SEND_BUF[24]=0xC7;
		MCU_SEND_BUF[25]=0xB4;
		MCU_SEND_BUF[26]=0xD6;  
		MCU_SEND_BUF[27]=0x9C;
		MCU_SEND_BUF[28]=0x99;
		MCU_SEND_BUF[29]=0x2C;
		MCU_SEND_BUF[30]=0x83;   
		MCU_SEND_BUF[31]=0x00;  
		MCU_SEND_BUF[32]=0x00; 
		MCU_SEND_BUF[33]=0x00;  
		MCU_SEND_BUF[34]=0x00;
		MCU_SEND_BUF[35]=0x00;
		MCU_SEND_BUF[36]=0x00;
		MCU_SEND_BUF[37]=0x00;
		MCU_SEND_BUF[38]=0x00; 
		MCU_SEND_BUF[39]=0x00;  
		MCU_SEND_BUF[40]=0x00; 
		MCU_SEND_BUF[41]=0x00;
		MCU_SEND_BUF[42]=0x00;
		MCU_SEND_BUF[43]=0x00;
		MCU_SEND_BUF[44]=0x00;//UV灯故障后续加
			if(hot_temp_state)
		{
			MCU_SEND_BUF[46]|=0x01;
		}
		if(cold_temp_state)
		{
			MCU_SEND_BUF[46]|=0x02;
		}		
		if(water_low_flag)
		{
			MCU_SEND_BUF[46]|=0x04;
		}
		if(hot_temp_low)
		{
			MCU_SEND_BUF[46]|=0x80;
		}
		if(cold_temp_high)
		{
			MCU_SEND_BUF[45]|=0x01;
		}
//		MCU_SEND_BUF[45]=0x00;
//		MCU_SEND_BUF[46]=0x00;
		
		MCU_SEND_BUF[47]=stop_run & 0x01;
		MCU_SEND_BUF[48]=stop_run & 0x02;
		MCU_SEND_BUF[49]=stop_run & 0x04;
		MCU_SEND_BUF[50]=stop_run & 0x08;
		MCU_SEND_BUF[51]=stop_run & 0x10;
		MCU_SEND_BUF[52]=stop_run & 0x20;
		MCU_SEND_BUF[53]=stop_run & 0x40;
		MCU_SEND_BUF[54]=stop_run & 0x80;
		if(hot_temp_state)
		{
			MCU_SEND_BUF[55]=0x01;
		}
		if(cold_temp_state)
		{
			MCU_SEND_BUF[55]=0x02;
		}		
		if(water_low_flag)
		{
			MCU_SEND_BUF[55]=0x03;
		}
		if(hot_temp_low)
		{
			MCU_SEND_BUF[55]=0x08;
		}
		if(cold_temp_high)
		{
			MCU_SEND_BUF[55]=0x09;
		}
	
		if(making_flag&0x01){MCU_SEND_BUF[56]|=0x01;}
		if(making_flag&0x02){MCU_SEND_BUF[56]|=0x02;}
		if(making_flag&0x04){MCU_SEND_BUF[56]|=0x04;}
		if(making_flag&0x08){MCU_SEND_BUF[56]|=0x08;}
		if(making_flag&0x10){MCU_SEND_BUF[56]|=0x10;}
		if(making_flag&0x20){MCU_SEND_BUF[56]|=0x20;}
//		if(making_flag&0x20){MCU_SEND_BUF[57]|=0x02;}
//		if(making_flag&0x40){MCU_SEND_BUF[57]|=0x03;}


//		MCU_SEND_BUF[58]=0x30;
//		MCU_SEND_BUF[59]=0x2E;
//		MCU_SEND_BUF[60]=0x30;
//		MCU_SEND_BUF[61]=0x2E;
//		MCU_SEND_BUF[62]=0x31;
//		MCU_SEND_BUF[63]=0x00;
//		MCU_SEND_BUF[64]=0x00;
//		MCU_SEND_BUF[65]=0x00;
//		MCU_SEND_BUF[66]=0x00;
//		MCU_SEND_BUF[67]=0x00;
//		MCU_SEND_BUF[68]=0x00;
//		MCU_SEND_BUF[69]=0x00;
//		MCU_SEND_BUF[70]=0x00;
//		MCU_SEND_BUF[71]=0x00;
//		MCU_SEND_BUF[72]=0x00;
//		MCU_SEND_BUF[73]=0x00;
//		MCU_SEND_BUF[74]=0x00;
//		MCU_SEND_BUF[75]=key_channel; 
//		MCU_SEND_BUF[76]=0xFF; 
//		MCU_SEND_BUF[77]=0x00;
//		MCU_SEND_BUF[78]=temp_cold;
//		MCU_SEND_BUF[79]=0x00;
//		MCU_SEND_BUF[80]=temp_hot;
//		MCU_SEND_BUF[81]=0x00;
//		MCU_SEND_BUF[82]=temp_cold1;
//		MCU_SEND_BUF[83]=0x00;
//		MCU_SEND_BUF[84]=water_low_flag;
//		MCU_SEND_BUF[85]=0x00;
//		MCU_SEND_BUF[86]=hot_run;
//		MCU_SEND_BUF[87]=0x00;
//		MCU_SEND_BUF[88]=cold_run;
//		MCU_SEND_BUF[89]=0x00;
//		if(Clean_flag!=0||EverydayCleanFlag.step != STATE_COMPLETE || WeekCleanFlag.step != STATE_COMPLETE)
//		{
//		MCU_SEND_BUF[90]=0x01;
//		}else 
//		{MCU_SEND_BUF[90]=0x00;}
//		MCU_SEND_BUF[91]=0x00;
//		MCU_SEND_BUF[92]=0x1E;
//		MCU_SEND_BUF[93]=0x00;
//		MCU_SEND_BUF[94]=0x1E;
//		MCU_SEND_BUF[95]=0x00;
//		MCU_SEND_BUF[96]=0x1E;
//		MCU_SEND_BUF[97]=0x00;
//		MCU_SEND_BUF[98]=0x1E;
//		MCU_SEND_BUF[99]=0x00;
//		MCU_SEND_BUF[100]=0x1E;
//		MCU_SEND_BUF[101]=0x00;
//		MCU_SEND_BUF[102]=0x00;
//		MCU_SEND_BUF[103]=0x00;
//		MCU_SEND_BUF[104]=0x00;
//		MCU_SEND_BUF[105]=0x00;
//		MCU_SEND_BUF[106]=0x00;
//		MCU_SEND_BUF[107]=0x00;
//	  MCU_SEND_BUF[108]=Remainder; 
//		crc = CRC16_MODBUS_C51(0, 109);
//		MCU_SEND_BUF[109] = (crc >> 8) & 0xFF; 
//		MCU_SEND_BUF[110] = crc & 0xFF;   
//   if(Uart1Rec.FRecOk)
//	{
//		for(j=0;j<111;j++)
//			{
//				UART1_Send_Byte(MCU_SEND_BUF[j]);
//			}
//		  // Uart1Rec.FRecOk = 0;
//			Screen_Send_reset();
//			MCU_SEND_BUF[46]=0x00;
//			MCU_SEND_BUF[56]=0x00;
//			MCU_SEND_BUF[57]=0x00;
//		}	

		MCU_SEND_BUF[57]=0x30;
		MCU_SEND_BUF[58]=0x2E;
		MCU_SEND_BUF[59]=0x30;
		MCU_SEND_BUF[60]=0x2E;
		MCU_SEND_BUF[61]=0x31;
		MCU_SEND_BUF[62]=0x00;
		MCU_SEND_BUF[63]=0x00;
		MCU_SEND_BUF[64]=0x00;
		MCU_SEND_BUF[65]=0x00;
		MCU_SEND_BUF[66]=0x00;
		MCU_SEND_BUF[67]=0x00;
		MCU_SEND_BUF[68]=0x00;
		MCU_SEND_BUF[69]=0x00;
		MCU_SEND_BUF[70]=0x00;
		MCU_SEND_BUF[71]=0x00;
		MCU_SEND_BUF[72]=0x00;
		MCU_SEND_BUF[73]=0x00;
		MCU_SEND_BUF[74]=key_channel; 
		MCU_SEND_BUF[75]=0xFF; 
		MCU_SEND_BUF[76]=0x00;
		MCU_SEND_BUF[77]=temp_cold;
		MCU_SEND_BUF[78]=0x00;
		MCU_SEND_BUF[79]=temp_hot;
		MCU_SEND_BUF[80]=0x00;
		MCU_SEND_BUF[81]=temp_cold1;
		MCU_SEND_BUF[82]=0x00;
		MCU_SEND_BUF[83]=water_low_flag;
		MCU_SEND_BUF[84]=0x00;
		MCU_SEND_BUF[85]=hot_run;
		MCU_SEND_BUF[86]=0x00;
		MCU_SEND_BUF[87]=cold_run;
		MCU_SEND_BUF[88]=0x00;
		MCU_SEND_BUF[89]=clean_state;
		MCU_SEND_BUF[90]=0x00;
		MCU_SEND_BUF[91]=0x1E;
		MCU_SEND_BUF[92]=0x00;
		MCU_SEND_BUF[93]=0x1E;
		MCU_SEND_BUF[94]=0x00;
		MCU_SEND_BUF[95]=0x1E;
		MCU_SEND_BUF[96]=0x00;
		MCU_SEND_BUF[97]=0x1E;
		MCU_SEND_BUF[98]=0x00;
		MCU_SEND_BUF[99]=0x1E;
		MCU_SEND_BUF[100]=0x00;
		MCU_SEND_BUF[101]=0x00;
		MCU_SEND_BUF[102]=0x00;
		MCU_SEND_BUF[103]=0x00;
		MCU_SEND_BUF[104]=0x00;
		MCU_SEND_BUF[105]=0x00;
		MCU_SEND_BUF[106]=0x00;
	  MCU_SEND_BUF[107]=Remainder; 
		crc = CRC16_MODBUS_C51(0, 108);
		MCU_SEND_BUF[108] = (crc >> 8) & 0xFF; 
		MCU_SEND_BUF[109] = crc & 0xFF;   
		if(Uart1Rec.FRecOk)
		{
		for(j=0;j<110;j++)
			{
				UART1_Send_Byte(MCU_SEND_BUF[j]);
			}
			Screen_Send_reset();
			MCU_SEND_BUF[46]=0x00;
			MCU_SEND_BUF[56]=0x00;
		}
	}
		break;
		case WIFI_CmdSet:
		{	
		if(Uart1Rec.FRecOk)
			{					
				int j;
				int i;
				for(j=0;j<73;j++)
				{
			   MCU_SEND_BUF[j]=Uart1RxBuff[j];
				}
				for(i=0;i<73;i++)
				{
					UART1_Send_Byte(MCU_SEND_BUF[i]);	
				}
			   Screen_Send_reset();
			}
		}
		break;
		case WIFI_CmdRead:
	{
			int j;
			MCU_SEND_BUF[0]=0xCC;
			MCU_SEND_BUF[1]=0x00;
			MCU_SEND_BUF[2]=0x00;
			MCU_SEND_BUF[3]=0x00;
			MCU_SEND_BUF[4]=0x00;
			MCU_SEND_BUF[5]=0x00;
		
			MCU_SEND_BUF[6]=0x46;
		  MCU_SEND_BUF[7]=Uart1RxBuff[7];
			MCU_SEND_BUF[8]=0xB2;
			MCU_SEND_BUF[9]=0x00;
			MCU_SEND_BUF[10]=0x42;//指令长度
			MCU_SEND_BUF[11]=0x00;  
			MCU_SEND_BUF[12]=temp_cold;	
			MCU_SEND_BUF[13]=0x00;	
			MCU_SEND_BUF[14]=temp_hot;
			MCU_SEND_BUF[15]=0x00;	
			MCU_SEND_BUF[16]=temp_cold1;
			MCU_SEND_BUF[17]=0x00;	
			MCU_SEND_BUF[18]=powder_time[0];
			MCU_SEND_BUF[19]=0x00;	
			MCU_SEND_BUF[20]=water_time[0];
			MCU_SEND_BUF[21]=0x00;	
			MCU_SEND_BUF[22]=powder_time[1];
			MCU_SEND_BUF[23]=0x00;	
			MCU_SEND_BUF[24]=water_time[1];
			MCU_SEND_BUF[25]=0x00;	
			MCU_SEND_BUF[26]=powder_time[2];
			MCU_SEND_BUF[27]=0x00;	
			MCU_SEND_BUF[28]=water_time[2];
			MCU_SEND_BUF[29]=0x00;	
			MCU_SEND_BUF[30]=powder_time[3];
			MCU_SEND_BUF[31]=0x00;	
			MCU_SEND_BUF[32]=water_time[3];
			MCU_SEND_BUF[33]=0x00;	
			MCU_SEND_BUF[34]=powder_time[4];
			MCU_SEND_BUF[35]=0x00;	
			MCU_SEND_BUF[36]=water_time[4];
			MCU_SEND_BUF[37]=0x00;	
			MCU_SEND_BUF[38]=powder_time[5];
			MCU_SEND_BUF[39]=0x00;	
			MCU_SEND_BUF[40]=water_time[5];
			MCU_SEND_BUF[41]=0x00;	
			MCU_SEND_BUF[42]=powder_time[6];
			MCU_SEND_BUF[43]=0x00;	
			MCU_SEND_BUF[44]=water_time[6];
			MCU_SEND_BUF[45]=0x00;	
			MCU_SEND_BUF[46]=powder_time[7];
			MCU_SEND_BUF[47]=0x00;	
			MCU_SEND_BUF[48]=water_time[7];
			
			MCU_SEND_BUF[49]=0x00;
			MCU_SEND_BUF[50]=0x1E;	
			MCU_SEND_BUF[51]=0x00;
			MCU_SEND_BUF[52]=0x1E;	
			MCU_SEND_BUF[53]=0x00;
			MCU_SEND_BUF[54]=0x1E;	
			MCU_SEND_BUF[55]=0x00;
			MCU_SEND_BUF[56]=0x00;
			MCU_SEND_BUF[57]=0x00;			
			MCU_SEND_BUF[58]=0x1E;
		
			MCU_SEND_BUF[59]=0x00;
			MCU_SEND_BUF[60]=0x00;
			MCU_SEND_BUF[61]=0x00;
			MCU_SEND_BUF[62]=0x00;
			MCU_SEND_BUF[63]=0x00;
			MCU_SEND_BUF[64]=0x00;
			
			MCU_SEND_BUF[65]=0x00;
		  MCU_SEND_BUF[66]=cold_temp_min;
			MCU_SEND_BUF[67]=0x00;
		  MCU_SEND_BUF[68]=cold_temp_max;

			MCU_SEND_BUF[69]=0x00;	
		  MCU_SEND_BUF[70]=hot_temp_min;
			MCU_SEND_BUF[71]=0x00;	
		  MCU_SEND_BUF[72]=hot_temp_max;
			MCU_SEND_BUF[73]=0x00;
			MCU_SEND_BUF[74]=cold_temp_min1;
			MCU_SEND_BUF[75]=0x00;
			MCU_SEND_BUF[76]=cold_temp_max1;
			crc = CRC16_MODBUS_C51(0, 77);
	
			MCU_SEND_BUF[77] = (crc >> 8) & 0xFF; 
	  		MCU_SEND_BUF[78] = crc & 0xFF;        
   		if(Uart1Rec.FRecOk)
		{
			
				for(j=0;j<79;j++)
				{
					UART1_Send_Byte(MCU_SEND_BUF[j]);	
				}	
			   Screen_Send_reset();
			}
		}
		break;
		case WIFI_CmdWork:
			break;
		case MCU_Require:	
		{
		int j;
			MCU_SEND_BUF[0]=0xCC;
			MCU_SEND_BUF[1]=0x00;
			MCU_SEND_BUF[2]=0x00;
			MCU_SEND_BUF[3]=0x00;
			MCU_SEND_BUF[4]=0x00;
			MCU_SEND_BUF[5]=0x00;
		
			MCU_SEND_BUF[6]=0x40;
		  MCU_SEND_BUF[7]=Uart1RxBuff[7];
			MCU_SEND_BUF[8]=0xC2;
			MCU_SEND_BUF[9]=0x00;
			MCU_SEND_BUF[10]=0x03;
			MCU_SEND_BUF[11]=0x00;
			MCU_SEND_BUF[12]=0x00;
			MCU_SEND_BUF[13]=0x02;
			crc = CRC16_MODBUS_C51(0, 14);
			MCU_SEND_BUF[14] = (crc >> 8) & 0xFF;  
			MCU_SEND_BUF[15] = crc & 0xFF;      
			if(Uart1Rec.FRecOk)
			{
				
				for(j=0;j<16;j++)
				{
					UART1_Send_Byte(MCU_SEND_BUF[j]);
				}
			  Screen_Send_reset();
			}
		}
		break;
	case WIFI_CmdMode:
	{
		int j;
			MCU_SEND_BUF[0]=0xCC;
			MCU_SEND_BUF[1]=0x00;
			MCU_SEND_BUF[2]=0x00;
			MCU_SEND_BUF[3]=0x00;
			MCU_SEND_BUF[4]=0x00;
			MCU_SEND_BUF[5]=0x00;
		
			MCU_SEND_BUF[6]=0x06;
		  MCU_SEND_BUF[7]=Uart1RxBuff[7];
			MCU_SEND_BUF[8]=0xD0;
			MCU_SEND_BUF[9]=0x00;
			MCU_SEND_BUF[10]=0x02;
			MCU_SEND_BUF[11]=0x00;
		  MCU_SEND_BUF[12]=Uart1RxBuff[12];
			crc = CRC16_MODBUS_C51(0, 13);
			MCU_SEND_BUF[13] = (crc >> 8) & 0xFF;  
			MCU_SEND_BUF[14] = crc & 0xFF;        
		 if(Uart1Rec.FRecOk)
	 {
				
	 			for(j=0;j<15;j++)
	 			{
					UART1_Send_Byte(MCU_SEND_BUF[j]);
	 			}
				Screen_Send_reset();
	 		}
		}
	break;
	case WIFI_CmdWash:
		{
				if(Uart1Rec.FRecOk)
			{					
				int j;
				int i;
				for(j=0;j<17;j++)
				{
			   MCU_SEND_BUF[j]=Uart1RxBuff[j];
				}
				for(i=0;i<17;i++)
				{
					UART1_Send_Byte(MCU_SEND_BUF[i]);	
				}
			  Screen_Send_reset();
			}
		}
		break;
	case WIFI_CmdFanEn:
			MCU_SEND_BUF[0]=0xCC;
			MCU_SEND_BUF[1]=0x00;
			MCU_SEND_BUF[2]=0x00;
			MCU_SEND_BUF[3]=0x00;
			MCU_SEND_BUF[4]=0x00;
			MCU_SEND_BUF[5]=0x00;
		
			MCU_SEND_BUF[6]=0x09;
			MCU_SEND_BUF[7]=0x00;
			MCU_SEND_BUF[8]=0xC3;
			MCU_SEND_BUF[9]=0x00;
			MCU_SEND_BUF[10]=0x05;
			MCU_SEND_BUF[11]=0x00;
			MCU_SEND_BUF[12]=0x00;
			MCU_SEND_BUF[13]=0x00;
			MCU_SEND_BUF[14]=0x00;
			MCU_SEND_BUF[15]=0x00;
				if(C_fan_1)
				{
					MCU_SEND_BUF[12]|=0x01;
				}
				if(C_fan_2)
				{
					MCU_SEND_BUF[12]|=0x02;
				}
				if(C_fan_3)
				{
					MCU_SEND_BUF[12]|=0x04;
				}
				if(C_fan_4)
				{
					MCU_SEND_BUF[12]|=0x08;
				}
				if(C_fan_5)
				{
					MCU_SEND_BUF[12]|=0x10;
				}
				if(C_fan_6)
				{
					MCU_SEND_BUF[12]|=0x20;
				}
				if(AUTO_Clean_flag)
				{
					MCU_SEND_BUF[12]|=0x40;
				}
				if(powder_onflag[0])
				{
					MCU_SEND_BUF[13]|=0x01;
				}
				if(powder_onflag[2])
				{
					MCU_SEND_BUF[13]|=0x02;
				}
				if(powder_onflag[3])
				{
					MCU_SEND_BUF[13]|=0x04;
				}
				if(powder_onflag[4])
				{
					MCU_SEND_BUF[13]|=0x08;
				}
				if(powder_onflag[5])
				{
					MCU_SEND_BUF[13]|=0x10;
				}
				if(powder_onflag[6])
				{
					MCU_SEND_BUF[13]|=0x20;
				}
				if(pump_flag)
				{
					MCU_SEND_BUF[13]|=0x40;
				}
				if(powder_interflag[0])
				{
					MCU_SEND_BUF[14]|=0x01;
				}
				if(powder_interflag[2])
				{
					MCU_SEND_BUF[14]|=0x02;
				}
				if(powder_interflag[3])
				{
					MCU_SEND_BUF[14]|=0x04;
				}
				if(powder_interflag[4])
				{
					MCU_SEND_BUF[14]|=0x08;
				}
				if(powder_interflag[5])
				{
					MCU_SEND_BUF[14]|=0x10;
				}
				if(powder_interflag[6])
				{
					MCU_SEND_BUF[14]|=0x20;
				}
				if(compressor_flag)
				{
					MCU_SEND_BUF[14]|=0x40;
				}
				if(water_interflag[0])
				{
					MCU_SEND_BUF[15]|=0x01;
				}
				if(water_interflag[2])
				{
					MCU_SEND_BUF[15]|=0x02;
				}
				if(water_interflag[3])
				{
					MCU_SEND_BUF[15]|=0x04;
				}
				if(water_interflag[4])
				{
					MCU_SEND_BUF[15]|=0x08;
				}
				if(water_interflag[5])
				{
					MCU_SEND_BUF[15]|=0x10;
				}
				if(water_interflag[6])
				{
					MCU_SEND_BUF[15]|=0x20;
				}
				if(mix_flag)
				{
					MCU_SEND_BUF[15]|=0x40;
				}
				crc = CRC16_MODBUS_C51(0, 16);
				MCU_SEND_BUF[16] = (crc >> 8) & 0xFF; 
				MCU_SEND_BUF[17] = crc & 0xFF;       
					if(Uart1Rec.FRecOk)
			{					
				int i;
				for(i=0;i<18;i++)
				{
					UART1_Send_Byte(MCU_SEND_BUF[i]);	
				}
				Screen_Send_reset();
			}
		break;
	case WIFI_CmddmFEn:
		break;
	case WIFI_CmdSave:
		{
				if(Uart1Rec.FRecOk)
			{					
				int j;
				int i;
				for(j=0;j<21;j++)
				{
			   MCU_SEND_BUF[j]=Uart1RxBuff[j];
				}
				for(i=0;i<21;i++)
				{
					UART1_Send_Byte(MCU_SEND_BUF[i]);	
				}
			  Screen_Send_reset();
			}
		}
		break;
	case WIFI_CmdCIP:
	{
	}
		break;
	case WIFI_CmdConsec:
		{
			if(Uart1Rec.FRecOk)
			{
				int j;
				MCU_SEND_BUF[0]=0xCC;
				MCU_SEND_BUF[1]=0x00;
				MCU_SEND_BUF[2]=0x00;
				MCU_SEND_BUF[3]=0x00;
				MCU_SEND_BUF[4]=0x00;
				MCU_SEND_BUF[5]=0x00;
		
				MCU_SEND_BUF[6]=0x06;
				MCU_SEND_BUF[7]=Uart1RxBuff[7];
				MCU_SEND_BUF[8]=0xC6;
				MCU_SEND_BUF[9]=0x00;
				MCU_SEND_BUF[10]=0x02;
				MCU_SEND_BUF[11]=Uart1RxBuff[11];
				MCU_SEND_BUF[12]=Uart1RxBuff[12]; //通道
				crc = CRC16_MODBUS_C51(0, 13);
				MCU_SEND_BUF[13] = (crc >> 8) & 0xFF;  
				MCU_SEND_BUF[14] = crc & 0xFF;        
				
					for(j=0;j<15;j++)
					{
						UART1_Send_Byte(MCU_SEND_BUF[j]);
					}
			   Screen_Send_reset();
			}
			break;
			}
			case WIFI_CmdUp:
     {
				if(Uart1Rec.FRecOk)
			{					
				int j;
				int i;
				for(j=0;j<51;j++)
				{
			   MCU_SEND_BUF[j]=Uart1RxBuff[j];
				}
				for(i=0;i<51;i++)
				{
					UART1_Send_Byte(MCU_SEND_BUF[i]);	
				}
			  Screen_Send_reset();
			}
		}
		 case WIFI_CUP:
		{
			if(Uart1Rec.FRecOk)
			{
				int j;
				MCU_SEND_BUF[0]=0xCC;
				MCU_SEND_BUF[1]=0x00;
				MCU_SEND_BUF[2]=0x00;
				MCU_SEND_BUF[3]=0x00;
				MCU_SEND_BUF[4]=0x00;
				MCU_SEND_BUF[5]=0x00;
				MCU_SEND_BUF[6]=0x10;
				MCU_SEND_BUF[7]=Uart1RxBuff[7];
				MCU_SEND_BUF[8]=0xA1;
				MCU_SEND_BUF[9]=0x00;
				MCU_SEND_BUF[10]=0x0C;	
				MCU_SEND_BUF[11]=allow_cup[0];
				MCU_SEND_BUF[12]=allow_cup[1];
				MCU_SEND_BUF[13]=Uart1RxBuff[13];
				MCU_SEND_BUF[14]=allow_cup[2];
				MCU_SEND_BUF[15]=Uart1RxBuff[15];
				MCU_SEND_BUF[16]=allow_cup[3];
				MCU_SEND_BUF[17]=Uart1RxBuff[17];
				MCU_SEND_BUF[18]=allow_cup[4];
				MCU_SEND_BUF[19]=Uart1RxBuff[19];
				MCU_SEND_BUF[20]=allow_cup[5];
				MCU_SEND_BUF[21]=Uart1RxBuff[21];
				MCU_SEND_BUF[22]=Uart1RxBuff[22];
				crc = CRC16_MODBUS_C51(0, 23);
				MCU_SEND_BUF[23] = (crc >> 8) & 0xFF;  
				MCU_SEND_BUF[24] = crc & 0xFF;  
				for(j=0;j<25;j++)
				{
					UART1_Send_Byte(MCU_SEND_BUF[j]);
				}
			Screen_Send_reset();
			}
		}
			break;
	default: Uart1Rec.FRecOk = 0; break;
}
}
}
	

unsigned int CRC16_MODBUS_C51(unsigned int start, unsigned int len)
{
	unsigned int crc = 0xFFFF;
	unsigned int i, j;
	for (i = start; i < start + len; i++)
	{
		crc ^= MCU_SEND_BUF[i];
		for (j = 0; j < 8; j++)
		{
			if (crc & 0x0001)
				crc = (crc >> 1) ^ 0xA001;
			else
				crc >>= 1;
		}
	}
	return crc;
}
