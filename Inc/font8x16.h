/**
 * @file    font8x16.h
 * @brief   8x16 monochrome ASCII font used by the UI.
 */

#ifndef FONT8X16_H
#define FONT8X16_H

#include <stdint.h>

#define FONT8X16_WIDTH  8U
#define FONT8X16_HEIGHT 16U
#define FONT8X16_FIRST  0x20U
#define FONT8X16_LAST   0x7EU
#define FONT8X16_CHARS  (FONT8X16_LAST - FONT8X16_FIRST + 1U)

extern const uint8_t font8x16_ascii[FONT8X16_CHARS][FONT8X16_HEIGHT];

#endif /* FONT8X16_H */
