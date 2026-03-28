/**
 ****************************************************************************************************
 * @file        main.c
 * @author      正点原子团队(ALIENTEK)
 * @version     V1.0
 * @date        2021-10-18
 * @brief       单通道ADC采集(DMA读取) 实验
 * @license     Copyright (c) 2020-2032, 广州市星翼电子科技有限公司
 ****************************************************************************************************
 * @attention
 *
 * 实验平台:正点原子 探索者 F407开发板
 * 在线视频:www.yuanzige.com
 * 技术论坛:www.openedv.com
 * 公司网址:www.alientek.com
 * 购买地址:openedv.taobao.com
 *
 ****************************************************************************************************
 */

//GPIOA5 ADC输入
#include "stm32f4xx_hal.h"
#include "./SYSTEM/sys/sys.h"
#include "./SYSTEM/usart/usart.h"
#include "./SYSTEM/delay/delay.h"
#include "./BSP/LED/led.h"
#include "./BSP/LCD/lcd.h"
#include "./BSP/ADC/adc.h"
#include "adc2.h"
#include "./BSP/TIMER/gtim.h"
#include "arm_math.h"   
#include <stdint.h>     
#include "./CMSIS/DSP/Include/arm_math.h"

#define ADC_DMA_BUF_SIZE       1000               /* ADC DMA采集 BUF大小, 应等于ADC通道数的整数倍 */
#define ADC_DMA_BUF_SIZE2       100        /* ADC DMA采集 BUF大小, 应等于ADC通道数的整数倍 */
#define DFT_LENGTH      		1000

float dft_inputbuf[DFT_LENGTH ];				/* DFT输入数组 */
float dft_outputbuf[DFT_LENGTH];				/* DFT输出数组 */
uint16_t g_adc_dma_buf[ADC_DMA_BUF_SIZE];   /* ADC DMA BUF,原始二进制数据 */
uint16_t g_adc2_dma_buf[ADC_DMA_BUF_SIZE2];   // ADC2 DMA BUF

extern uint8_t g_adc_dma_sta;               /* DMA传输状态标志, 0,未完成; 1, 已完成 */
extern uint8_t g_adc2_dma_sta;               /* DMA传输状态标志, 0,未完成; 1, 已完成 */


float cos_table[DFT_LENGTH];
float sin_table[DFT_LENGTH];

/*-----------------------------------------------------------------------DFT计算函数----------------------------------------------------------------------
计算幅值,Data幅度数据output，num数组长度DFT-LENGTH，N是第n个频率点*/
float DFT_Calculation(float *Data, int num, int N)  
{
		unsigned int i;
        float SUM_Re = 0;       
        float SUM_Im = 0;      
        float result = 0;         
        for(i=0;i<num;i++)
        {
			SUM_Re += Data[i] * cos_table[(N*i)%DFT_LENGTH];
			SUM_Im -= Data[i] * sin_table[(N*i)%DFT_LENGTH];
        }
        result = sqrt(SUM_Re*SUM_Re + SUM_Im*SUM_Im);
        return result;
}

/*------------预储存cos、sin数据减少计算量----------*/
void datastore1(void)
{
	for (int n = 0; n < DFT_LENGTH; n++) 
	{
		cos_table[n] = cosf(2 * 3.1415926 * n / DFT_LENGTH);
		sin_table[+n] = sinf(2 * 3.1415926* n / DFT_LENGTH);
	}
}

int main(void)
{
	
	
	/*---------------初始化-------------------------------------------------*/
    HAL_Init();                             /* 初始化HAL库 */
    sys_stm32_clock_init(336, 8, 2, 7);     /* 设置时钟,168Mhz */
    delay_init(168);                        /* 延时初始化 */
    usart_init(115200);                     /* 串口初始化为115200 */
    led_init();                             /* 初始化LED */
    gtim_timx_int_init(167, 10);             //50khz
	  datastore1();

	/*-------adc1初始化--------------*/
    adc_dma_init((uint32_t)&g_adc_dma_buf); /* 初始化ADC DMA采集 */
    adc_dma_enable(ADC_DMA_BUF_SIZE);       /* 启动ADC DMA采集 */
	/*-------adc2初始化--------------*/
    adc2_dma_init((uint32_t)&g_adc2_dma_buf); /* 初始化ADC DMA采集 */
    adc2_dma_enable(ADC_DMA_BUF_SIZE2);       /* 启动ADC DMA采集 */

 

	
while (1)
{
  if (g_adc_dma_sta == 1)
    {
         
	for(int i=0;i<ADC_DMA_BUF_SIZE ;i++)
			{
				printf("%d,%d\r\n", i, g_adc_dma_buf[i]);
			}
//					 for (int i = 0; i < DFT_LENGTH; i++)
//				{
//						float voltage = g_adc_dma_buf[i] * (3.3f / 4095.0f);
//						dft_inputbuf[i] = voltage - 1.65f;   // ?????
//				}
//			


//        for (int k = 0; k < DFT_LENGTH; k++)
//        {
//            dft_outputbuf[k] = DFT_Calculation(dft_inputbuf, DFT_LENGTH, k);
//        }
//				float max_val = 0;
//int max_index = 0;

//int k_max = DFT_LENGTH / 2;

//for (int k = 1; k < k_max; k++)
//{
//    if (dft_outputbuf[k] > max_val)
//    {
//        max_val = dft_outputbuf[k];
//        max_index = k;
//    }
//}

/* ========= ?????????????? =========
   ??:
   k = 90  ?  30000 Hz
   ? +1 k ? +333.33 Hz
*/
//float base_freq = 30000.0f;     // k = 90 ????
//int   base_k    = 90;           // ??? k
//float df_k      = 333.33f;      // ? 1 k = 333.33 Hz

//// ????????????
//float freq = base_freq + (max_index - base_k) * df_k;

//printf("Detected Frequency: %.1f Hz (k=%d)\r\n", freq, max_index);

//        printf("Start DFT output\r\n");
//        for (int i = 0; i < DFT_LENGTH/2; i++)
//        {
//            printf("%d,%.2f\r\n", i, dft_outputbuf[i]);
//					
//        }
//        printf("End DFT output\r\n");
				g_adc_dma_sta = 0; 
    }
		 if (g_adc2_dma_sta == 1)
    {
				for(int i=0;i<ADC_DMA_BUF_SIZE2 ;i++)
			{
				printf("%d,%d\r\n", i, g_adc2_dma_buf[i]);
			}
//			 uint32_t sum = 0;
//    for (int i = 0; i < ADC_DMA_BUF_SIZE2; i++)
//    {
//        sum += g_adc2_dma_buf[i];
//    }

//    float adc_avg = (float)sum / ADC_DMA_BUF_SIZE2;   


//    float voltage = adc_avg * (3.3f / 4095.0f);
//  printf("ADC2 Voltage = %.3f V\r\n", voltage);

				g_adc2_dma_sta = 0;
		}
			 LED0_TOGGLE();
			delay_ms(1000);
		}


}