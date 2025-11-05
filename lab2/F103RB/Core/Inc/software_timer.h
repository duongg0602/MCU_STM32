/*
 * software_timer.h
 *
 *  Created on: Sep 27, 2025
 *      Author: ASUS_PC
 */

#ifndef INC_SOFTWARE_TIMER_H_
#define INC_SOFTWARE_TIMER_H_

extern int timer1_flag;

void setTimer(int index, int value);
void setTimer1(int duration);
int isTimerExpired(int index);

void timerRun();



#endif /* INC_SOFTWARE_TIMER_H_ */
