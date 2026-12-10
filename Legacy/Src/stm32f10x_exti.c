/**
 * @file    stm32f10x_exti.c
 * @brief   EXTI implementation (SPL-compatible).
 */
#include "stm32f10x.h"

/* 功能：初始化外部中断线（触发方式、中断/事件模式、使能状态）。 */
void EXTI_Init(const EXTI_InitTypeDef *EXTI_InitStruct)
{
    uint32_t line;

    if (EXTI_InitStruct == 0) {
        return;
    }
    line = EXTI_InitStruct->EXTI_Line;
    if (line == 0UL) {
        return;
    }

    if (EXTI_InitStruct->EXTI_LineCmd != DISABLE) {
        if (EXTI_InitStruct->EXTI_Mode == EXTI_Mode_Interrupt) {
            EXTI->IMR |= line;
        } else {
            EXTI->EMR |= line;
        }

        switch (EXTI_InitStruct->EXTI_Trigger) {
            case EXTI_Trigger_Rising:
                EXTI->RTSR |= line;
                EXTI->FTSR &= ~line;
                break;
            case EXTI_Trigger_Falling:
                EXTI->RTSR &= ~line;
                EXTI->FTSR |= line;
                break;
            case EXTI_Trigger_Rising_Falling:
                EXTI->RTSR |= line;
                EXTI->FTSR |= line;
                break;
            default:
                break;
        }
    } else {
        EXTI->IMR &= ~line;
        EXTI->EMR &= ~line;
    }
}

/* 功能：读取某条 EXTI 线的中断挂起状态（同时考虑屏蔽位）。 */
ITStatus EXTI_GetITStatus(uint32_t EXTI_Line)
{
    return (((EXTI->IMR & EXTI_Line) != 0UL) &&
            ((EXTI->PR & EXTI_Line) != 0UL)) ? SET : RESET;
}

/* 功能：清除某条 EXTI 线的挂起位（写 1 清零）。 */
void EXTI_ClearITPendingBit(uint32_t EXTI_Line)
{
    EXTI->PR = EXTI_Line;
}
