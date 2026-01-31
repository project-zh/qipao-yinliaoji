#include "stmflash.h"
#include "main.h"
#include <string.h>
#include "wifi.h"
#include "Make.h"

extern uint8_t cold_temp_min, cold_temp_max, hot_temp_min, hot_temp_max, cold_temp_min1, cold_temp_max1;
extern unsigned char pump_flag, powder_flag, mix_flag;
extern unsigned char compressor_flag;
extern unsigned char AUTO_Clean_flag;
extern unsigned char powder_onflag[12];//锁粉
extern unsigned char water_interflag[12];
extern unsigned char powder_interflag[12];
extern uint8_t  price[8];
extern uint8_t  max_cups[8];
extern uint8_t  sold_cups[8];
extern uint8_t set_num[22];
extern uint8_t led_enabled;
uint16_t EpDatBuf[256];//操作eepromd 的数据缓存
uint16_t OldEpDatBuf[256]; // 存储上次读取的数据以便比较
uint8_t WriteICfBuf=0;
 uint8_t changed = 0;

// 检查flash(STM32F407ZE?Flash??:0x08000000~0x080FFFFF)
static FlashStatus_t _CheckAddressRange(uint32_t address) 
{
    if (address < 0x08000000 || address >= 0x08100000) {
        return FLASH_ERROR_ADDR_RANGE;
    }
    return FLASH_OK;
}

// 检查地址32对其
static FlashStatus_t _CheckAddressAlign(uint32_t address) 
{
    if (address % 4 != 0) {
        return FLASH_ERROR_ADDR_ALIGN;
    }
    return FLASH_OK;
}

//删除扇区
FlashStatus_t FLASH_EraseSector(uint32_t sector) 
{
    if (sector > FLASH_SECTOR_11) {
        return FLASH_ERROR_ADDR_RANGE;
    }

    // 解锁Flash
    HAL_FLASH_Unlock();

    // 配置
    FLASH_EraseInitTypeDef eraseConfig = {
        .TypeErase = FLASH_TYPEERASE_SECTORS,
        .Sector = sector,
        .NbSectors = 1,
        .VoltageRange = FLASH_VOLTAGE_RANGE_3
    };
    uint32_t sectorError = 0;

    // 执行擦除
    if (HAL_FLASHEx_Erase(&eraseConfig, &sectorError) != HAL_OK) {
        HAL_FLASH_Lock();
        return FLASH_ERROR_ERASE;
    }

    // 上锁Flash
    HAL_FLASH_Lock();
    return FLASH_OK;
}

// flash的写入32位单个字符
FlashStatus_t FLASH_WriteWord(uint32_t address, uint32_t data) {
    FlashStatus_t status;
    
    // 检查
    if ((status = _CheckAddressRange(address)) != FLASH_OK) return status;
    if ((status = _CheckAddressAlign(address)) != FLASH_OK) return status;

    // 上锁Flash
    HAL_FLASH_Unlock();

    // 写入
    if (HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, address, data) != HAL_OK) {
        HAL_FLASH_Lock(); 
        return FLASH_ERROR_WRITE;
    }

    // 关闭Flash
    HAL_FLASH_Lock();
    return FLASH_OK;
}

// flash的写入数组
FlashStatus_t FLASH_WriteBuffer(uint32_t address, uint32_t *data, uint32_t length) {
    FlashStatus_t status;
    
    
    // 检查
    if ((status = _CheckAddressRange(address)) != FLASH_OK) return status;
    if ((status = _CheckAddressAlign(address)) != FLASH_OK) return status;
    if (length == 0) return FLASH_OK;

    // 上锁Flash
    HAL_FLASH_Unlock();

    // 写入
    for (uint32_t i = 0; i < length; i++) {
        if (HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, address + i * 4, data[i]) != HAL_OK) {
            HAL_FLASH_Lock();  // ???????
            return FLASH_ERROR_WRITE;
        }
    }

    // 关闭Flash
    HAL_FLASH_Lock();
    return FLASH_OK;
}

// 读取Flash
uint32_t FLASH_ReadWord(uint32_t address) {
    return *(__IO uint32_t*)address; 
}

// 写入数据验证
FlashStatus_t FLASH_Verify(uint32_t address, uint32_t expected_data) 
{
    uint32_t read_data = FLASH_ReadWord(address);
    return (read_data == expected_data) ? FLASH_OK : FLASH_ERROR_WRITE;
}



//扇区11写入

FlashStatus_t EraseSector11(uint32_t address, uint32_t *data, uint32_t length) 
{
	 if (FLASH_EraseSector(FLASH_SECTOR_11) != FLASH_OK) {
			return FLASH_ERROR_ERASE;
    }
    if (FLASH_WriteBuffer(FLASH_SAVE_ADDR, (uint32_t*)data, length) != FLASH_OK) {
			return FLASH_ERROR_ERASE;
    }
		return FLASH_OK;
}
//flash读取数组
FlashStatus_t FLASH_ReadMultiWord(uint32_t address, uint32_t *pData, uint32_t length) 
{
	  FlashStatus_t status;
    // 检查
    if ((status = _CheckAddressRange(address)) != FLASH_OK) return status;
    if ((status = _CheckAddressAlign(address)) != FLASH_OK) return status;

    // 直接通过指针读取Flash
    uint32_t *pFlash = (uint32_t*)address;
    for (uint32_t i = 0; i < length; i++) {
        pData[i] = pFlash[i];  // 逐字读取
    }
		return FLASH_OK;
}


void Flash_Init(void)
{
    Flash_ReadOut();
    memcpy(OldEpDatBuf, EpDatBuf, sizeof(EpDatBuf));
}
void Flash_ReadOut(void)
{
	int i=0;
	FLASH_ReadMultiWord(FLASH_SAVE_ADDR,(uint32_t *)EpDatBuf,85);
	for(i = 0; i < 12; i++) 
	{
			water_time[i] = EpDatBuf[i];
			powder_time[i] = EpDatBuf[12 + i];  // powder从第48字节开始
			mixdelay[i] = EpDatBuf[24 + i];
			mixdelay_block[i] = EpDatBuf[36 + i];
			washdelay[i] = EpDatBuf[48 + i];
			speed_mixdelay[i]=EpDatBuf[60 + i];
   }
	 // 4. 读取温度参数
    hot_temp_min = EpDatBuf[72];
    hot_temp_max = EpDatBuf[73];
    cold_temp_min = EpDatBuf[74];
    cold_temp_max = EpDatBuf[75];
		cold_temp_min1 = EpDatBuf[76];
		cold_temp_max1 = EpDatBuf[77];
		AUTO_Clean_flag=EpDatBuf[78];
		powder_onflag[0]=EpDatBuf[79];
		powder_onflag[1]=EpDatBuf[79];
	  powder_onflag[2]=EpDatBuf[80];
	  powder_onflag[3]=EpDatBuf[81];
	  powder_onflag[4]=EpDatBuf[82];
	  powder_onflag[5]=EpDatBuf[83];
	  powder_onflag[6]=EpDatBuf[84];
		powder_interflag[0]=EpDatBuf[85];
		powder_interflag[1]=EpDatBuf[85];
		powder_interflag[2]=EpDatBuf[86];
		powder_interflag[3]=EpDatBuf[87];
		powder_interflag[4]=EpDatBuf[88];
		powder_interflag[5]=EpDatBuf[89];
		powder_interflag[6]=EpDatBuf[90];
		water_interflag[0]=EpDatBuf[91];
		water_interflag[1]=EpDatBuf[91];
		water_interflag[2]=EpDatBuf[92];
		water_interflag[3]=EpDatBuf[93];
		water_interflag[4]=EpDatBuf[94];
		water_interflag[5]=EpDatBuf[95];
		water_interflag[6]=EpDatBuf[96];
		compressor_flag=EpDatBuf[97];
		pump_flag=EpDatBuf[98];
		mix_flag=EpDatBuf[99]; 
		price[0]=EpDatBuf[100]; 
		price[1]=EpDatBuf[101]; 
		price[2]=EpDatBuf[102]; 
		price[3]=EpDatBuf[103]; 
		price[4]=EpDatBuf[104]; 
		price[5]=EpDatBuf[105]; 
		price[6]=EpDatBuf[106]; 
		price[7]=EpDatBuf[107]; 
		max_cups[0]=EpDatBuf[108]; 
		max_cups[1]=EpDatBuf[109]; 
		max_cups[2]=EpDatBuf[110]; 
	  max_cups[3]=EpDatBuf[111]; 
	  max_cups[4]=EpDatBuf[112];
		max_cups[5]=EpDatBuf[113];
		max_cups[6]=EpDatBuf[114];
		max_cups[7]=EpDatBuf[115];
		sold_cups[0]=EpDatBuf[116];
		sold_cups[1]=EpDatBuf[117];
		sold_cups[2]=EpDatBuf[118];
		sold_cups[3]=EpDatBuf[119];
		sold_cups[4]=EpDatBuf[120];
		sold_cups[5]=EpDatBuf[121];
		sold_cups[6]=EpDatBuf[122];
		sold_cups[7]=EpDatBuf[123];
		led_enabled=EpDatBuf[124];
		set_num[0]=EpDatBuf[125];
		set_num[1]=EpDatBuf[126];
		set_num[2]=EpDatBuf[127];
		set_num[3]=EpDatBuf[128];
		set_num[4]=EpDatBuf[129];
		set_num[5]=EpDatBuf[130];
		set_num[6]=EpDatBuf[131];
		set_num[7]=EpDatBuf[132];
		set_num[8]=EpDatBuf[133];
		set_num[9]=EpDatBuf[134];
		set_num[10]=EpDatBuf[135];
		set_num[11]=EpDatBuf[136];
		set_num[12]=EpDatBuf[137];
		set_num[13]=EpDatBuf[138];
		set_num[14]=EpDatBuf[139];
		set_num[15]=EpDatBuf[140];
		set_num[16]=EpDatBuf[141];
		set_num[17]=EpDatBuf[142];
		set_num[18]=EpDatBuf[143];
		set_num[19]=EpDatBuf[144];
		set_num[20]=EpDatBuf[145];
		set_num[21]=EpDatBuf[146];
	mixed_drink_config[0].powder_time[0]=EpDatBuf[147];
	mixed_drink_config[0].water_time[0]=EpDatBuf[148];
	mixed_drink_config[0].powder_time[1]=EpDatBuf[149];
	mixed_drink_config[0].water_time[1]=EpDatBuf[150];
	mixed_drink_config[1].powder_time[0]=EpDatBuf[151];
	mixed_drink_config[1].water_time[0]=EpDatBuf[152];
	mixed_drink_config[1].powder_time[1]=EpDatBuf[153];
	mixed_drink_config[1].water_time[1]=EpDatBuf[154];
	mixed_drink_config[2].powder_time[0]=EpDatBuf[155];
	mixed_drink_config[2].water_time[0]=EpDatBuf[156];
	mixed_drink_config[2].powder_time[1]=EpDatBuf[157];
	mixed_drink_config[2].water_time[1]=EpDatBuf[158];
	mixed_drink_config[3].powder_time[0]=EpDatBuf[159];
	mixed_drink_config[3].water_time[0]=EpDatBuf[160];
	mixed_drink_config[3].powder_time[1]=EpDatBuf[161];
	mixed_drink_config[3].water_time[1]=EpDatBuf[162];
	mixed_drink_config[4].powder_time[0]=EpDatBuf[163];
	mixed_drink_config[4].water_time[0]=EpDatBuf[164];
	mixed_drink_config[4].powder_time[1]=EpDatBuf[165];
	mixed_drink_config[4].water_time[1]=EpDatBuf[166];
	mixed_drink_config[4].powder_time[2]=EpDatBuf[167];
	mixed_drink_config[4].water_time[2]=EpDatBuf[168];

}
// 将改变的数据存入到FLASH中
void Flash_WriteChangedData(void)
{
		int j = 0;
    int i = 0;
    for (i = 0; i < 12; i++)
    {
        if (water_time[i] != OldEpDatBuf[i])
        {
            EpDatBuf[i] = water_time[i];
            changed = 1;
        }
        if (powder_time[i] != OldEpDatBuf[12 + i])
        {
            EpDatBuf[12 + i] = powder_time[i];
            changed = 1;
        }
        if (mixdelay[i] != OldEpDatBuf[24 + i])
        {
            EpDatBuf[24 + i] = mixdelay[i];
            changed = 1;
        }
        if (mixdelay_block[i] != OldEpDatBuf[36 + i])
        {
            EpDatBuf[36 + i] = mixdelay_block[i];
            changed = 1;		
        }
        if (washdelay[i] != OldEpDatBuf[48 + i])
        {
            EpDatBuf[48 + i] = washdelay[i];
            changed = 1;
        }
				if (speed_mixdelay[i] != OldEpDatBuf[60 + i])
        {
            EpDatBuf[60 + i] = speed_mixdelay[i];
            changed = 1;
        }
    }
		
    if (hot_temp_min != OldEpDatBuf[72])
    {
        EpDatBuf[72] = hot_temp_min;
        changed = 1;
    }
    if (hot_temp_max != OldEpDatBuf[73])
    {
        EpDatBuf[73] = hot_temp_max;
        changed = 1;
    }
    if (cold_temp_min != OldEpDatBuf[74])
    {
        EpDatBuf[74] = cold_temp_min;
        changed = 1;
    }
    if (cold_temp_max != OldEpDatBuf[75])
    {
        EpDatBuf[75] = cold_temp_max;
        changed = 1;
    }
		if (cold_temp_min1 != OldEpDatBuf[76])
    {
        EpDatBuf[76] = cold_temp_min1;
        changed = 1;
    }
    if (cold_temp_max1 != OldEpDatBuf[77])
    {
        EpDatBuf[77] = cold_temp_max1;
        changed = 1;
    }
		if (AUTO_Clean_flag != OldEpDatBuf[78])
    {
        EpDatBuf[78] = AUTO_Clean_flag;
        changed = 1;
    }
			if (powder_onflag[0] != OldEpDatBuf[79])
    {
        EpDatBuf[79] = powder_onflag[0];
        changed = 1;
    }
			if (powder_onflag[2]!= OldEpDatBuf[80])
    {
        EpDatBuf[80] = powder_onflag[2];
        changed = 1;
    }
			if (powder_onflag[3] != OldEpDatBuf[81])
    {
        EpDatBuf[81] = powder_onflag[3];
        changed = 1;
    }
			if (powder_onflag[4] != OldEpDatBuf[82])
    {
        EpDatBuf[82] = powder_onflag[4];
        changed = 1;
    }
			if (powder_onflag[5] != OldEpDatBuf[83])
    {
        EpDatBuf[83] = powder_onflag[5];
        changed = 1;
    }
		
			if (powder_onflag[6] != OldEpDatBuf[84])
    {
        EpDatBuf[84] = powder_onflag[6];
        changed = 1;
    }
		if (powder_interflag[0] != OldEpDatBuf[85])
    {
        EpDatBuf[85] = powder_interflag[0];
        changed = 1;
    }
		if (powder_interflag[2] != OldEpDatBuf[86])
    {
        EpDatBuf[86] = powder_interflag[2];
        changed = 1;
    }
		if (powder_interflag[3] != OldEpDatBuf[87])
    {
        EpDatBuf[87] = powder_interflag[3];
        changed = 1;
    }
		if (powder_interflag[4] != OldEpDatBuf[88])
    {
        EpDatBuf[88] = powder_interflag[4];
        changed = 1;
    }
		if (powder_interflag[5] != OldEpDatBuf[89])
    {
        EpDatBuf[89] = powder_interflag[5];
        changed = 1;
    }
		if (powder_interflag[6] != OldEpDatBuf[90])
    {
        EpDatBuf[90] = powder_interflag[6];
        changed = 1;
    }
		if (water_interflag[0] != OldEpDatBuf[91])
    {
        EpDatBuf[91] = water_interflag[0];
        changed = 1;
    }
		if (water_interflag[2] != OldEpDatBuf[92])
    {
        EpDatBuf[92] = water_interflag[2];
        changed = 1;
    }
		if (water_interflag[3] != OldEpDatBuf[93])
    {
        EpDatBuf[93] = water_interflag[3];
        changed = 1;
    }
		if (water_interflag[4] != OldEpDatBuf[94])
    {
        EpDatBuf[94] = water_interflag[4];
        changed = 1;
    }
		if (water_interflag[5] != OldEpDatBuf[95])
    {
        EpDatBuf[95] = water_interflag[5];
        changed = 1;
    }
		if (water_interflag[6] != OldEpDatBuf[96])
    {
        EpDatBuf[96] = water_interflag[6];
        changed = 1;
    }
		if (compressor_flag != OldEpDatBuf[97])
    {
        EpDatBuf[97] = compressor_flag;
        changed = 1;
    }
		if (pump_flag != OldEpDatBuf[98])
    {
        EpDatBuf[98] = pump_flag;
        changed = 1;
    }
		if (mix_flag != OldEpDatBuf[99])
    {
        EpDatBuf[99] = mix_flag;
        changed = 1;
    } 
		if (price[0] != OldEpDatBuf[100])
    {
        EpDatBuf[100] = price[0];
        changed = 1;
    } 
			if (price[1] != OldEpDatBuf[101])
    {
        EpDatBuf[101] = price[1];
        changed = 1;
    } 
			if (price[2] != OldEpDatBuf[102])
    {
        EpDatBuf[102] = price[2];
        changed = 1;
    } 
			if (price[3] != OldEpDatBuf[103])
    {
        EpDatBuf[103] = price[3];
        changed = 1;
    } 
			if (price[4] != OldEpDatBuf[104])
    {
        EpDatBuf[104] = price[4];
        changed = 1;
    } 
			if (price[5] != OldEpDatBuf[105])
    {
        EpDatBuf[105] = price[5];
        changed = 1;
    } 
			if (price[6] != OldEpDatBuf[106])
    {
        EpDatBuf[106] = price[6];
        changed = 1;
    } 
			if (price[7] != OldEpDatBuf[107])
    {
        EpDatBuf[107] = price[7];
        changed = 1;
    } 
		if (max_cups[0] != OldEpDatBuf[108])
    {
        EpDatBuf[108] = max_cups[0];
        changed = 1;
    } 
			if (max_cups[1] != OldEpDatBuf[109])
    {
        EpDatBuf[109] = max_cups[1];
        changed = 1;
    } 
			if (max_cups[2] != OldEpDatBuf[110])
    {
        EpDatBuf[110] = max_cups[2];
        changed = 1;
    } 
			if (max_cups[3] != OldEpDatBuf[111])
    {
        EpDatBuf[111] = max_cups[3];
        changed = 1;
    } 
			if (max_cups[4] != OldEpDatBuf[112])
    {
        EpDatBuf[112] = max_cups[4];
        changed = 1;
    } 
			if (max_cups[5] != OldEpDatBuf[113])
    {
        EpDatBuf[113] = max_cups[5];
        changed = 1;
    } 
			if (max_cups[6] != OldEpDatBuf[114])
    {
        EpDatBuf[114] = max_cups[6];
        changed = 1;
    } 
			if (max_cups[7] != OldEpDatBuf[115])
    {
        EpDatBuf[115] = max_cups[7];
        changed = 1;
    } 
		if (sold_cups[0] != OldEpDatBuf[116])
    {
        EpDatBuf[116] = sold_cups[0];
        changed = 1;
    } 
		if (sold_cups[1] != OldEpDatBuf[117])
    {
        EpDatBuf[117] = sold_cups[1];
        changed = 1;
    } 
		if (sold_cups[2] != OldEpDatBuf[118])
    {
        EpDatBuf[118] = sold_cups[2];
        changed = 1;
    } 
		if (sold_cups[3] != OldEpDatBuf[119])
    {
        EpDatBuf[119] = sold_cups[3];
        changed = 1;
    } 
		if (sold_cups[4] != OldEpDatBuf[120])
    {
        EpDatBuf[120] = sold_cups[4];
        changed = 1;
    } 
		if (sold_cups[5] != OldEpDatBuf[121])
    {
        EpDatBuf[121] = sold_cups[5];
        changed = 1;
    } 
		if (sold_cups[6] != OldEpDatBuf[122])
    {
        EpDatBuf[122] = sold_cups[6];
        changed = 1;
    } 
		if (sold_cups[7] != OldEpDatBuf[123])
    {
        EpDatBuf[123] = sold_cups[7];
        changed = 1;
    } 
		if (led_enabled!= OldEpDatBuf[124])
    {
        EpDatBuf[124] = led_enabled;
        changed = 1;
    }	
		for(j=0;j<22;j++)
		{
			 if (set_num[j] != OldEpDatBuf[j+125])
        {
            EpDatBuf[j+125] = set_num[j];
            changed = 1;
        }
		}
		if(	mixed_drink_config[0].powder_time[0]!=OldEpDatBuf[147])
		{
			EpDatBuf[147] =  mixed_drink_config[0].powder_time[0];
       changed = 1;
		}
				if(	mixed_drink_config[0].water_time[0]!=OldEpDatBuf[148])
		{
			EpDatBuf[148] = 	mixed_drink_config[0].water_time[0];
       changed = 1;
		}
				if(	mixed_drink_config[0].powder_time[1]!=OldEpDatBuf[149])
		{
			EpDatBuf[149] = 	mixed_drink_config[0].powder_time[1];
       changed = 1;
		}
				if(	mixed_drink_config[0].water_time[1]!=OldEpDatBuf[150])
		{
			EpDatBuf[150] = 	mixed_drink_config[0].water_time[1];
       changed = 1;
		}
				if(	mixed_drink_config[1].powder_time[0]!=OldEpDatBuf[151])
		{
			EpDatBuf[151] = 	mixed_drink_config[1].powder_time[0];
       changed = 1;
		}
				if(	mixed_drink_config[1].water_time[0]!=OldEpDatBuf[152])
		{
			EpDatBuf[152] = 	mixed_drink_config[1].water_time[0];
       changed = 1;
		}
				if(	mixed_drink_config[1].powder_time[1]!=OldEpDatBuf[153])
		{
			EpDatBuf[153] = 	mixed_drink_config[1].powder_time[1];
       changed = 1;
		}
				if(	mixed_drink_config[1].water_time[1]!=OldEpDatBuf[154])
		{
			EpDatBuf[154] = 	mixed_drink_config[1].water_time[1];
       changed = 1;
		}
				if(	mixed_drink_config[2].powder_time[0]!=OldEpDatBuf[155])
		{
			EpDatBuf[155] = 	mixed_drink_config[2].powder_time[0];
       changed = 1;
		}
				if(	mixed_drink_config[2].water_time[0]!=OldEpDatBuf[156])
		{
			EpDatBuf[156] = 	mixed_drink_config[2].water_time[0];
       changed = 1;
		}
				if(	mixed_drink_config[2].powder_time[1]!=OldEpDatBuf[157])
		{
			EpDatBuf[157] = 	mixed_drink_config[2].powder_time[1];
       changed = 1;
		}
				if(	mixed_drink_config[2].water_time[1]!=OldEpDatBuf[158])
		{
			EpDatBuf[158] = 	mixed_drink_config[2].water_time[1];
       changed = 1;
		}
				if(	mixed_drink_config[3].powder_time[0]!=OldEpDatBuf[159])
		{
			EpDatBuf[159] = 	mixed_drink_config[3].powder_time[0];
       changed = 1;
		}
				if(	mixed_drink_config[3].water_time[0]!=OldEpDatBuf[160])
		{
			EpDatBuf[160] = 	mixed_drink_config[3].water_time[0];
       changed = 1;
		}
				if(	mixed_drink_config[3].powder_time[1]!=OldEpDatBuf[161])
		{
			EpDatBuf[161] = 	mixed_drink_config[3].powder_time[1];
       changed = 1;
		}
				if(	mixed_drink_config[3].water_time[1]!=OldEpDatBuf[162])
		{
			EpDatBuf[162] = 	mixed_drink_config[3].water_time[1];
       changed = 1;
		}
				if(	mixed_drink_config[4].powder_time[0]!=OldEpDatBuf[163])
		{
			EpDatBuf[163] = 	mixed_drink_config[4].powder_time[0];
       changed = 1;
		}
				if(	mixed_drink_config[4].water_time[0]!=OldEpDatBuf[164])
		{
			EpDatBuf[164] = 	mixed_drink_config[4].water_time[0];
       changed = 1;
		}
				if(	mixed_drink_config[4].powder_time[1]!=OldEpDatBuf[165])
		{
			EpDatBuf[165] = 	mixed_drink_config[4].powder_time[1];
       changed = 1;
		}
				if(	mixed_drink_config[4].water_time[1]!=OldEpDatBuf[166])
		{
			EpDatBuf[166] = 	mixed_drink_config[4].water_time[1];
       changed = 1;
		}
				if(	mixed_drink_config[4].powder_time[2]!=OldEpDatBuf[167])
		{
			EpDatBuf[167] = 	mixed_drink_config[4].powder_time[2];
       changed = 1;
		}
				if(	mixed_drink_config[4].water_time[2]!=OldEpDatBuf[168])
		{
			EpDatBuf[168] = 	mixed_drink_config[4].water_time[2];
       changed = 1;
		}
		
    if (changed)
    {
        EraseSector11(FLASH_SAVE_ADDR, (uint32_t *)EpDatBuf, 85);
        memcpy(OldEpDatBuf, EpDatBuf, sizeof(EpDatBuf));
				changed=0;
    }
}



