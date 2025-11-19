/*
 * global.h
 *
 *  Created on: Oct 26, 2025
 *      Author: ASUS_PC
 */

#ifndef INC_GLOBAL_H_
#define INC_GLOBAL_H_

#include "timer.h"
#include "input_processing.h"
#include "input_reading.h"
#include "main.h"
#include "led_display.h"
#include "scheduler.h"


#define RED 1
#define GREEN 2
#define AMBER 3

extern int counterForFSM;
extern int dur, red_time, green_time, amber_time;
extern int status1;
extern int status2;

extern int mode;

extern int counter_1;
extern int counter_2;

extern int flagForB1;

extern int scan_index;

extern int a;
extern int b;

extern uint8_t current_index_task;
#endif /* INC_GLOBAL_H_ */
