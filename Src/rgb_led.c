/**
 * @file    rgb_led.c
 * @brief   RGB LED driver implemented with the STM32F10x SPL.
 *
 *          The LED is common-anode: a LOW level turns a channel on.
 *          In PWM mode 1 with active-high polarity the output is high while
 *          CNT < CCR, so the lit duty cycle is (ARR + 1 - CCR) / (ARR + 1).
 */
#include "stm32f10x.h"
#include "rgb_led.h"

/* 功能：把一个 0..255 的颜色分量和 1..10 的亮度档换算为 PWM 比较值。 */
static uint16_t RGB_LED_ChannelCCR(uint8_t value, uint8_t brightness)
{
    uint32_t duty_permille;

    if (brightness == 0U) {
        brightness = 1U;
    }
    if (brightness > RGB_LEVEL_MAX) {
        brightness = RGB_LEVEL_MAX;
    }

    /* duty = value/255 * level/10, expressed in 0..1000 */
    duty_permille = ((uint32_t)value * RGB_FULL_SCALE * brightness) /
                    (255UL * RGB_LEVEL_MAX);
    if (duty_permille > RGB_FULL_SCALE) {
        duty_permille = RGB_FULL_SCALE;
    }

    /* CCR = full scale - lit duty (active-low LEDs) */
    return (uint16_t)(RGB_FULL_SCALE - duty_permille);
}

/* 功能：初始化 TIM3 三路 PWM 驱动 RGB LED。 */
void RGB_LED_Init(void)
{
    GPIO_InitTypeDef gpio;
    TIM_TimeBaseInitTypeDef tim;
    TIM_OCInitTypeDef oc;

    /* AFIO + GPIOB clocks on APB2, TIM3 clock on APB1 */
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO | RCC_APB2Periph_GPIOB, ENABLE);
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE);

    /* TIM3 partial remap: CH2 -> PB5 (red), CH3 -> PB0 (green), CH4 -> PB1 (blue) */
    GPIO_PinRemapConfig(GPIO_PartialRemap_TIM3, ENABLE);

    gpio.GPIO_Pin   = GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_5;
    gpio.GPIO_Mode  = GPIO_Mode_AF_PP;
    gpio.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOB, &gpio);

    /* Time base: 1 kHz PWM */
    tim.TIM_Prescaler          = 71U;
    tim.TIM_CounterMode        = TIM_CounterMode_Up;
    tim.TIM_Period             = RGB_PWM_PERIOD;
    tim.TIM_ClockDivision      = TIM_CKD_DIV1;
    tim.TIM_RepetitionCounter  = 0U;
    TIM_TimeBaseInit(TIM3, &tim);

    oc.TIM_OCMode       = TIM_OCMode_PWM1;
    oc.TIM_OutputState  = TIM_OutputState_Enable;
    oc.TIM_OutputNState = TIM_OutputState_Disable;
    oc.TIM_Pulse        = RGB_FULL_SCALE;      /* start with LED off */
    oc.TIM_OCPolarity   = TIM_OCPolarity_High;
    oc.TIM_OCNPolarity  = TIM_OCPolarity_High;
    oc.TIM_OCIdleState  = 0U;
    oc.TIM_OCNIdleState = 0U;

    TIM_OC2Init(TIM3, &oc);                    /* red   = PB5 = CH2 */
    TIM_OC3Init(TIM3, &oc);                    /* green = PB0 = CH3 */
    TIM_OC4Init(TIM3, &oc);                    /* blue  = PB1 = CH4 */

    TIM_ARRPreloadConfig(TIM3, ENABLE);
    TIM_Cmd(TIM3, ENABLE);
}

/* 功能：设置 RGB 颜色（0xRRGGBB）和 1..10 档亮度。 */
void RGB_LED_SetColor(uint32_t rgb24, uint8_t brightness)
{
    uint8_t red   = (uint8_t)((rgb24 >> 16) & 0xFFUL);
    uint8_t green = (uint8_t)((rgb24 >> 8) & 0xFFUL);
    uint8_t blue  = (uint8_t)(rgb24 & 0xFFUL);

    TIM_SetCompare2(TIM3, RGB_LED_ChannelCCR(red, brightness));
    TIM_SetCompare3(TIM3, RGB_LED_ChannelCCR(green, brightness));
    TIM_SetCompare4(TIM3, RGB_LED_ChannelCCR(blue, brightness));
}
