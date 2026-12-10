/**
 * @file    rgb_led.h
 * @brief   RGB LED PWM driver using TIM3 partial remap.
 *
 *          Hardware (Wildfire Domineering V2 / STM32F103ZET6):
 *            PB5 -> TIM3_CH2 -> RED   (common anode, active LOW)
 *            PB0 -> TIM3_CH3 -> GREEN
 *            PB1 -> TIM3_CH4 -> BLUE
 */
#ifndef __RGB_LED_H
#define __RGB_LED_H

#include "stm32f10x.h"

#define RGB_PWM_PERIOD   999U    /* ARR: 72MHz / 72 / 1000 = 1 kHz */
#define RGB_FULL_SCALE   1000U   /* ARR + 1 */
#define RGB_LEVEL_MAX    10U     /* 10 brightness levels */

void RGB_LED_Init(void);
void RGB_LED_SetColor(uint32_t rgb24, uint8_t brightness);

#endif /* __RGB_LED_H */
