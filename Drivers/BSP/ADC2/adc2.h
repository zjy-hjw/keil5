/**
 ****************************************************************************************************
 * @file        adc.h
 * @author      正点原子团队(ALIENTEK)
 * @version     V1.1
 * @date        2021-10-18
 * @brief       ADC 驱动代码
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
 * 修改说明
 * V1.0 20211018
 * 第一次发布
 * V1.1 20211018
 * 1,支持ADC单通道DMA采集
 * 2,新增adc_dma_init和adc_dma_enable函数
 * 
 *****************************************************************************************************
 */

#ifndef __ADC2_H
#define __ADC2_H

#include "./SYSTEM/sys/sys.h"


/******************************************************************************************/
/* ADC及引脚 定义 */

#define ADC2_ADCX_CHY_GPIO_PORT              GPIOB
#define ADC2_ADCX_CHY_GPIO_PIN               GPIO_PIN_0
#define ADC2_ADCX_CHY_GPIO_CLK_ENABLE()      do{ __HAL_RCC_GPIOA_CLK_ENABLE(); }while(0) /* PA口时钟使能 */

#define ADC2_ADCX                            ADC2 
#define ADC2_ADCX_CHY                        ADC_CHANNEL_0      /* 通道Y,  0 <= Y <= 17 */ 
#define ADC2_ADCX_CHY_CLK_ENABLE()           do{ __HAL_RCC_ADC2_CLK_ENABLE(); }while(0)  /* ADC1 时钟使能 */

/* ADC单通道/多通道 DMA采集 DMA数据流相关 定义
 * 注意: 这里我们的通道还是使用上面的定义.
 */
#define ADC2_ADCX_DMASx                      DMA2_Stream2
#define ADC2_ADCX_DMASx_Chanel               DMA_CHANNEL_1       /* ADC1_DMA请求源 */
#define ADC2_ADCX_DMASx_IRQn                 DMA2_Stream2_IRQn
#define ADC2_ADCX_DMASx_IRQHandler           DMA2_Stream2_IRQHandler

#define ADC2_ADCX_DMASx_IS_TC()   (DMA2->LISR & DMA_LISR_TCIF2)
#define ADC2_ADCX_DMASx_CLR_TC()  do{ DMA2->LIFCR |= DMA_LIFCR_CTCIF2; }while(0)


/******************************************************************************************/

                
void adc2_init(void);    /* ADC初始化 */
void adc2_channel_set(ADC_HandleTypeDef *adc_handle, uint32_t ch, uint32_t rank, uint32_t stime); /* ADC通道设置 */
uint32_t adc2_get_result(uint32_t ch);   /* 获得某个通道值 */
uint32_t adc2_get_result_average(uint32_t ch, uint8_t times);    /* 得到某个通道给定次数采样的平均值 */


void adc2_dma_init(uint32_t mar);        /* ADC DMA采集初始化 */

void adc2_dma_enable(uint16_t ndtr);       /* 使能一次ADC DMA采集传输 */
#endif



