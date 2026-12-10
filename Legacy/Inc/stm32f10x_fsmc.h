/**
 * @file    stm32f10x_fsmc.h
 * @brief   Flexible static memory controller (SPL-compatible).
 */
#ifndef __STM32F10X_FSMC_H
#define __STM32F10X_FSMC_H

#include "stm32f10x.h"

#define FSMC_Bank1_NORSRAM1        ((uint32_t)0x00000000U)
#define FSMC_Bank1_NORSRAM2        ((uint32_t)0x00000002U)
#define FSMC_Bank1_NORSRAM3        ((uint32_t)0x00000004U)
#define FSMC_Bank1_NORSRAM4        ((uint32_t)0x00000006U)

#define FSMC_DataAddressMux_Disable ((uint32_t)0x00000000U)
#define FSMC_DataAddressMux_Enable  ((uint32_t)0x00000002U)
#define FSMC_MemoryType_SRAM        ((uint32_t)0x00000000U)
#define FSMC_MemoryType_PSRAM       ((uint32_t)0x00000004U)
#define FSMC_MemoryType_NOR         ((uint32_t)0x00000008U)
#define FSMC_MemoryDataWidth_8b     ((uint32_t)0x00000000U)
#define FSMC_MemoryDataWidth_16b    ((uint32_t)0x00000010U)
#define FSMC_BurstAccessMode_Disable ((uint32_t)0x00000000U)
#define FSMC_WaitSignalPolarity_Low ((uint32_t)0x00000000U)
#define FSMC_WrapMode_Disable       ((uint32_t)0x00000000U)
#define FSMC_WaitSignalActive_BeforeWaitState ((uint32_t)0x00000000U)
#define FSMC_WriteOperation_Enable  ((uint32_t)0x00001000U)
#define FSMC_WaitSignal_Disable     ((uint32_t)0x00000000U)
#define FSMC_ExtendedMode_Disable   ((uint32_t)0x00000000U)
#define FSMC_WriteBurst_Disable     ((uint32_t)0x00000000U)
#define FSMC_AccessMode_A           ((uint32_t)0x00000000U)
#define FSMC_AccessMode_B           ((uint32_t)0x10000000U)
#define FSMC_AccessMode_C           ((uint32_t)0x20000000U)
#define FSMC_AccessMode_D           ((uint32_t)0x30000000U)

typedef struct {
    uint32_t FSMC_Bank;
    uint32_t FSMC_DataAddressMux;
    uint32_t FSMC_MemoryType;
    uint32_t FSMC_MemoryDataWidth;
    uint32_t FSMC_BurstAccessMode;
    uint32_t FSMC_WaitSignalPolarity;
    uint32_t FSMC_WrapMode;
    uint32_t FSMC_WaitSignalActive;
    uint32_t FSMC_WriteOperation;
    uint32_t FSMC_WaitSignal;
    uint32_t FSMC_ExtendedMode;
    uint32_t FSMC_WriteBurst;
} FSMC_NORSRAMInitTypeDef;

typedef struct {
    uint32_t FSMC_AddressSetupTime;
    uint32_t FSMC_AddressHoldTime;
    uint32_t FSMC_DataSetupTime;
    uint32_t FSMC_BusTurnAroundDuration;
    uint32_t FSMC_CLKDivision;
    uint32_t FSMC_DataLatency;
    uint32_t FSMC_AccessMode;
} FSMC_NORSRAMTimingInitTypeDef;

void FSMC_NORSRAMInit(const FSMC_NORSRAMInitTypeDef *FSMC_NORSRAMInitStruct,
                      const FSMC_NORSRAMTimingInitTypeDef *Timing);
void FSMC_NORSRAMCmd(uint32_t FSMC_Bank, FunctionalState NewState);

#endif /* __STM32F10X_FSMC_H */
