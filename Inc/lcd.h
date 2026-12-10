/**
 * @file    lcd.h
 * @brief   3.2" 240x320 ILI9341/ST7789V LCD on FSMC bank 1 / NORSRAM4.
 *
 *          Wildfire Domineering V2 wiring:
 *            CS = PG12 (NE4), DC = PE2 (A23), WR = PD5, RD = PD4
 *            RST = PG11, BL = PG6 (active low), D0..D15 on PD/PE
 */
#ifndef __LCD_H
#define __LCD_H

#include "stm32f10x.h"

#define LCD_WIDTH   240U
#define LCD_HEIGHT  320U

#define LCD_COLOR_BLACK  0x0000U
#define LCD_COLOR_WHITE  0xFFFFU
#define LCD_COLOR_RED    0xF800U
#define LCD_COLOR_GREEN  0x07E0U
#define LCD_COLOR_BLUE   0x001FU
#define LCD_COLOR_CYAN   0x07FFU
#define LCD_COLOR_YELLOW 0xFFE0U
#define LCD_COLOR_GREY   0x8410U

extern volatile uint16_t lcd_id;

void     LCD_Init(void);
void     LCD_Backlight(uint8_t on);
void     LCD_Clear(uint16_t color);
void     LCD_FillRect(uint16_t x, uint16_t y, uint16_t width,
                      uint16_t height, uint16_t color);
void     LCD_DrawRect(uint16_t x, uint16_t y, uint16_t width,
                      uint16_t height, uint16_t color);
uint16_t LCD_DrawText(uint16_t x, uint16_t y, const char *text,
                      uint16_t fg, uint16_t bg, uint8_t scale);
uint16_t LCD_TextWidth(const char *text, uint8_t scale);

#endif /* __LCD_H */
