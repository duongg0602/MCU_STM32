/*
 * processing.h
 *
 *  Created on: Nov 26, 2025
 *      Author: ASUS_PC
 */
#include "string.h"
#include "main.h"
#include "stdio.h"
#include "timer.h"



#ifndef INC_PROCESSING_H_
#define INC_PROCESSING_H_

#define MAX_BUFFER_SIZE 30
extern uint8_t temp;
extern uint8_t buffer[MAX_BUFFER_SIZE];
extern uint8_t buffer_flag;


void command_parser_fsm();
void uart_communication_fsm();

#endif /* INC_PROCESSING_H_ */

