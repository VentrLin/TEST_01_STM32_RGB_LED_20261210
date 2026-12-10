/**
 * @file    misc.c
 * @brief   NVIC configuration (SPL-compatible).
 */
#include "stm32f10x.h"

#define SCB_AIRCR   (*(volatile uint32_t *)0xE000ED0CUL)

/* 功能：设置优先级分组（占据 SCB->AIRCR 的 PRIGROUP 位）。 */
void NVIC_PriorityGroupConfig(uint32_t NVIC_PriorityGroup)
{
    uint32_t tmp = SCB_AIRCR;

    tmp &= 0x0000F8FFUL;                 /* clear VECTKEY and PRIGROUP */
    tmp |= NVIC_PriorityGroup;
    tmp |= 0x05FA0000UL;                 /* VECTKEY */
    SCB_AIRCR = tmp;
}

/* 功能：按标准库算法初始化一个外部中断通道的优先级并使能/禁能。 */
void NVIC_Init(const NVIC_InitTypeDef *NVIC_InitStruct)
{
    uint32_t tmppriority = 0UL;
    uint32_t tmppre = 0UL;
    uint32_t tmpsub = 0x0FUL;
    uint8_t  irq;

    if (NVIC_InitStruct == 0) {
        return;
    }
    irq = NVIC_InitStruct->NVIC_IRQChannel;

    /* Calculate the final 4-bit priority field exactly as SPL does. */
    tmppriority = (0x700UL - ((SCB_AIRCR >> 8UL) & 0x700UL)) >> 8UL;
    tmppre = 0x4UL - tmppriority;
    tmpsub = tmppriority ? (0x0FUL >> tmppriority) : 0UL;

    tmppriority = (uint32_t)NVIC_InitStruct->NVIC_IRQChannelPreemptionPriority << tmppre;
    tmppriority |= (uint32_t)NVIC_InitStruct->NVIC_IRQChannelSubPriority & tmpsub;
    tmppriority <<= 4UL;

    NVIC->IP[irq] = (uint8_t)tmppriority;

    if (NVIC_InitStruct->NVIC_IRQChannelCmd != DISABLE) {
        NVIC->ISER[(uint32_t)irq >> 5UL] = (uint32_t)1UL << ((uint32_t)irq & 0x1FUL);
    } else {
        NVIC->ICER[(uint32_t)irq >> 5UL] = (uint32_t)1UL << ((uint32_t)irq & 0x1FUL);
    }
}
