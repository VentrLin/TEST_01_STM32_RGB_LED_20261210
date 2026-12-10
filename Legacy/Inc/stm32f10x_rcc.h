/**
 * @file    stm32f10x_rcc.h
 * @brief   Reset and clock control (SPL-compatible).
 */
#ifndef __STM32F10X_RCC_H
#define __STM32F10X_RCC_H

#include "stm32f10x.h"

typedef struct {
    uint32_t SYSCLK_Frequency;
    uint32_t HCLK_Frequency;
    uint32_t PCLK1_Frequency;
    uint32_t PCLK2_Frequency;
    uint32_t ADCCLK_Frequency;
} RCC_ClocksTypeDef;

void     RCC_DeInit(void);
void     RCC_HSEConfig(uint32_t RCC_HSE);
ErrorStatus RCC_WaitForHSEStartUp(void);
void     RCC_HSICmd(FunctionalState NewState);
void     RCC_PLLConfig(uint32_t RCC_PLLSource, uint32_t RCC_PLLMul);
void     RCC_PLLCmd(FunctionalState NewState);
void     RCC_SYSCLKConfig(uint32_t RCC_SYSCLKSource);
uint8_t  RCC_GetSYSCLKSource(void);
void     RCC_HCLKConfig(uint32_t RCC_SYSCLK);
void     RCC_PCLK1Config(uint32_t RCC_HCLK);
void     RCC_PCLK2Config(uint32_t RCC_HCLK);
void     RCC_APB2PeriphClockCmd(uint32_t RCC_APB2Periph, FunctionalState NewState);
void     RCC_APB1PeriphClockCmd(uint32_t RCC_APB1Periph, FunctionalState NewState);
void     RCC_AHBPeriphClockCmd(uint32_t RCC_AHBPeriph, FunctionalState NewState);
void     RCC_GetClocksFreq(RCC_ClocksTypeDef *RCC_Clocks);
FlagStatus RCC_GetFlagStatus(uint8_t RCC_FLAG);

#endif /* __STM32F10X_RCC_H */
