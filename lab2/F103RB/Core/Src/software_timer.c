/*
 * software_timer.c
 *
 *  Created on: Sep 27, 2025
 *      Author: ASUS_PC
 */
#include "software_timer.h"
#define MAX_COUNTER 10


int timer_counter[MAX_COUNTER];
int timer_flag[MAX_COUNTER];

int timer1_counter = 0;
int timer1_flag = 0;

void setTimer(int index, int value){
	timer_counter[index] = value / 10;
	timer_flag[index] = 0;
}

void setTimer1(int duration){
	timer1_counter = duration;
	timer1_flag = 0;
}
int isTimerExpired(int index){
	if(timer_flag[index] == 1){
		timer_flag[index] = 0;
		return 1;
	}
	return 0;
}

void timerRun(){
	if(timer1_counter > 0){
		timer1_counter--;
		if(timer1_counter <= 0){
			timer1_flag = 1;
		}
	}
}

