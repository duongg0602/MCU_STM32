/*
 * timer.c
 *
 *  Created on: Oct 26, 2025
 *      Author: ASUS_PC
 */
#include "timer.h"
#define TIMER_DURATION 		10
#define TIMER_COUNTER 		500

int a = 0;
int b = 0;

int counter = TIMER_COUNTER;
int counterForFSM = 1000;
int counterForScanLed = 25;
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim){
	counterForFSM -= TIMER_DURATION;
	counter -= TIMER_DURATION;
	counterForScanLed--;
	if(counterForScanLed <= 0){
		counterForScanLed = 25;
		LedScanning(counter_1, counter_2);
		scan_index++;
		if(scan_index > 3){
			scan_index = 0;
		}
	}
	if(htim -> Instance == TIM2){
		button_reading();
		fsm_automatic_run();
		switch(mode){
			case 1:
				if(flagForB1 == 0){
					normalMode();
				}
				break;
			case 2:
				HAL_GPIO_WritePin(G1_GPIO_Port, G1_Pin, SET);
				HAL_GPIO_WritePin(G2_GPIO_Port, G2_Pin, SET);
				HAL_GPIO_WritePin(Y1_GPIO_Port, Y1_Pin, SET);
				HAL_GPIO_WritePin(Y2_GPIO_Port, Y2_Pin, SET);
				if(counter <= 0){
					HAL_GPIO_TogglePin(R1_GPIO_Port, R1_Pin);
					HAL_GPIO_TogglePin(R2_GPIO_Port, R2_Pin);
				}
				a = mode;
				b = dur;
				LedScanning(a, b);
				break;
			case 3:
				HAL_GPIO_WritePin(G1_GPIO_Port, G1_Pin, SET);
				HAL_GPIO_WritePin(G2_GPIO_Port, G2_Pin, SET);
				HAL_GPIO_WritePin(R1_GPIO_Port, R1_Pin, SET);
				HAL_GPIO_WritePin(R2_GPIO_Port, R2_Pin, SET);
				if(counter <= 0){
					HAL_GPIO_TogglePin(Y1_GPIO_Port, Y1_Pin);
					HAL_GPIO_TogglePin(Y2_GPIO_Port, Y2_Pin);
				}
				a = mode;
				b = dur;
				LedScanning(a, b);
				break;
			case 4:
				HAL_GPIO_WritePin(R1_GPIO_Port, R1_Pin, SET);
				HAL_GPIO_WritePin(R2_GPIO_Port, R2_Pin, SET);
				HAL_GPIO_WritePin(Y1_GPIO_Port, Y1_Pin, SET);
				HAL_GPIO_WritePin(Y2_GPIO_Port, Y2_Pin, SET);
				if(counter <= 0){
					HAL_GPIO_TogglePin(G1_GPIO_Port, G1_Pin);
					HAL_GPIO_TogglePin(G2_GPIO_Port, G2_Pin);
				}
				a = mode;
				b = dur;
				LedScanning(a, b);
				break;
		}
	}
	if(counter <= 0){
		counter = TIMER_COUNTER;
		HAL_GPIO_TogglePin(RED_LED_GPIO_Port, RED_LED_Pin);
	}
	if(counterForFSM <= 0){
		counterForFSM = 1000;
	}
}


