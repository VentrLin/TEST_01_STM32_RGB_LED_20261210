/**
 * @file    key.c
 * @brief   EXTI based key driver implemented with the STM32F10x SPL.
 */
#include "stm32f10x.h"
#include "key.h"
#include "delay.h"

static volatile uint8_t  s_key1_pending = 0U;
static volatile uint8_t  s_key2_pending = 0U;
static volatile uint32_t s_key1_time = 0UL;
static volatile uint32_t s_key2_time = 0UL;

/* 功能：KEY1 (PA0 -> EXTI0) 中断服务程序，记录上升沿并做时间间隔去抖。 */
void EXTI0_IRQHandler(void)
{
    uint32_t now;

    if (EXTI_GetITStatus(EXTI_Line0) != RESET) {
        EXTI_ClearITPendingBit(EXTI_Line0);
        now = millis();
        if ((now - s_key1_time) > 120UL) {
            s_key1_time = now;
            s_key1_pending = 1U;
        }
    }
}

/* 功能：KEY2 (PC13 -> EXTI13) 中断服务程序。 */
void EXTI15_10_IRQHandler(void)
{
    uint32_t now;

    if (EXTI_GetITStatus(EXTI_Line13) != RESET) {
        EXTI_ClearITPendingBit(EXTI_Line13);
        now = millis();
        if ((now - s_key2_time) > 120UL) {
            s_key2_time = now;
            s_key2_pending = 1U;
        }
    }
}

/* 功能：初始化 PA0 / PC13 为下拉输入，并使能 EXTI 上升沿中断。 */
void KEY_Init(void)
{
    GPIO_InitTypeDef gpio;
    EXTI_InitTypeDef exti;
    NVIC_InitTypeDef nvic;

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO |
                           RCC_APB2Periph_GPIOA |
                           RCC_APB2Periph_GPIOC, ENABLE);

    /* PA0: KEY1, input with internal pull-down */
    gpio.GPIO_Pin   = GPIO_Pin_0;
    gpio.GPIO_Mode  = GPIO_Mode_IPD;
    gpio.GPIO_Speed = GPIO_Speed_10MHz;
    GPIO_Init(GPIOA, &gpio);

    /* PC13: KEY2, input with internal pull-down */
    gpio.GPIO_Pin   = GPIO_Pin_13;
    GPIO_Init(GPIOC, &gpio);

    GPIO_EXTILineConfig(GPIO_PortSourceGPIOA, GPIO_PinSource0);
    GPIO_EXTILineConfig(GPIO_PortSourceGPIOC, GPIO_PinSource13);

    exti.EXTI_Mode    = EXTI_Mode_Interrupt;
    exti.EXTI_Trigger = EXTI_Trigger_Rising;   /* pressed = high */
    exti.EXTI_LineCmd = ENABLE;

    exti.EXTI_Line = EXTI_Line0;
    EXTI_Init(&exti);
    exti.EXTI_Line = EXTI_Line13;
    EXTI_Init(&exti);

    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);

    nvic.NVIC_IRQChannelPreemptionPriority = 1U;
    nvic.NVIC_IRQChannelSubPriority        = 1U;
    nvic.NVIC_IRQChannelCmd                = ENABLE;

    nvic.NVIC_IRQChannel = EXTI0_IRQn;
    NVIC_Init(&nvic);
    nvic.NVIC_IRQChannel = EXTI15_10_IRQn;
    NVIC_Init(&nvic);
}

/* 功能：等待按键释放，确保一次物理按下只产生一个事件。 */
static void KEY_WaitRelease(GPIO_TypeDef *port, uint16_t pin)
{
    uint32_t start = millis();

    while (GPIO_ReadInputDataBit(port, pin) != 0U) {
        if ((millis() - start) > 1000UL) {
            break;                       /* safety timeout */
        }
        delay_ms(1U);
    }
    delay_ms(10U);                       /* release debounce */
}

/* 功能：取出一次按键事件（带消抖），无事件时返回 KEY_NONE。 */
KeyEvent KEY_GetEvent(void)
{
    KeyEvent event = KEY_NONE;

    if (s_key1_pending != 0U) {
        s_key1_pending = 0U;
        delay_ms(20U);                   /* press debounce */
        KEY_WaitRelease(GPIOA, GPIO_Pin_0);
        EXTI_ClearITPendingBit(EXTI_Line0);
        event = KEY_COLOR;
    } else if (s_key2_pending != 0U) {
        s_key2_pending = 0U;
        delay_ms(20U);
        KEY_WaitRelease(GPIOC, GPIO_Pin_13);
        EXTI_ClearITPendingBit(EXTI_Line13);
        event = KEY_BRIGHTNESS;
    }

    return event;
}
