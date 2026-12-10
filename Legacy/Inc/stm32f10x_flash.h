/**
 * @file    stm32f10x_flash.h
 * @brief   Flash controller (SPL-compatible).
 */
#ifndef __STM32F10X_FLASH_H
#define __STM32F10X_FLASH_H

#include "stm32f10x.h"

#define FLASH_FLAG_BSY       ((uint32_t)0x00000001U)
#define FLASH_FLAG_PGERR     ((uint32_t)0x00000004U)
#define FLASH_FLAG_WRPRTERR  ((uint32_t)0x00000010U)
#define FLASH_FLAG_EOP       ((uint32_t)0x00000020U)

void     FLASH_SetLatency(uint32_t FLASH_Latency);
void     FLASH_PrefetchBufferCmd(FunctionalState NewState);
void     FLASH_Unlock(void);
void     FLASH_Lock(void);
FlagStatus FLASH_GetFlagStatus(uint32_t FLASH_FLAG);
void     FLASH_ClearFlag(uint32_t FLASH_FLAG);
uint32_t FLASH_ErasePage(uint32_t Page_Address);
uint32_t FLASH_ProgramHalfWord(uint32_t Address, uint16_t Data);

#endif /* __STM32F10X_FLASH_H */
