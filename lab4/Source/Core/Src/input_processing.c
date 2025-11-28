/*
 * input_processing.c
 *
 *  Created on: Oct 26, 2025
 *      Author: ASUS_PC
 */
#include "main.h"
#include "input_processing.h"


enum ButtonState{BUTTON_RELEASED, BUTTON_PRESSED, BUTTON_PRESSED_MORE_THAN_1_SECOND};

int counterForB1 = 0;
int counterForB2 = 0;
int counterForB3 = 0;

int flagForB1 = 0;
int mode = 1;

enum ButtonState buttonState[3] = {BUTTON_RELEASED};
void fsm_automatic_run(){
	for(int i = 0; i < 3; i++){
		switch(buttonState[i]){
		case BUTTON_RELEASED:
			if(is_button_pressed(i)){
				buttonState[i] = BUTTON_PRESSED;
				if(i == 0){
					mode++;
					dur = 1;
					if(mode > 4){
						mode = 1;
						flagForB1 = 1;
					}
				}
				if(i == 1){
					dur++;
					if(dur > 99){
						dur = 1;
					}
				}
				if(i == 2){
					switch(mode){
					case 2:
						red_time = dur;
						break;
					case 3:
						amber_time = dur;
						break;
					case 4:
						green_time = dur;
						break;
					default:
						break;
					}
				}
			}
			break;
		case BUTTON_PRESSED:
			if(!is_button_pressed(i)){
				buttonState[i] = BUTTON_RELEASED;
				if(i == 0) flagForB1 = 0;
			}
			else if(is_button_pressed_1s(i)){
				buttonState[i] = BUTTON_PRESSED_MORE_THAN_1_SECOND;
				if(i == 0) counterForB1 = 0;
				if(i == 1) counterForB2 = 0;
				if(i == 2) counterForB3 = 0;
			}
			break;
		case BUTTON_PRESSED_MORE_THAN_1_SECOND:
			if(!is_button_pressed(i)){
				buttonState[i] = BUTTON_RELEASED;
				if(i == 0) {
					flagForB1 = 0;
				}
			}
			else{
				switch(i){
				case 0:
					flagForB1 = 1;
					counterForB1--;
					if(counterForB1 <= 0){
						counterForB1 = 50;
						mode++;
						dur = 1;
						if(mode > 4){
							mode = 1;
							flagForB1 = 1;
						}
					}
					break;
				case 1:
					counterForB2--;
					if(counterForB2 <= 0){
						counterForB2 = 50;
						dur++;
						if(dur > 99){
							dur = 1;
						}
					}
					break;
				case 2:
					counterForB3--;
					if(counterForB3 <= 0){
						counterForB3 = 50;
						switch(mode){
						case 2:
							red_time = dur;
							break;
						case 3:
							amber_time = dur;
							break;
						case 4:
							green_time = dur;
							break;
						default:
							break;
						}
					}
					break;
				}
			}
			break;
		}
	}
}



