/*
 * processing.c
 *
 *  Created on: Nov 26, 2025
 *      Author: ASUS_PC
 */
#include "processing.h"

extern ADC_HandleTypeDef hadc1;
extern UART_HandleTypeDef huart2;
enum ParserState{
	WAIT_START,
	READ_DATA
};

enum ComState{
	IDLE,
	READ_ADC,
	SEND,
	WAIT_ACK
};

uint8_t temp = 0;
uint8_t buffer[MAX_BUFFER_SIZE];
uint8_t index_buffer = 0;
uint8_t buffer_flag = 0;
uint8_t command_flag = 0;
uint32_t ADC_value = 0;
char str_transmit[30];


enum ParserState parser = WAIT_START;
void command_parser_fsm(){
	switch(parser){
	case WAIT_START:
		if(temp == '!'){
			parser = READ_DATA;
			index_buffer = 0;
		}
		break;
	case READ_DATA:
		if(temp == '#'){
			parser = WAIT_START;
			buffer[index_buffer] = '\0';
			command_flag = 1;
		}
		else if(temp == '!'){
			index_buffer = 0;
			for(int i = 0; i < MAX_BUFFER_SIZE; i++){
				buffer[i] = 0;
			}
		}
		else{
			if(index_buffer < MAX_BUFFER_SIZE - 1){
				buffer[index_buffer++] = temp;
			}
		}
		break;
	}
}


enum ComState status = IDLE;
void uart_communication_fsm(){
	switch(status){
		case IDLE:
			if(command_flag == 1){
				command_flag = 0;
				if(strcmp((char *)buffer, "RST") == 0){
					status = READ_ADC;
				}
			}
			break;
		case READ_ADC:
			ADC_value = HAL_ADC_GetValue(&hadc1);
			status = SEND;
			break;
		case SEND:
			sprintf(str_transmit, "!ADC=%d#\n", (int)ADC_value);
			HAL_UART_Transmit(&huart2, (uint8_t *)str_transmit, strlen(str_transmit), 1000);
			setTimer2(300);
			status = WAIT_ACK;
			break;
		case WAIT_ACK:
			if(command_flag == 1){
				command_flag = 0;
				if(strcmp((char *)buffer, "OK") == 0){
					status = IDLE;
				}
			}
			if(timer2_flag == 1){
				status = SEND;
			}
			break;
		default:
			break;
	}
}
