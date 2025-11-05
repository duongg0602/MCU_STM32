/*
 * input_reading.h
 *
 *  Created on: Oct 26, 2025
 *      Author: ASUS_PC
 */

#ifndef INC_INPUT_READING_H_
#define INC_INPUT_READING_H_

void initBuffer();
void button_reading(void);
unsigned char is_button_pressed(unsigned char index);
unsigned char is_button_pressed_1s(unsigned char index);

#endif /* INC_INPUT_READING_H_ */
