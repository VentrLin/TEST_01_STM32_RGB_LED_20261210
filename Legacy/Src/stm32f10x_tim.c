/**
 * @file    stm32f10x_tim.c
 * @brief   General purpose timer implementation (SPL-compatible).
 */
#include "stm32f10x.h"

/* 功能：通用定时器时基初始化（预分频、重装载值、计数模式）。 */
void TIM_TimeBaseInit(TIM_TypeDef *TIMx,
                      const TIM_TimeBaseInitTypeDef *TIM_TimeBaseInitStruct)
{
    uint32_t tmpcr1;

    if ((TIMx == 0) || (TIM_TimeBaseInitStruct == 0)) {
        return;
    }

    tmpcr1 = TIMx->CR1;
    tmpcr1 &= ~((uint32_t)0x0060UL);   /* CMS[5:6] */
    tmpcr1 |= (uint32_t)TIM_TimeBaseInitStruct->TIM_CounterMode & 0x0060UL;
    TIMx->CR1 = tmpcr1;

    TIMx->PSC = TIM_TimeBaseInitStruct->TIM_Prescaler;
    TIMx->ARR = TIM_TimeBaseInitStruct->TIM_Period;

    TIMx->EGR = 0x0001UL;              /* UG: reload PSC/ARR */
}

/* 功能：初始化一个输出比较通道为 PWM 模式。 */
static void TIM_OCxInit(TIM_TypeDef *TIMx,
                        const TIM_OCInitTypeDef *TIM_OCInitStruct,
                        uint8_t channel)
{
    volatile uint32_t *ccmr;
    uint32_t shift = 0UL;
    uint32_t mode_mask = 0UL;
    uint32_t pe_mask = 0UL;
    uint32_t ccer_enable = 0UL;
    uint32_t ccer_polarity = 0UL;

    if (channel == 1UL) {
        ccmr = &TIMx->CCMR1; mode_mask = 0x000000F0UL; pe_mask = 0x00000008UL;
        ccer_enable = 0x00000001UL; ccer_polarity = 0x00000002UL;
    } else if (channel == 2UL) {
        ccmr = &TIMx->CCMR1; mode_mask = 0x0000F000UL; pe_mask = 0x00000800UL;
        shift = 8UL;
        ccer_enable = 0x00000010UL; ccer_polarity = 0x00000020UL;
    } else if (channel == 3UL) {
        ccmr = &TIMx->CCMR2; mode_mask = 0x000000F0UL; pe_mask = 0x00000008UL;
        ccer_enable = 0x00000100UL; ccer_polarity = 0x00000200UL;
    } else {
        ccmr = &TIMx->CCMR2; mode_mask = 0x0000F000UL; pe_mask = 0x00000800UL;
        shift = 8UL;
        ccer_enable = 0x00001000UL; ccer_polarity = 0x00002000UL;
    }

    *ccmr &= ~mode_mask;
    *ccmr |= ((uint32_t)TIM_OCInitStruct->TIM_OCMode << shift);

    if (TIM_OCInitStruct->TIM_OCMode == TIM_OCMode_Timing) {
        *ccmr &= ~pe_mask;
    } else {
        *ccmr |= pe_mask;              /* output compare preload enable */
    }

    if (TIM_OCInitStruct->TIM_OCPolarity == TIM_OCPolarity_Low) {
        TIMx->CCER |= ccer_polarity;
    } else {
        TIMx->CCER &= ~ccer_polarity;
    }

    if (TIM_OCInitStruct->TIM_OutputState == TIM_OutputState_Enable) {
        TIMx->CCER |= ccer_enable;
    } else {
        TIMx->CCER &= ~ccer_enable;
    }

    switch (channel) {
        case 1UL: TIMx->CCR1 = TIM_OCInitStruct->TIM_Pulse; break;
        case 2UL: TIMx->CCR2 = TIM_OCInitStruct->TIM_Pulse; break;
        case 3UL: TIMx->CCR3 = TIM_OCInitStruct->TIM_Pulse; break;
        case 4UL: TIMx->CCR4 = TIM_OCInitStruct->TIM_Pulse; break;
        default: break;
    }
}

void TIM_OC1Init(TIM_TypeDef *TIMx, const TIM_OCInitTypeDef *TIM_OCInitStruct)
{
    TIM_OCxInit(TIMx, TIM_OCInitStruct, 1UL);
}
void TIM_OC2Init(TIM_TypeDef *TIMx, const TIM_OCInitTypeDef *TIM_OCInitStruct)
{
    TIM_OCxInit(TIMx, TIM_OCInitStruct, 2UL);
}
void TIM_OC3Init(TIM_TypeDef *TIMx, const TIM_OCInitTypeDef *TIM_OCInitStruct)
{
    TIM_OCxInit(TIMx, TIM_OCInitStruct, 3UL);
}
void TIM_OC4Init(TIM_TypeDef *TIMx, const TIM_OCInitTypeDef *TIM_OCInitStruct)
{
    TIM_OCxInit(TIMx, TIM_OCInitStruct, 4UL);
}

void TIM_SetCompare1(TIM_TypeDef *TIMx, uint16_t Compare1) { TIMx->CCR1 = Compare1; }
void TIM_SetCompare2(TIM_TypeDef *TIMx, uint16_t Compare2) { TIMx->CCR2 = Compare2; }
void TIM_SetCompare3(TIM_TypeDef *TIMx, uint16_t Compare3) { TIMx->CCR3 = Compare3; }
void TIM_SetCompare4(TIM_TypeDef *TIMx, uint16_t Compare4) { TIMx->CCR4 = Compare4; }

/* 功能：使能或禁能自动重装载预加载寄存器。 */
void TIM_ARRPreloadConfig(TIM_TypeDef *TIMx, FunctionalState NewState)
{
    if (NewState != DISABLE) {
        TIMx->CR1 |= 0x00000080UL;     /* ARPE */
    } else {
        TIMx->CR1 &= ~0x00000080UL;
    }
}

/* 功能：开启或关闭定时器计数器。 */
void TIM_Cmd(TIM_TypeDef *TIMx, FunctionalState NewState)
{
    if (NewState != DISABLE) {
        TIMx->CR1 |= 0x00000001UL;     /* CEN */
    } else {
        TIMx->CR1 &= ~0x00000001UL;
    }
}

/* 功能：把定时器寄存器恢复为复位值。 */
void TIM_DeInit(TIM_TypeDef *TIMx)
{
    if (TIMx == 0) {
        return;
    }
    TIMx->CR1   = 0x00000000UL;
    TIMx->CR2   = 0x00000000UL;
    TIMx->SMCR  = 0x00000000UL;
    TIMx->DIER  = 0x00000000UL;
    TIMx->SR    = 0x00000000UL;
    TIMx->EGR   = 0x00000000UL;
    TIMx->CCMR1 = 0x00000000UL;
    TIMx->CCMR2 = 0x00000000UL;
    TIMx->CCER  = 0x00000000UL;
    TIMx->PSC   = 0x00000000UL;
    TIMx->ARR   = 0x0000FFFFUL;
    TIMx->CCR1  = 0x00000000UL;
    TIMx->CCR2  = 0x00000000UL;
    TIMx->CCR3  = 0x00000000UL;
    TIMx->CCR4  = 0x00000000UL;
}
