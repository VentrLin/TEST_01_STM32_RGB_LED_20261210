/**
 ******************************************************************************
 * @file    main.c
 * @brief   RGB LED touch-slider demo for Wildfire Domineering V2.
 *
 *          Touch screen (XPT2046, FSMC LCD 240x320):
 *            R / G / B sliders -> set each colour channel 0..255
 *            L slider          -> set brightness 1..10
 *          Push buttons (kept as a shortcut):
 *            KEY1 (PA0)  -> next of 32 palette colours
 *            KEY2 (PC13) -> next brightness level
 *
 *          RGB LED: PB5=TIM3_CH2=red, PB0=CH3=green, PB1=CH4=blue.
 ******************************************************************************
 */
#include "stm32f10x.h"
#include "bsp.h"
#include "delay.h"
#include "rgb_led.h"
#include "key.h"
#include "lcd.h"
#include "xpt2046.h"
#include "ui.h"

/* 功能：程序入口，初始化外设、触摸屏和 UI，循环处理按键与触摸。 */
int main(void)
{
    KeyEvent event;

    RCC_Configuration();
    delay_init();

    RGB_LED_Init();
    KEY_Init();
    LCD_Init();

    /* Calibration coefficients are loaded from flash at 0x0807F800. */
    (void)xpt2046_init();

    UI_Init();

    for (;;) {
        event = KEY_GetEvent();

        if (event == KEY_COLOR) {
            UI_OnKeyColor();
        } else if (event == KEY_BRIGHTNESS) {
            UI_OnKeyBrightness();
        }

        UI_Task();
    }
}
