#ifndef __FLASH_HAL_H
#define __FLASH_HAL_H

#include "stm32f4xx_hal.h"

#define FLASH_FIRSTFLAG 0x080D0000 //FLASH初始标志位
#define FLASH_SAVE_ADDR  0x080E0004// flash初始地址
extern uint16_t EpDatBuf[256];//操作eepromd 的数据缓存
// 错误码
typedef enum {
    FLASH_OK = 0,
    FLASH_ERROR_UNLOCK,
    FLASH_ERROR_ERASE,
    FLASH_ERROR_WRITE,
    FLASH_ERROR_ADDR_ALIGN,
    FLASH_ERROR_ADDR_RANGE
} FlashStatus_t;

// 声明
FlashStatus_t FLASH_EraseSector(uint32_t sector);
FlashStatus_t FLASH_WriteWord(uint32_t address, uint32_t data);
FlashStatus_t FLASH_WriteBuffer(uint32_t address, uint32_t *data, uint32_t length);
uint32_t FLASH_ReadWord(uint32_t address);
FlashStatus_t FLASH_Verify(uint32_t address, uint32_t expected_data);
FlashStatus_t EraseSector11(uint32_t address, uint32_t *data, uint32_t length) ;
FlashStatus_t FLASH_ReadMultiWord(uint32_t address, uint32_t *pData, uint32_t length);
void Flash_Init(void);
void Flash_WriteChangedData(void);
void Flash_ReadOut(void);
#endif






