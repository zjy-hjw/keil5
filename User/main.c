/**
 ****************************************************************************************************
 * @file        main.c
 * @author
 * @version     V1.0
 * @date        2021-10-18
 * @brief       ??ADC???????
 ****************************************************************************************************
 */

#include "stm32f4xx_hal.h"
#include "./SYSTEM/sys/sys.h"
#include "./SYSTEM/usart/usart.h"
#include "./SYSTEM/delay/delay.h"
#include "./BSP/LED/led.h"
#include "./BSP/LCD/lcd.h"
#include "./BSP/ADC/adc.h"
#include "adc2.h"
#include "./BSP/TIMER/gtim.h"
#include <stdint.h>
#include <math.h>

#define ADC_DMA_BUF_SIZE    200
#define ADC_DMA_BUF_SIZE2   200

uint16_t g_adc_dma_buf[ADC_DMA_BUF_SIZE];     /* ADC1 DMA BUF,PA1 */
uint16_t g_adc2_dma_buf[ADC_DMA_BUF_SIZE2];   /* ADC2 DMA BUF,PB0 */

extern uint8_t g_adc_dma_sta;                 /* ADC1 DMA???? */
extern uint8_t g_adc2_dma_sta;                /* ADC2 DMA???? */


/* ??ADC???????????? */
float ADC_Get_AverageVoltage(uint16_t *buf, uint16_t len)
{
    uint32_t sum = 0;
    float adc_avg = 0.0f;
    float voltage = 0.0f;

    for (uint16_t i = 0; i < len; i++)
    {
        sum += buf[i];
    }

    adc_avg = (float)sum / len;
    voltage = adc_avg * (3.3f / 4095.0f);

    return voltage;
}

/*------------IQ¼ÆËãº¯Êý-----------------------*/
void IQ_Calc(float voltage1, float voltage2)
{
    /* ========= ????IQ ========= */
    float UI = voltage1;   // I??(??)
    float UQ = voltage2;   // Q??(??)

    /* ========= ???? ========= */
    float K = 2.0f * sqrtf(UI * UI + UQ * UQ);

    /* ========= ???? ========= */
    float phi_rad = atan2f(UQ, UI);   // ???????? atan2f(-UQ, UI)
    float phi_deg = phi_rad * 180.0f / 3.1415926f;

    /* ========= ?dB(??) ========= */
    float gain_db = 20.0f * log10f(K);

    /* ========= ?? ========= */
    printf("UI = %.4f V, UQ = %.4f V\r\n", UI, UQ);
    printf("K = %.4f\r\n", K);
    printf("Gain = %.2f dB\r\n", gain_db);
    printf("Phase = %.2f deg\r\n", phi_deg);
    printf("----------------------------------\r\n");
}

int main(void)
{
    float voltage1 = 0.0f;
    float voltage2 = 0.0f;

    /* ??? */
    HAL_Init();                             /* ???HAL? */
    sys_stm32_clock_init(336, 8, 2, 7);     /* 168MHz */
    delay_init(168);                        /* ????? */
    usart_init(115200);                     /* ??115200 */
    led_init();                             /* LED??? */

    gtim_timx_int_init(83, 99);            /* TIM3??,50kHz */

    /* ADC1 ??? */
    adc_dma_init((uint32_t)&g_adc_dma_buf);
    adc_dma_enable(ADC_DMA_BUF_SIZE);

    /* ADC2 ??? */
    adc2_dma_init((uint32_t)&g_adc2_dma_buf);
    adc2_dma_enable(ADC_DMA_BUF_SIZE2);

    while (1)
    {
        /* ????DMA??? */
        if ((g_adc_dma_sta == 1) && (g_adc2_dma_sta == 1))
        {
            /* ??????? */
            voltage1 = ADC_Get_AverageVoltage(g_adc_dma_buf, ADC_DMA_BUF_SIZE);
            voltage2 = ADC_Get_AverageVoltage(g_adc2_dma_buf, ADC_DMA_BUF_SIZE2);

            /* ???? */
            printf("ADC1 Avg Voltage (PA1) = %.4f V\r\n", voltage1);
            printf("ADC2 Avg Voltage (PB0) = %.4f V\r\n", voltage2);
            printf("----------------------------------\r\n");
            /*IQ¼ÆËã*/
					       
            IQ_Calc(voltage1, voltage2);
            /* ?????,??????? */
            g_adc_dma_sta = 0;
            g_adc2_dma_sta = 0;

            /* ????DMA?? */
            adc_dma_enable(ADC_DMA_BUF_SIZE);
            adc2_dma_enable(ADC_DMA_BUF_SIZE2);
        }

        LED0_TOGGLE();
        delay_ms(100);
    }
}