/**
 * @file    system_stm32f10x.c
 * @brief   System clock variable and CMSIS-style system init.
 */
#include "stm32f10x.h"

uint32_t SystemCoreClock = 8000000UL;   /* reset value: HSI 8 MHz */

/* Called from startup before .data/.bss are initialised: keep it minimal.
 * The application configures the clocks with the SPL RCC API in main(). */
void SystemInit(void)
{
}

/* Recompute SystemCoreClock from the configured clock tree. */
void SystemCoreClockUpdate(void)
{
    uint32_t clk = 0UL;
    uint32_t tmp = RCC->CFGR;
    uint32_t pllmul = 2UL;

    switch ((tmp >> 18) & 0x0FUL) {
        case 0: pllmul = 2UL;  break;
        case 1: pllmul = 3UL;  break;
        case 2: pllmul = 4UL;  break;
        case 3: pllmul = 5UL;  break;
        case 4: pllmul = 6UL;  break;
        case 5: pllmul = 7UL;  break;
        case 6: pllmul = 8UL;  break;
        case 7: pllmul = 9UL;  break;
        case 8: pllmul = 10UL; break;
        default: pllmul = 2UL; break;
    }

    switch ((tmp >> 2) & 0x03UL) {
        case 0: clk = 8000000UL; break;              /* HSI */
        case 1: clk = 8000000UL; break;              /* HSE: 8 MHz crystal */
        case 2: clk = 8000000UL * pllmul; break;     /* PLL */
        default: break;
    }

    SystemCoreClock = clk;
}
