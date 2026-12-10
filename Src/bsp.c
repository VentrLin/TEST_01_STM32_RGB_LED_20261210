/**
 * @file    bsp.c
 * @brief   Configure the system clock to 72 MHz using the SPL RCC API.
 *
 *          8 MHz HSE -> PLL x9 -> SYSCLK 72 MHz
 *          AHB 72 MHz / APB1 36 MHz / APB2 72 MHz
 */
#include "stm32f10x.h"
#include "bsp.h"

/* 功能：使用标准库 RCC 接口把系统时钟配置为 72 MHz。 */
void RCC_Configuration(void)
{
    RCC_ClocksTypeDef clocks;

    RCC_DeInit();

    RCC_HSEConfig(RCC_HSE_ON);
    if (RCC_WaitForHSEStartUp() == SUCCESS) {
        FLASH_PrefetchBufferCmd(ENABLE);
        FLASH_SetLatency(FLASH_Latency_2);

        RCC_HCLKConfig(RCC_SYSCLK_Div1);   /* HCLK  = 72 MHz */
        RCC_PCLK1Config(RCC_HCLK_Div2);    /* PCLK1 = 36 MHz */
        RCC_PCLK2Config(RCC_HCLK_Div1);    /* PCLK2 = 72 MHz */

        RCC_PLLConfig(RCC_PLLSource_HSE_Div1, RCC_PLLMul_9);
        RCC_PLLCmd(ENABLE);
        while (RCC_GetFlagStatus(RCC_FLAG_PLLRDY) == RESET) {
        }

        RCC_SYSCLKConfig(RCC_SYSCLKSource_PLLCLK);
        /* Official SPL returns the CFGR_SWS bitfield (PLL = 0x08), not SW. */
        while (RCC_GetSYSCLKSource() != 0x08U) {   /* SWS = PLL */
        }
    }

    SystemCoreClockUpdate();
    RCC_GetClocksFreq(&clocks);   /* kept for debugger inspection */
    (void)clocks;
}
