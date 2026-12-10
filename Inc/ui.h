/**
 * @file    ui.h
 * @brief   Touch screen UI: R/G/B colour sliders + brightness slider.
 */
#ifndef __UI_H
#define __UI_H

#include "stm32f10x.h"

void UI_Init(void);
void UI_Task(void);
void UI_OnKeyColor(void);
void UI_OnKeyBrightness(void);

/* Diagnostics visible in the debugger. */
extern volatile uint16_t ui_last_touch_x;
extern volatile uint16_t ui_last_touch_y;
extern volatile uint8_t  ui_touch_events;

#endif /* __UI_H */
