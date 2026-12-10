/**
 * @file    xpt2046.h
 * @brief   Resistive touch screen controller (bit-banged SPI) on the
 *          Wildfire 3.2" LCD panel.
 *
 *          Pins: CS=PF10, CLK=PG7, MOSI=PF11, MISO=PF6, IRQ=PF9 (active low).
 */
#ifndef __XPT2046_H
#define __XPT2046_H

#include "stm32f10x.h"

/* Returns 1 when a valid calibration was loaded from internal flash. */
uint8_t xpt2046_init(void);

/* Raw 12-bit ADC values. Returns 0 when the panel is not touched. */
uint8_t xpt2046_read_raw(uint16_t *rx, uint16_t *ry);

/* Calibrated screen point. Returns 0 when the panel is not touched. */
uint8_t xpt2046_read_point(uint16_t *x, uint16_t *y);

/* Touch detection without converting (fast check). */
uint8_t xpt2046_is_touched(void);

/* Compute and save a 4-point affine calibration. */
uint8_t xpt2046_set_calibration(const int32_t raw_x[4],
                                const int32_t raw_y[4],
                                const uint16_t screen_x[4],
                                const uint16_t screen_y[4]);
void    xpt2046_erase_calibration(void);

extern volatile uint8_t xpt2046_calibrated;

#endif /* __XPT2046_H */
