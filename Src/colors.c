/**
 * @file    colors.c
 * @brief   32-colour palette for the RGB LED.
 */
#include "stm32f10x.h"
#include "colors.h"

/* 32 distinct colours. Index 7 is pure white = 0xFFFFFF. */
const uint32_t color_palette[COLOR_COUNT] = {
    0x000000UL,  /*  0 black / off   */
    0xFF0000UL,  /*  1 red           */
    0x00FF00UL,  /*  2 green         */
    0x0000FFUL,  /*  3 blue          */
    0xFFFF00UL,  /*  4 yellow        */
    0x00FFFFUL,  /*  5 cyan          */
    0xFF00FFUL,  /*  6 magenta       */
    0xFFFFFFUL,  /*  7 white         */
    0xFF8000UL,  /*  8 orange        */
    0xFF0080UL,  /*  9 rose          */
    0x80FF00UL,  /* 10 yellow-green  */
    0x00FF80UL,  /* 11 spring green  */
    0x0080FFUL,  /* 12 sky blue      */
    0x8000FFUL,  /* 13 violet        */
    0xFF4000UL,  /* 14 orange-red    */
    0xFFC000UL,  /* 15 amber         */
    0x40FF00UL,  /* 16 bright green  */
    0x00FF40UL,  /* 17 mint          */
    0x00C0FFUL,  /* 18 light blue    */
    0x0040FFUL,  /* 19 deep blue     */
    0x4000FFUL,  /* 20 indigo        */
    0xC000FFUL,  /* 21 purple        */
    0x808080UL,  /* 22 grey          */
    0x404040UL,  /* 23 dark grey     */
    0xC0C0C0UL,  /* 24 light grey    */
    0xFF8080UL,  /* 25 pink          */
    0x80FF80UL,  /* 26 pale green    */
    0x8080FFUL,  /* 27 pale blue     */
    0xFFFF80UL,  /* 28 pale yellow   */
    0x80FFFFUL,  /* 29 pale cyan     */
    0xFF80FFUL,  /* 30 pale magenta  */
    0x804000UL   /* 31 brown         */
};

/* 功能：把 24 位 RGB 值格式化为 6 位大写十六进制字符串。 */
void Color_FormatHex(uint32_t rgb24, char *buffer)
{
    static const char digits[] = "0123456789ABCDEF";
    uint8_t shift;

    if (buffer == 0) {
        return;
    }
    for (shift = 0U; shift < 6U; shift++) {
        uint32_t nibble = (rgb24 >> (20UL - 4UL * shift)) & 0xFUL;
        buffer[shift] = digits[nibble];
    }
    buffer[6] = '\0';
}

/* 功能：24 位 RGB 转 RGB565。 */
uint16_t Color_ToRGB565(uint32_t rgb24)
{
    uint16_t r = (uint16_t)((rgb24 >> 16) & 0xFFUL);
    uint16_t g = (uint16_t)((rgb24 >> 8) & 0xFFUL);
    uint16_t b = (uint16_t)(rgb24 & 0xFFUL);

    return (uint16_t)(((r >> 3U) << 11U) | ((g >> 2U) << 5U) | (b >> 3U));
}
