/**
 * @file    misc.h
 * @brief   NVIC and SysTick configuration API (SPL "misc" module).
 */
#ifndef __MISC_H
#define __MISC_H

#include "stm32f10x.h"

typedef enum {
    NVIC_PriorityGroup_0 = 0x700,
    NVIC_PriorityGroup_1 = 0x600,
    NVIC_PriorityGroup_2 = 0x500,
    NVIC_PriorityGroup_3 = 0x400,
    NVIC_PriorityGroup_4 = 0x300
} NVIC_PriorityGroupTypeDef;

typedef struct {
    uint8_t NVIC_IRQChannel;
    uint8_t NVIC_IRQChannelPreemptionPriority;
    uint8_t NVIC_IRQChannelSubPriority;
    FunctionalState NVIC_IRQChannelCmd;
} NVIC_InitTypeDef;

void NVIC_PriorityGroupConfig(uint32_t NVIC_PriorityGroup);
void NVIC_Init(const NVIC_InitTypeDef *NVIC_InitStruct);

#endif /* __MISC_H */
