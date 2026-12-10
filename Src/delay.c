/**
 * @file    delay.c
 * @brief   SysTick based blocking delays and millisecond counter.
 */
#include "stm32f10x.h"
#include "delay.h"

static volatile uint32_t s_millis = 0UL;

/* 功能：SysTick 中断服务程序，每 1 ms 累加一次系统时基。 */
void SysTick_Handler(void)
{
    s_millis++;
}

/* 功能：初始化 SysTick 为 1 ms 中断时基。 */
void delay_init(void)
{
    (void)SysTick_Config(SystemCoreClock / 1000UL);
}

/* 功能：返回自启动以来的毫秒数。 */
uint32_t millis(void)
{
    return s_millis;
}

/* 功能：毫秒级阻塞延时。 */
void delay_ms(uint32_t ms)
{
    uint32_t start = s_millis;

    while ((s_millis - start) < ms) {
    }
}

/* 功能：微秒级忙等延时（基于 SystemCoreClock 的指令周期近似）。 */
void delay_us(uint32_t us)
{
    uint32_t cycles = (SystemCoreClock / 1000000UL) * us;

    while (cycles != 0UL) {
        cycles--;
    }
}
