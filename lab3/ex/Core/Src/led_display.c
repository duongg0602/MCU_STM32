/*
 * led_display.c
 *
 *  Created on: 29 thg 10, 2025
 *      Author: ASUS_PC
 */
#include "global.h"
#include "led_display.h"

int status1 = 1;
int status2 = 2;

int scan_index = 0;

void init_counter(){
	counter_1 = red_time;
	counter_2 = green_time;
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

void LedScanning(int a, int b) {
	HAL_GPIO_WritePin(EN0_GPIO_Port, EN0_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(EN1_GPIO_Port, EN1_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(EN2_GPIO_Port, EN2_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(EN3_GPIO_Port, EN3_Pin, GPIO_PIN_SET);
	switch (scan_index) {
		case 0:
			HAL_GPIO_WritePin(EN0_GPIO_Port, EN0_Pin, GPIO_PIN_RESET);
			display7SEG(a / 10);
			break;
		case 1:
			HAL_GPIO_WritePin(EN1_GPIO_Port, EN1_Pin, GPIO_PIN_RESET);
			display7SEG(a % 10);
			break;
		case 2:
			HAL_GPIO_WritePin(EN2_GPIO_Port, EN2_Pin, GPIO_PIN_RESET);
			display7SEG(b / 10);
			break;
		case 3:
			HAL_GPIO_WritePin(EN3_GPIO_Port, EN3_Pin, GPIO_PIN_RESET);
			display7SEG(b % 10);
			break;
		default:
			break;
	}
}

void normalMode(){
	if(counterForFSM <= 0){
		counter_1--;
		counter_2--;
	}
	switch(status1){
	case RED:
		HAL_GPIO_WritePin(R1_GPIO_Port, R1_Pin, RESET);
		HAL_GPIO_WritePin(Y1_GPIO_Port, Y1_Pin, SET);
		HAL_GPIO_WritePin(G1_GPIO_Port, G1_Pin, SET);
		if(counter_1 <= 0){
			counter_1 = green_time;
			status1 = GREEN;
		}
		break;
	case GREEN:
		HAL_GPIO_WritePin(G1_GPIO_Port, G1_Pin, RESET);
		HAL_GPIO_WritePin(Y1_GPIO_Port, Y1_Pin, SET);
		HAL_GPIO_WritePin(R1_GPIO_Port, R1_Pin, SET);
		if(counter_1 <= 0){
			counter_1 = amber_time;
			status1 = AMBER;
		}
		break;
	case AMBER:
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
		HAL_GPIO_WritePin(R2_GPIO_Port, R2_Pin, RESET);
		HAL_GPIO_WritePin(G2_GPIO_Port, G2_Pin, SET);
		HAL_GPIO_WritePin(Y2_GPIO_Port, Y2_Pin, SET);
		if(counter_2 <= 0){
			counter_2 = green_time;
			status2 = GREEN;
		}
		break;
	case GREEN:
		HAL_GPIO_WritePin(G2_GPIO_Port, G2_Pin, RESET);
		HAL_GPIO_WritePin(R2_GPIO_Port, R2_Pin, SET);
		HAL_GPIO_WritePin(Y2_GPIO_Port, Y2_Pin, SET);
		if(counter_2 <= 0){
			counter_2 = amber_time;
			status2 = AMBER;
		}
		break;
	case AMBER:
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
