/*
 * timer.c
 *
 *  Created on: Oct 26, 2025
 *      Author: ASUS_PC
 */
#include "timer.h"

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim){
	if(htim -> Instance == TIM2){
		SCH_Update();
	}

}


