/**
 * @file    core_cm3.h
 * @brief   Cortex-M3 core register definitions (SysTick, NVIC, SCB).
 */
#ifndef __CORE_CM3_H
#define __CORE_CM3_H

#include <stdint.h>

typedef struct {
    volatile uint32_t ISER[8];
    uint32_t          RESERVED0[24];
    volatile uint32_t ICER[8];
    uint32_t          RESERVED1[24];
    volatile uint32_t ISPR[8];
    uint32_t          RESERVED2[24];
    volatile uint32_t ICPR[8];
    uint32_t          RESERVED3[24];
    volatile uint32_t IABR[8];
    uint32_t          RESERVED4[56];
    volatile uint8_t  IP[240];
    uint32_t          RESERVED5[644];
    volatile uint32_t STIR;
} NVIC_Type;

typedef struct {
    volatile uint32_t CTRL;
    volatile uint32_t LOAD;
    volatile uint32_t VAL;
    volatile uint32_t CALIB;
} SysTick_Type;

#define NVIC     ((NVIC_Type *)0xE000E100UL)
#define SysTick  ((SysTick_Type *)0xE000E010UL)

/** Configure SysTick as a 1 kHz (1 ms) timer using the core clock.
 *  @return 0 on success, 1 when the reload value is out of range. */
static inline uint32_t SysTick_Config(uint32_t ticks)
{
    if ((ticks - 1UL) > 0x00FFFFFFUL) {
        return 1UL;
    }
    SysTick->LOAD = ticks - 1UL;
    SysTick->VAL  = 0UL;
    NVIC->IP[15] = 0xF0U;                      /* SysTick: lowest priority */
    /* System exceptions are enabled by their own control register; no ISER. */
    SysTick->CTRL = (1UL << 0) | (1UL << 1) | (1UL << 2); /* ENABLE TICKINT CLKSOURCE */
    return 0UL;
}

#endif /* __CORE_CM3_H */
