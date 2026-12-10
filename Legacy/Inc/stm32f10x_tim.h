/**
 * @file    stm32f10x_tim.h
 * @brief   General purpose timers (SPL-compatible).
 */
#ifndef __STM32F10X_TIM_H
#define __STM32F10X_TIM_H

#include "stm32f10x.h"

typedef enum {
    TIM_CounterMode_Up   = 0x0000,
    TIM_CounterMode_Down = 0x0010,
    TIM_CounterMode_CenterAligned1 = 0x0020,
    TIM_CounterMode_CenterAligned2 = 0x0040,
    TIM_CounterMode_CenterAligned3 = 0x0060
} TIM_CounterMode_TypeDef;

typedef enum {
    TIM_OCMode_Timing  = 0x0000,
    TIM_OCMode_Active  = 0x0010,
    TIM_OCMode_Inactive = 0x0020,
    TIM_OCMode_Toggle  = 0x0030,
    TIM_OCMode_PWM1    = 0x0060,
    TIM_OCMode_PWM2    = 0x0070
} TIM_OCMode_TypeDef;

typedef enum {
    TIM_OutputState_Disable = 0x0000,
    TIM_OutputState_Enable  = 0x0001
} TIM_OutputState_TypeDef;

typedef enum {
    TIM_OCPolarity_High = 0x0000,
    TIM_OCPolarity_Low  = 0x0002
} TIM_OCPolarity_TypeDef;

typedef enum {
    TIM_CKD_DIV1 = 0x0000,
    TIM_CKD_DIV2 = 0x0100,
    TIM_CKD_DIV4 = 0x0200
} TIM_ClockDivision_TypeDef;

typedef struct {
    uint16_t TIM_Prescaler;
    uint16_t TIM_CounterMode;
    uint16_t TIM_Period;
    uint16_t TIM_ClockDivision;
    uint8_t  TIM_RepetitionCounter;
} TIM_TimeBaseInitTypeDef;

typedef struct {
    uint16_t TIM_OCMode;
    uint16_t TIM_OutputState;
    uint16_t TIM_OutputNState;
    uint16_t TIM_Pulse;
    uint16_t TIM_OCPolarity;
    uint16_t TIM_OCNPolarity;
    uint16_t TIM_OCIdleState;
    uint16_t TIM_OCNIdleState;
} TIM_OCInitTypeDef;

void TIM_DeInit(TIM_TypeDef *TIMx);
void TIM_TimeBaseInit(TIM_TypeDef *TIMx, const TIM_TimeBaseInitTypeDef *TIM_TimeBaseInitStruct);
void TIM_OC1Init(TIM_TypeDef *TIMx, const TIM_OCInitTypeDef *TIM_OCInitStruct);
void TIM_OC2Init(TIM_TypeDef *TIMx, const TIM_OCInitTypeDef *TIM_OCInitStruct);
void TIM_OC3Init(TIM_TypeDef *TIMx, const TIM_OCInitTypeDef *TIM_OCInitStruct);
void TIM_OC4Init(TIM_TypeDef *TIMx, const TIM_OCInitTypeDef *TIM_OCInitStruct);
void TIM_SetCompare1(TIM_TypeDef *TIMx, uint16_t Compare1);
void TIM_SetCompare2(TIM_TypeDef *TIMx, uint16_t Compare2);
void TIM_SetCompare3(TIM_TypeDef *TIMx, uint16_t Compare3);
void TIM_SetCompare4(TIM_TypeDef *TIMx, uint16_t Compare4);
void TIM_ARRPreloadConfig(TIM_TypeDef *TIMx, FunctionalState NewState);
void TIM_Cmd(TIM_TypeDef *TIMx, FunctionalState NewState);

#endif /* __STM32F10X_TIM_H */
