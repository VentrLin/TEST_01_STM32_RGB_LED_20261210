/**
 * @file    colors.h
 * @brief   32-colour palette (0xRRGGBB) and helpers for display/UI.
 */
#ifndef __COLORS_H
#define __COLORS_H

#include "stm32f10x.h"

#define COLOR_COUNT  32U

extern const uint32_t color_palette[COLOR_COUNT];

/* Format 0xRRGGBB as a 6-character uppercase hex string (buffer >= 7 bytes). */
void     Color_FormatHex(uint32_t rgb24, char *buffer);
/* Convert 24-bit RGB to the RGB565 format used by the LCD. */
uint16_t Color_ToRGB565(uint32_t rgb24);

#endif /* __COLORS_H */
