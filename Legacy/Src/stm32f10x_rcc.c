/**
 * @file    stm32f10x_rcc.c
 * @brief   Reset and clock control implementation (SPL-compatible).
 */
#include "stm32f10x.h"

#define RCC_HSE_OFF  ((uint32_t)0x00000000U)

/* 功能：把 RCC 寄存器恢复到复位默认值。 */
void RCC_DeInit(void)
{
    RCC->CR |= 0x00000001UL;      /* HSION */
    RCC->CFGR = 0x00000000UL;
    RCC->CR &= 0xFEF6FFFFUL;      /* clear HSEON, PLLON, CSSON */
    RCC->CR &= 0xFFFBFFFFUL;      /* clear HSEBYP */
    RCC->CFGR &= 0xFF240000UL;    /* keep reserved bits */
    RCC->CIR = 0x00000000UL;
}

/* 功能：开启或关闭外部高速晶振。 */
void RCC_HSEConfig(uint32_t RCC_HSE)
{
    RCC->CR &= ~(RCC_HSE_ON | RCC_HSE_BYPASS);
    if (RCC_HSE != RCC_HSE_OFF) {
        RCC->CR |= RCC_HSE;
    }
}

/* 功能：等待 HSE 起振，带超时返回。 */
ErrorStatus RCC_WaitForHSEStartUp(void)
{
    uint32_t timeout = 0x5000UL;

    while (((RCC->CR & (1UL << 17)) == 0UL) && (timeout != 0UL)) {
        timeout--;
    }
    return ((RCC->CR & (1UL << 17)) != 0UL) ? SUCCESS : ERROR;
}

/* 功能：开启或关闭内部高速晶振。 */
void RCC_HSICmd(FunctionalState NewState)
{
    if (NewState != DISABLE) {
        RCC->CR |= 0x00000001UL;
    } else {
        RCC->CR &= ~0x00000001UL;
    }
}

/* 功能：配置 PLL 输入源和倍频系数。 */
void RCC_PLLConfig(uint32_t RCC_PLLSource, uint32_t RCC_PLLMul)
{
    uint32_t tmp = RCC->CFGR;

    tmp &= ~0x00350000UL;          /* PLLSRC, PLLXTPRE, PLLMUL[21:18] */
    tmp |= RCC_PLLSource | RCC_PLLMul;
    RCC->CFGR = tmp;
}

/* 功能：开启或关闭 PLL。 */
void RCC_PLLCmd(FunctionalState NewState)
{
    if (NewState != DISABLE) {
        RCC->CR |= 0x01000000UL;
    } else {
        RCC->CR &= ~0x01000000UL;
    }
}

/* 功能：选择系统时钟源（HSI / HSE / PLL）。 */
void RCC_SYSCLKConfig(uint32_t RCC_SYSCLKSource)
{
    uint32_t tmp = RCC->CFGR;

    tmp &= ~0x00000003UL;
    tmp |= RCC_SYSCLKSource;
    RCC->CFGR = tmp;
}

/* 功能：返回当前系统时钟源的状态编码。 */
uint8_t RCC_GetSYSCLKSource(void)
{
    return (uint8_t)((RCC->CFGR >> 2UL) & 0x03UL);
}

/* 功能：配置 AHB 预分频器（HCLK）。 */
void RCC_HCLKConfig(uint32_t RCC_SYSCLK)
{
    uint32_t tmp = RCC->CFGR;

    tmp &= ~0x000000F0UL;
    tmp |= RCC_SYSCLK;
    RCC->CFGR = tmp;
}

/* 功能：配置 APB1 预分频器（PCLK1）。 */
void RCC_PCLK1Config(uint32_t RCC_HCLK)
{
    uint32_t tmp = RCC->CFGR;

    tmp &= ~0x00000700UL;
    tmp |= RCC_HCLK;
    RCC->CFGR = tmp;
}

/* 功能：配置 APB2 预分频器（PCLK2）。 */
void RCC_PCLK2Config(uint32_t RCC_HCLK)
{
    uint32_t tmp = RCC->CFGR;

    tmp &= ~0x00003800UL;
    tmp |= RCC_HCLK;
    RCC->CFGR = tmp;
}

/* 功能：使能或禁能 APB2 总线外设时钟。 */
void RCC_APB2PeriphClockCmd(uint32_t RCC_APB2Periph, FunctionalState NewState)
{
    if (NewState != DISABLE) {
        RCC->APB2ENR |= RCC_APB2Periph;
    } else {
        RCC->APB2ENR &= ~RCC_APB2Periph;
    }
}

/* 功能：使能或禁能 APB1 总线外设时钟。 */
void RCC_APB1PeriphClockCmd(uint32_t RCC_APB1Periph, FunctionalState NewState)
{
    if (NewState != DISABLE) {
        RCC->APB1ENR |= RCC_APB1Periph;
    } else {
        RCC->APB1ENR &= ~RCC_APB1Periph;
    }
}

/* 功能：使能或禁能 AHB 总线外设时钟。 */
void RCC_AHBPeriphClockCmd(uint32_t RCC_AHBPeriph, FunctionalState NewState)
{
    if (NewState != DISABLE) {
        RCC->AHBENR |= RCC_AHBPeriph;
    } else {
        RCC->AHBENR &= ~RCC_AHBPeriph;
    }
}

/* 功能：根据当前寄存器配置计算各总线时钟频率。 */
void RCC_GetClocksFreq(RCC_ClocksTypeDef *RCC_Clocks)
{
    uint32_t pllmul = 2UL;
    uint32_t hpre;
    uint32_t ppre1;
    uint32_t ppre2;
    uint32_t sysclk;
    static const uint16_t ahb_div[16] = {1,1,1,1,1,1,1,1,2,4,8,16,64,128,256,512};
    static const uint8_t apb_div[8]  = {1,1,1,1,2,4,8,16};

    switch ((RCC->CFGR >> 18UL) & 0x0FUL) {
        case 0: pllmul = 2UL;  break;
        case 1: pllmul = 3UL;  break;
        case 2: pllmul = 4UL;  break;
        case 3: pllmul = 5UL;  break;
        case 4: pllmul = 6UL;  break;
        case 5: pllmul = 7UL;  break;
        case 6: pllmul = 8UL;  break;
        case 7: pllmul = 9UL;  break;
        case 8: pllmul = 10UL; break;
        default: pllmul = 2UL; break;
    }

    switch ((RCC->CFGR >> 2UL) & 0x03UL) {
        case 0: sysclk = 8000000UL; break;
        case 1: sysclk = 8000000UL; break;
        case 2: sysclk = 8000000UL * pllmul; break;
        default: sysclk = 8000000UL; break;
    }

    hpre  = (RCC->CFGR >> 4UL) & 0x0FUL;
    ppre1 = (RCC->CFGR >> 8UL) & 0x07UL;
    ppre2 = (RCC->CFGR >> 11UL) & 0x07UL;

    RCC_Clocks->SYSCLK_Frequency = sysclk;
    RCC_Clocks->HCLK_Frequency   = sysclk / ahb_div[hpre];
    RCC_Clocks->PCLK1_Frequency  = RCC_Clocks->HCLK_Frequency / apb_div[ppre1];
    RCC_Clocks->PCLK2_Frequency  = RCC_Clocks->HCLK_Frequency / apb_div[ppre2];
    RCC_Clocks->ADCCLK_Frequency = RCC_Clocks->PCLK2_Frequency /
                                   ((ppre2 & 0x04UL) ? 6UL : 2UL);
}

/* 功能：读取 RCC 状态标志。 */
FlagStatus RCC_GetFlagStatus(uint8_t RCC_FLAG)
{
    return ((RCC->CR >> (RCC_FLAG & 0x1FUL)) & 0x01UL) ? SET : RESET;
}
