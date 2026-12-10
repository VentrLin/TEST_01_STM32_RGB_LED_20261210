/**
 * @file    stm32f10x_fsmc.c
 * @brief   FSMC NOR/SRAM implementation (SPL-compatible).
 */
#include "stm32f10x.h"

/* 功能：根据 Bank 编号取得对应的 BCR/BTR 寄存器地址。 */
static void FSMC_GetBankRegs(uint32_t FSMC_Bank,
                             volatile uint32_t **BCR,
                             volatile uint32_t **BTR)
{
    switch (FSMC_Bank & 0x00000006UL) {
        case FSMC_Bank1_NORSRAM1:
            *BCR = &FSMC->BCR1; *BTR = &FSMC->BTR1;
            break;
        case FSMC_Bank1_NORSRAM2:
            *BCR = &FSMC->BCR2; *BTR = &FSMC->BTR2;
            break;
        case FSMC_Bank1_NORSRAM3:
            *BCR = &FSMC->BCR3; *BTR = &FSMC->BTR3;
            break;
        default:
            *BCR = &FSMC->BCR4; *BTR = &FSMC->BTR4;
            break;
    }
}

/* 功能：初始化 FSMC 的 NOR/SRAM Bank（本工程用于驱动 LCD）。 */
void FSMC_NORSRAMInit(const FSMC_NORSRAMInitTypeDef *FSMC_NORSRAMInitStruct,
                      const FSMC_NORSRAMTimingInitTypeDef *Timing)
{
    volatile uint32_t *bcr;
    volatile uint32_t *btr;
    uint32_t tmpreg;

    if ((FSMC_NORSRAMInitStruct == 0) || (Timing == 0)) {
        return;
    }

    FSMC_GetBankRegs(FSMC_NORSRAMInitStruct->FSMC_Bank, &bcr, &btr);

    tmpreg = FSMC_NORSRAMInitStruct->FSMC_DataAddressMux |
             FSMC_NORSRAMInitStruct->FSMC_MemoryType |
             FSMC_NORSRAMInitStruct->FSMC_MemoryDataWidth |
             FSMC_NORSRAMInitStruct->FSMC_BurstAccessMode |
             FSMC_NORSRAMInitStruct->FSMC_WaitSignalPolarity |
             FSMC_NORSRAMInitStruct->FSMC_WrapMode |
             FSMC_NORSRAMInitStruct->FSMC_WaitSignalActive |
             FSMC_NORSRAMInitStruct->FSMC_WriteOperation |
             FSMC_NORSRAMInitStruct->FSMC_WaitSignal |
             FSMC_NORSRAMInitStruct->FSMC_ExtendedMode |
             FSMC_NORSRAMInitStruct->FSMC_WriteBurst |
             (1UL << 6UL);              /* FACCEN: flash access enable */

    *bcr = tmpreg & ~0x00000001UL;      /* MBKEN is set by FSMC_NORSRAMCmd */

    tmpreg = Timing->FSMC_AddressSetupTime |
             (Timing->FSMC_DataSetupTime << 8UL) |
             (Timing->FSMC_BusTurnAroundDuration << 16UL) |
             (Timing->FSMC_CLKDivision << 20UL) |
             (Timing->FSMC_DataLatency << 24UL) |
             Timing->FSMC_AccessMode;

    *btr = tmpreg;
}

/* 功能：使能或禁能指定的 FSMC NOR/SRAM Bank。 */
void FSMC_NORSRAMCmd(uint32_t FSMC_Bank, FunctionalState NewState)
{
    volatile uint32_t *bcr;
    volatile uint32_t *btr;

    FSMC_GetBankRegs(FSMC_Bank, &bcr, &btr);

    if (NewState != DISABLE) {
        *bcr |= 0x00000001UL;          /* MBKEN */
    } else {
        *bcr &= ~0x00000001UL;
    }
}
