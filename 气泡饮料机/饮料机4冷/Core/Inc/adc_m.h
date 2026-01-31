#include "main.h"
#include "adc.h"
#include "usart.h"
//ADC DMA����
#define ADC1_CHANNEL_CNT 4 	//����ͨ����
#define ADC1_CHANNEL_FRE 5	//����ͨ����������������ȡƽ��ֵ

// ���ȿ��ƺ�
#define FAN1(x) HAL_GPIO_WritePin(GPIOB, GPIO_PIN_6, (x) ? GPIO_PIN_SET : GPIO_PIN_RESET)
#define FAN2(x) HAL_GPIO_WritePin(GPIOB, GPIO_PIN_7, (x) ? GPIO_PIN_SET : GPIO_PIN_RESET)
#define FAN3(x) HAL_GPIO_WritePin(GPIOB, GPIO_PIN_8, (x) ? GPIO_PIN_SET : GPIO_PIN_RESET)
#define FAN4(x) HAL_GPIO_WritePin(GPIOB, GPIO_PIN_9, (x) ? GPIO_PIN_SET : GPIO_PIN_RESET)
// ��������ѹ�������ƺ�
#define HEATER(x) HAL_GPIO_WritePin(GPIOC, GPIO_PIN_3, (x) ? GPIO_PIN_SET : GPIO_PIN_RESET)
#define COMPRESSOR(x) HAL_GPIO_WritePin(GPIOC, GPIO_PIN_15, (x) ? GPIO_PIN_SET : GPIO_PIN_RESET)
#define cool_valve2(x) HAL_GPIO_WritePin(GPIOE, GPIO_PIN_0, (x) ? GPIO_PIN_SET : GPIO_PIN_RESET)
#define cool_valve1(x) HAL_GPIO_WritePin(GPIOE, GPIO_PIN_1, (x) ? GPIO_PIN_SET : GPIO_PIN_RESET)


extern uint16_t adc1_val_buf[ADC1_CHANNEL_CNT*ADC1_CHANNEL_FRE];
extern uint32_t adc1_aver_val[ADC1_CHANNEL_CNT]; //�����ͨ����ƽ������ֵ�Ĺ�������
extern uint16_t value[ADC1_CHANNEL_CNT];
extern uint16_t dma_i;
extern int temp_cold1; 
extern int temp_cold2; 
extern int temp_cold; 
extern int temp_hot; 
extern uint8_t hot_temp_max; 
extern uint8_t hot_temp_min; 
extern uint8_t cold_temp_max; 
extern uint8_t cold_temp_min; 
extern uint8_t cold_temp_max1; 
extern uint8_t cold_temp_min1; 




void ADC_Sample_Start(void);
void ADC_Process(void);
void TempControl(void);
