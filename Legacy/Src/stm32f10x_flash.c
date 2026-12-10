/**
 * @file    stm32f10x_flash.c
 * @brief   Flash controller implementation (SPL-compatible).
 */
#include "stm32f10x.h"

/* 功能：设置 Flash 等待周期数（72 MHz 需要 2 个等待周期）。 */
void FLASH_SetLatency(uint32_t FLASH_Latency)
{
    uint32_t tmpreg = FLASH->ACR;

    tmpreg &= ~0x00000007UL;
    tmpreg |= FLASH_Latency;
    FLASH->ACR = tmpreg;
}

/* 功能：使能或禁能 Flash 预取缓冲。 */
void FLASH_PrefetchBufferCmd(FunctionalState NewState)
{
    if (NewState != DISABLE) {
        FLASH->ACR |= 0x00000010UL;    /* PRFTBE */
    } else {
        FLASH->ACR &= ~0x00000010UL;
    }
}

/* 功能：解锁 Flash 控制寄存器以允许擦写。 */
void FLASH_Unlock(void)
{
    if ((FLASH->CR & 0x00000080UL) != 0UL) {
        FLASH->KEYR = 0x45670123UL;
        FLASH->KEYR = 0xCDEF89ABUL;
    }
}

/* 功能：锁定 Flash 控制寄存器。 */
void FLASH_Lock(void)
{
    FLASH->CR |= 0x00000080UL;
}

/* 功能：读取 Flash 状态标志。 */
FlagStatus FLASH_GetFlagStatus(uint32_t FLASH_FLAG)
{
    return ((FLASH->SR & FLASH_FLAG) != 0UL) ? SET : RESET;
}

/* 功能：清除 Flash 状态标志（写 1 清除 EOP/PGERR/WRPRTERR）。 */
void FLASH_ClearFlag(uint32_t FLASH_FLAG)
{
    FLASH->SR = FLASH_FLAG & 0x00000034UL;
}

/* 功能：等待 Flash 操作结束，返回是否成功。 */
static uint32_t FLASH_WaitForLastOperation(void)
{
    uint32_t timeout = 0x100000UL;

    while ((FLASH->SR & FLASH_FLAG_BSY) != 0UL) {
        if (timeout-- == 0UL) {
            return 1UL;
        }
    }
    return 0UL;
}

/* 功能：擦除指定地址的 Flash 页。 */
uint32_t FLASH_ErasePage(uint32_t Page_Address)
{
    uint32_t status = FLASH_WaitForLastOperation();

    if (status == 0UL) {
        FLASH->CR |= 0x00000002UL;     /* PER */
        FLASH->AR = Page_Address;
        FLASH->CR |= 0x00000040UL;     /* STRT */
        status = FLASH_WaitForLastOperation();
        FLASH->CR &= ~0x00000002UL;
        if ((status == 0UL) &&
            (FLASH->SR & (FLASH_FLAG_PGERR | FLASH_FLAG_WRPRTERR)) != 0UL) {
            status = 1UL;
        }
        FLASH_ClearFlag(FLASH_FLAG_EOP | FLASH_FLAG_PGERR | FLASH_FLAG_WRPRTERR);
    }
    return status;
}

/* 功能：在指定地址写入一个半字（16 位）。 */
uint32_t FLASH_ProgramHalfWord(uint32_t Address, uint16_t Data)
{
    uint32_t status = FLASH_WaitForLastOperation();

    if (status == 0UL) {
        FLASH->CR |= 0x00000001UL;     /* PG */
        *(volatile uint16_t *)Address = Data;
        status = FLASH_WaitForLastOperation();
        FLASH->CR &= ~0x00000001UL;
        if ((status == 0UL) && ((FLASH->SR & FLASH_FLAG_PGERR) != 0UL)) {
            status = 1UL;
        }
        FLASH_ClearFlag(FLASH_FLAG_EOP | FLASH_FLAG_PGERR | FLASH_FLAG_WRPRTERR);
    }
    return status;
}
