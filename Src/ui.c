/**
 * @file    ui.c
 * @brief   Resistive touch-screen UI with four sliders.
 *
 *          Layout (240x320 portrait):
 *            y  26..74   colour preview
 *            y  84       "COLOR RRGGBB"
 *            y 118       R slider
 *            y 156       G slider
 *            y 194       B slider
 *            y 232       brightness slider
 *            y 276       "LEVEL NN/10"
 *            y 298       last touch coordinates (debug)
 */
#include "stm32f10x.h"
#include "lcd.h"
#include "colors.h"
#include "rgb_led.h"
#include "xpt2046.h"
#include "delay.h"
#include "ui.h"

#define TRACK_X       40U
#define TRACK_W       168U
#define TRACK_H       22U
#define SLIDER_Y_R    118U
#define SLIDER_Y_G    156U
#define SLIDER_Y_B    194U
#define SLIDER_Y_L    232U
#define SLIDER_COUNT  4U

static const uint16_t slider_y[SLIDER_COUNT] = {
    SLIDER_Y_R, SLIDER_Y_G, SLIDER_Y_B, SLIDER_Y_L
};

static const char slider_label[SLIDER_COUNT] = {'R', 'G', 'B', 'L'};

static const uint16_t slider_color[SLIDER_COUNT] = {
    LCD_COLOR_RED, LCD_COLOR_GREEN, LCD_COLOR_BLUE, LCD_COLOR_YELLOW
};

static uint8_t s_r = 255U;
static uint8_t s_g = 255U;
static uint8_t s_b = 255U;
static uint8_t s_brightness = 10U;
static uint8_t s_palette_index = 7U;    /* start at white = FFFFFF */

volatile uint16_t ui_last_touch_x = 0U;
volatile uint16_t ui_last_touch_y = 0U;
volatile uint8_t  ui_touch_events = 0U;

/* 功能：把 0..255 格式化为 3 位十进制字符串。 */
static void UI_Format3(uint16_t v, char *buf)
{
    buf[0] = (char)('0' + (v / 100U));
    buf[1] = (char)('0' + ((v % 100U) / 10U));
    buf[2] = (char)('0' + (v % 10U));
    buf[3] = '\0';
}

/* 功能：把 1..10 格式化为 "NN/10"。 */
static void UI_FormatLevel(uint8_t level, char *buf)
{
    buf[0] = (char)('0' + (level / 10U));
    buf[1] = (char)('0' + (level % 10U));
    buf[2] = '/';
    buf[3] = '1';
    buf[4] = '0';
    buf[5] = '\0';
}

/* 功能：合成当前 24 位 RGB 颜色。 */
static uint32_t UI_Color(void)
{
    return ((uint32_t)s_r << 16) | ((uint32_t)s_g << 8) | (uint32_t)s_b;
}

/* 功能：把当前颜色与亮度写入 RGB LED。 */
static void UI_ApplyLED(void)
{
    RGB_LED_SetColor(UI_Color(), s_brightness);
}

/* 功能：重绘颜色预览块和 HEX 编号。 */
static void UI_RedrawPreview(void)
{
    static const uint8_t color_prefix[] = "COLOR ";

    LCD_FillRect(20U, 26U, 200U, 48U, Color_ToRGB565(UI_Color()));
    LCD_DrawRect(20U, 26U, 200U, 48U, LCD_COLOR_WHITE);

    LCD_DrawText(24U, 84U, (const char *)color_prefix,
                 LCD_COLOR_GREY, LCD_COLOR_BLACK, 2U);
    {
        char hex[7];
        Color_FormatHex(UI_Color(), hex);
        LCD_DrawText(120U, 84U, hex, LCD_COLOR_WHITE, LCD_COLOR_BLACK, 2U);
    }
}

/* 功能：重绘单条滑条（轨道、填充、滑块、当前值）。 */
static void UI_RedrawSlider(uint8_t index)
{
    uint16_t y = slider_y[index];
    uint16_t value;
    uint16_t max;
    uint16_t fill;
    uint16_t knob_x;
    char label[2];
    char num[4];
    uint8_t is_level = (index == 3U) ? 1U : 0U;

    if (is_level != 0U) {
        value = s_brightness;
        max = 10U;
    } else {
        value = (index == 0U) ? s_r : ((index == 1U) ? s_g : s_b);
        max = 255U;
    }

    label[0] = slider_label[index];
    label[1] = '\0';
    LCD_DrawText(16U, (uint16_t)(y + 3U), label,
                 slider_color[index], LCD_COLOR_BLACK, 2U);

    LCD_FillRect(TRACK_X, y, TRACK_W, TRACK_H, 0x2104U);
    LCD_DrawRect(TRACK_X, y, TRACK_W, TRACK_H, LCD_COLOR_GREY);

    fill = (uint16_t)((uint32_t)value * TRACK_W / max);
    if (fill > TRACK_W) {
        fill = TRACK_W;
    }
    if (fill > 0U) {
        LCD_FillRect(TRACK_X, (uint16_t)(y + 3U), fill,
                     (uint16_t)(TRACK_H - 6U), slider_color[index]);
    }

    knob_x = (uint16_t)(TRACK_X + fill);
    if (knob_x > (TRACK_X + TRACK_W - 6U)) {
        knob_x = TRACK_X + TRACK_W - 6U;
    }
    LCD_FillRect(knob_x, y, 6U, TRACK_H, LCD_COLOR_WHITE);

    if (is_level != 0U) {
        char lv[6];
        UI_FormatLevel(s_brightness, lv);
        LCD_DrawText(213U, (uint16_t)(y + 4U), lv,
                     LCD_COLOR_WHITE, LCD_COLOR_BLACK, 1U);
    } else {
        UI_Format3(value, num);
        LCD_DrawText(213U, (uint16_t)(y + 4U), num,
                     LCD_COLOR_WHITE, LCD_COLOR_BLACK, 1U);
    }
}

/* 功能：重绘底部亮度文字和触摸坐标。 */
static void UI_RedrawFooter(void)
{
    char lv[6];
    char tp[16];

    UI_FormatLevel(s_brightness, lv);
    LCD_DrawText(16U, 274U, "LEVEL",
                 LCD_COLOR_YELLOW, LCD_COLOR_BLACK, 2U);
    LCD_DrawText(100U, 274U, lv,
                 LCD_COLOR_WHITE, LCD_COLOR_BLACK, 2U);

    tp[0]  = 'T'; tp[1]  = 'P'; tp[2]  = ':';
    tp[3]  = (char)('0' + ((ui_last_touch_x / 100U) % 10U));
    tp[4]  = (char)('0' + ((ui_last_touch_x / 10U) % 10U));
    tp[5]  = (char)('0' + (ui_last_touch_x % 10U));
    tp[6]  = ',';
    tp[7]  = (char)('0' + ((ui_last_touch_y / 100U) % 10U));
    tp[8]  = (char)('0' + ((ui_last_touch_y / 10U) % 10U));
    tp[9]  = (char)('0' + (ui_last_touch_y % 10U));
    tp[10] = '\0';

    LCD_DrawText(16U, 302U, tp, LCD_COLOR_GREY, LCD_COLOR_BLACK, 1U);
}

/* 功能：完整重绘整个界面。 */
static void UI_RedrawAll(void)
{
    uint8_t i;

    LCD_Clear(LCD_COLOR_BLACK);
    LCD_DrawText(20U, 4U, "RGB TOUCH CONTROL",
                 LCD_COLOR_CYAN, LCD_COLOR_BLACK, 1U);
    LCD_DrawRect(16U, 20U, 208U, 2U, LCD_COLOR_GREY);

    UI_RedrawPreview();
    for (i = 0U; i < SLIDER_COUNT; i++) {
        UI_RedrawSlider(i);
    }
    UI_RedrawFooter();
}

/* 功能：判断触摸点落在哪条滑条上，返回索引 0..3，未命中返回 0xFF。 */
static uint8_t UI_HitSlider(uint16_t x, uint16_t y)
{
    uint8_t i;

    if ((x < TRACK_X) || (x > (TRACK_X + TRACK_W))) {
        return 0xFFU;
    }

    for (i = 0U; i < SLIDER_COUNT; i++) {
        if ((y >= slider_y[i]) && (y < (slider_y[i] + TRACK_H))) {
            return i;
        }
    }
    return 0xFFU;
}

/* 功能：根据滑条索引和触摸横坐标更新对应数值。 */
static uint8_t UI_UpdateFromTouch(uint8_t index, uint16_t x)
{
    uint32_t pos;
    uint8_t changed = 0U;

    if (x < TRACK_X) {
        pos = 0UL;
    } else if (x > (TRACK_X + TRACK_W)) {
        pos = 100UL;
    } else {
        pos = ((uint32_t)(x - TRACK_X) * 100UL) / TRACK_W;
    }

    switch (index) {
        case 0U:
            pos = pos * 255UL / 100UL;
            if ((uint8_t)pos != s_r) { s_r = (uint8_t)pos; changed = 1U; }
            break;
        case 1U:
            pos = pos * 255UL / 100UL;
            if ((uint8_t)pos != s_g) { s_g = (uint8_t)pos; changed = 1U; }
            break;
        case 2U:
            pos = pos * 255UL / 100UL;
            if ((uint8_t)pos != s_b) { s_b = (uint8_t)pos; changed = 1U; }
            break;
        case 3U:
            pos = pos * 10UL / 100UL;
            if (pos == 0UL) { pos = 1UL; }
            if ((uint8_t)pos != s_brightness) {
                s_brightness = (uint8_t)pos;
                changed = 1U;
            }
            break;
        default:
            break;
    }
    return changed;
}

/* 功能：初始化 UI 状态、RGB LED 和显示屏。 */
void UI_Init(void)
{
    uint32_t rgb = color_palette[s_palette_index];

    s_r = (uint8_t)((rgb >> 16) & 0xFFUL);
    s_g = (uint8_t)((rgb >> 8) & 0xFFUL);
    s_b = (uint8_t)(rgb & 0xFFUL);

    UI_ApplyLED();
    UI_RedrawAll();
}

/* 功能：KEY1 按下，从 32 色调色板切换到下一种颜色并同步滑条。 */
void UI_OnKeyColor(void)
{
    uint32_t rgb;

    s_palette_index = (uint8_t)((s_palette_index + 1U) % COLOR_COUNT);
    rgb = color_palette[s_palette_index];
    s_r = (uint8_t)((rgb >> 16) & 0xFFUL);
    s_g = (uint8_t)((rgb >> 8) & 0xFFUL);
    s_b = (uint8_t)(rgb & 0xFFUL);

    UI_ApplyLED();
    UI_RedrawPreview();
    UI_RedrawSlider(0U);
    UI_RedrawSlider(1U);
    UI_RedrawSlider(2U);
}

/* 功能：KEY2 按下，亮度档位循环 1..10。 */
void UI_OnKeyBrightness(void)
{
    s_brightness = (uint8_t)((s_brightness % RGB_LEVEL_MAX) + 1U);

    UI_ApplyLED();
    UI_RedrawSlider(3U);
    UI_RedrawFooter();
}

/* 功能：轮询触摸屏，拖动滑条时实时更新颜色与亮度。 */
void UI_Task(void)
{
    uint16_t x;
    uint16_t y;
    uint8_t index;
    uint8_t changed;

    if (xpt2046_read_point(&x, &y) != 0U) {
        ui_last_touch_x = x;
        ui_last_touch_y = y;

        index = UI_HitSlider(x, y);
        if (index != 0xFFU) {
            changed = UI_UpdateFromTouch(index, x);
            if (changed != 0U) {
                UI_ApplyLED();
                if (index == 3U) {
                    UI_RedrawFooter();
                } else {
                    UI_RedrawPreview();
                }
                UI_RedrawSlider(index);
                ui_touch_events++;
            }
        }
        delay_ms(5U);
    } else {
        delay_ms(10U);
    }
}
