/**
 * @file    system_stm32f10x.h
 * @brief   CMSIS-like system clock interface.
 */
#ifndef __SYSTEM_STM32F10X_H
#define __SYSTEM_STM32F10X_H

#include <stdint.h>

extern uint32_t SystemCoreClock;   /*!< System clock frequency (Hz) */

void SystemInit(void);
void SystemCoreClockUpdate(void);

#endif /* __SYSTEM_STM32F10X_H */
