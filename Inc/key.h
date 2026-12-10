/**
 * @file    key.h
 * @brief   Two push buttons: KEY1 = PA0 (change colour), KEY2 = PC13 (brightness).
 *
 *          Buttons are active HIGH with external pull-downs. EXTI rising-edge
 *          interrupts set pending flags; KEY_GetEvent() debounces and returns
 *          one event per physical press.
 */
#ifndef __KEY_H
#define __KEY_H

#include "stm32f10x.h"

typedef enum {
    KEY_NONE = 0,
    KEY_COLOR,
    KEY_BRIGHTNESS
} KeyEvent;

void     KEY_Init(void);
KeyEvent KEY_GetEvent(void);

#endif /* __KEY_H */
