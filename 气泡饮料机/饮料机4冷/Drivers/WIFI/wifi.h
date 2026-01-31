#ifndef _WIFI_H_
#define _WIFI_H_
#include "main.h"
#include "Make.h"

extern uint16_t mixdelay[12]; // 各通道搅拌时间
extern uint16_t mixdelay_block[12]; // 各通道搅拌时间
extern uint16_t washdelay[12]; // 各通道冲洗时间
extern uint16_t save_mode[12]; // 各通道保存模式
extern uint8_t Cmd_rst;
extern uint8_t Cmd_lock;
extern unsigned char speed_mixdelay[12];
extern unsigned char CleanState_flag;
extern unsigned char C_fan_1, C_fan_2, C_fan_3 , C_fan_4,C_fan_5, C_fan_6 ;
extern unsigned char Remainder;
extern unsigned char AUTO_Clean_flag;
extern uint8_t Wifi_channel;
void WIFIDeal(void);
void WIFIRec(void);
void MCU_SEND(void);
unsigned int CRC16_MODBUS_C51(unsigned int start, unsigned int len);
#endif

