/*
 * led_display.h
 *
 *  Created on: 29 thg 10, 2025
 *      Author: ASUS_PC
 */

#ifndef INC_LED_DISPLAY_H_
#define INC_LED_DISPLAY_H_
#include "global.h"

void display7SEG();
void normalMode();
void init_counter();
void LedScanning1();
void LedScanning2();
void updateBufferStatus();
void updateMode();
void blinkLed();

#endif /* INC_LED_DISPLAY_H_ */
