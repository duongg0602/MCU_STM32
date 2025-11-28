/*
 * led_display.c
 *
 *  Created on: 29 thg 10, 2025
 *      Author: ASUS_PC
 */
#include "global.h"
#include "led_display.h"
#include "timer.h"

int status1 = 1;
int status2 = 2;
int a = 0;
int b = 0;
int scan_index = 0;

void init_counter(){
	counter_1 = red_time;
	counter_2 = green_time;
}

void updateBufferStatus(){
	scan_index++;
	if(scan_index > 4){
		scan_index = 1;
	}
	if(mode == 1){
		LedScanning1(counter_1);
		LedScanning2(counter_2);
	}
	else{
		LedScanning1(a);
		LedScanning2(b);
	}
}


void display7SEG(int num){
	switch(num){
	case 0:
		HAL_GPIO_WritePin(GPIOA, SEG1_0_Pin|SEG1_1_Pin|SEG1_2_Pin|SEG1_3_Pin|SEG1_4_Pin|SEG1_5_Pin, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(GPIOA, SEG1_6_Pin, GPIO_PIN_SET);
		break;
	case 1:
		HAL_GPIO_WritePin(GPIOA, SEG1_1_Pin|SEG1_2_Pin, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(GPIOA, SEG1_0_Pin|SEG1_3_Pin|SEG1_4_Pin|SEG1_5_Pin|SEG1_6_Pin, GPIO_PIN_SET);
		break;
	case 2:
		HAL_GPIO_WritePin(GPIOA, SEG1_0_Pin|SEG1_1_Pin|SEG1_3_Pin|SEG1_4_Pin|SEG1_6_Pin, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(GPIOA, SEG1_2_Pin|SEG1_5_Pin, GPIO_PIN_SET);
		break;
	case 3:
		HAL_GPIO_WritePin(GPIOA, SEG1_0_Pin|SEG1_1_Pin|SEG1_2_Pin|SEG1_3_Pin|SEG1_6_Pin, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(GPIOA, SEG1_4_Pin|SEG1_5_Pin, GPIO_PIN_SET);
		break;
	case 4:
		HAL_GPIO_WritePin(GPIOA, SEG1_1_Pin|SEG1_2_Pin|SEG1_5_Pin|SEG1_6_Pin, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(GPIOA, SEG1_0_Pin|SEG1_3_Pin|SEG1_4_Pin, GPIO_PIN_SET);
		break;
	case 5:
		HAL_GPIO_WritePin(GPIOA, SEG1_0_Pin|SEG1_2_Pin|SEG1_3_Pin|SEG1_5_Pin|SEG1_6_Pin, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(GPIOA, SEG1_1_Pin|SEG1_4_Pin, GPIO_PIN_SET);
		break;
	case 6:
		HAL_GPIO_WritePin(GPIOA, SEG1_0_Pin|SEG1_2_Pin|SEG1_3_Pin|SEG1_4_Pin|SEG1_5_Pin|SEG1_6_Pin, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(GPIOA, SEG1_1_Pin, GPIO_PIN_SET);
		break;
	case 7:
		HAL_GPIO_WritePin(GPIOA, SEG1_0_Pin|SEG1_1_Pin|SEG1_2_Pin, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(GPIOA, SEG1_3_Pin|SEG1_4_Pin|SEG1_5_Pin|SEG1_6_Pin, GPIO_PIN_SET);
		break;
	case 8:
		HAL_GPIO_WritePin(GPIOA, SEG1_0_Pin|SEG1_1_Pin|SEG1_2_Pin|SEG1_3_Pin|SEG1_4_Pin|SEG1_5_Pin|SEG1_6_Pin, GPIO_PIN_RESET);
		break;
	case 9:
		HAL_GPIO_WritePin(GPIOA, SEG1_0_Pin|SEG1_1_Pin|SEG1_2_Pin|SEG1_3_Pin|SEG1_5_Pin|SEG1_6_Pin, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(GPIOA, SEG1_4_Pin, GPIO_PIN_SET);
		break;
	default:
		break;
	}
}

void LedScanning1(int a) {
	HAL_GPIO_WritePin(EN0_GPIO_Port, EN0_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(EN1_GPIO_Port, EN1_Pin, GPIO_PIN_SET);
	switch (scan_index) {
		case 1:
			HAL_GPIO_WritePin(EN0_GPIO_Port, EN0_Pin, GPIO_PIN_RESET);
			display7SEG(a / 10);
			break;
		case 2:
			HAL_GPIO_WritePin(EN1_GPIO_Port, EN1_Pin, GPIO_PIN_RESET);
			display7SEG(a % 10);
			break;
		default:
			break;
	}
}
void LedScanning2(int b){
	HAL_GPIO_WritePin(EN2_GPIO_Port, EN2_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(EN3_GPIO_Port, EN3_Pin, GPIO_PIN_SET);
	switch(scan_index){
		case 3:
			HAL_GPIO_WritePin(EN2_GPIO_Port, EN2_Pin, GPIO_PIN_RESET);
			display7SEG(b / 10);
			break;
		case 4:
			HAL_GPIO_WritePin(EN3_GPIO_Port, EN3_Pin, GPIO_PIN_RESET);
			display7SEG(b % 10);
			break;
		default:
			break;
	}
}

void normalMode(){
	switch(status1){
	case RED:
		counter_1--;
		HAL_GPIO_WritePin(R1_GPIO_Port, R1_Pin, RESET);
		HAL_GPIO_WritePin(Y1_GPIO_Port, Y1_Pin, SET);
		HAL_GPIO_WritePin(G1_GPIO_Port, G1_Pin, SET);
		if(counter_1 <= 0){
			counter_1 = green_time;
			status1 = GREEN;
		}
		break;
	case GREEN:
		counter_1--;
		HAL_GPIO_WritePin(G1_GPIO_Port, G1_Pin, RESET);
		HAL_GPIO_WritePin(Y1_GPIO_Port, Y1_Pin, SET);
		HAL_GPIO_WritePin(R1_GPIO_Port, R1_Pin, SET);
		if(counter_1 <= 0){
			counter_1 = amber_time;
			status1 = AMBER;
		}
		break;
	case AMBER:
		counter_1--;
		HAL_GPIO_WritePin(Y1_GPIO_Port, Y1_Pin, RESET);
		HAL_GPIO_WritePin(R1_GPIO_Port, R1_Pin, SET);
		HAL_GPIO_WritePin(G1_GPIO_Port, G1_Pin, SET);
		if(counter_1 <= 0){
			counter_1 = red_time;
			status1 = RED;
		}

		break;
	default:
		break;
	}

	switch(status2){
	case RED:
		counter_2--;
		HAL_GPIO_WritePin(R2_GPIO_Port, R2_Pin, RESET);
		HAL_GPIO_WritePin(G2_GPIO_Port, G2_Pin, SET);
		HAL_GPIO_WritePin(Y2_GPIO_Port, Y2_Pin, SET);
		if(counter_2 <= 0){
			counter_2 = green_time;
			status2 = GREEN;
		}

		break;
	case GREEN:
		counter_2--;
		HAL_GPIO_WritePin(G2_GPIO_Port, G2_Pin, RESET);
		HAL_GPIO_WritePin(R2_GPIO_Port, R2_Pin, SET);
		HAL_GPIO_WritePin(Y2_GPIO_Port, Y2_Pin, SET);
		if(counter_2 <= 0){
			counter_2 = amber_time;
			status2 = AMBER;
		}

		break;
	case AMBER:
		counter_2--;
		HAL_GPIO_WritePin(G2_GPIO_Port, G2_Pin, SET);
		HAL_GPIO_WritePin(R2_GPIO_Port, R2_Pin, SET);
		HAL_GPIO_WritePin(Y2_GPIO_Port, Y2_Pin, RESET);
		if(counter_2 <= 0){
			counter_2 = red_time;
			status2 = RED;
		}

		break;
	default:
		break;
	}
}

void updateMode(){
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
			HAL_GPIO_TogglePin(R1_GPIO_Port, R1_Pin);
			HAL_GPIO_TogglePin(R2_GPIO_Port, R2_Pin);
			a = mode;
			b = dur;
			break;
		case 3:
			HAL_GPIO_WritePin(G1_GPIO_Port, G1_Pin, SET);
			HAL_GPIO_WritePin(G2_GPIO_Port, G2_Pin, SET);
			HAL_GPIO_WritePin(R1_GPIO_Port, R1_Pin, SET);
			HAL_GPIO_WritePin(R2_GPIO_Port, R2_Pin, SET);
			HAL_GPIO_TogglePin(Y1_GPIO_Port, Y1_Pin);
			HAL_GPIO_TogglePin(Y2_GPIO_Port, Y2_Pin);
			a = mode;
			b = dur;
			break;
		case 4:
			HAL_GPIO_WritePin(R1_GPIO_Port, R1_Pin, SET);
			HAL_GPIO_WritePin(R2_GPIO_Port, R2_Pin, SET);
			HAL_GPIO_WritePin(Y1_GPIO_Port, Y1_Pin, SET);
			HAL_GPIO_WritePin(Y2_GPIO_Port, Y2_Pin, SET);
			HAL_GPIO_TogglePin(G1_GPIO_Port, G1_Pin);
			HAL_GPIO_TogglePin(G2_GPIO_Port, G2_Pin);
			a = mode;
			b = dur;
			break;
	}
}

void blinkLed(){
	HAL_GPIO_TogglePin(RED_LED_GPIO_Port, RED_LED_Pin);
}
