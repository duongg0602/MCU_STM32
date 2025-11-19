/*
 * scheduler.c
 *
 *  Created on: 10 thg 11, 2025
 *      Author: ASUS_PC
 */
#include "scheduler.h"

typedef struct {
	void (*pTask)(void);
	uint32_t Delay;
	uint32_t Period;
	uint8_t RunMe;

	uint32_t TaskID;
}sTasks;

sTasks SCH_tasks_G[SCH_MAX_TASKS];
uint8_t current_index_task = 0;

void SCH_Init(void){
	unsigned char index;
	for(index = 0; index < SCH_MAX_TASKS; index++){
		SCH_Delete_Task(index);
	}
}

uint32_t SCH_Add_Task(void (*p_function)(), uint32_t DELAY, uint32_t PERIOD){
	unsigned char index = 0;
	while((SCH_tasks_G[index].pTask != 0) && (index < SCH_MAX_TASKS)){
		index++;
	}
	if(index == SCH_MAX_TASKS){
		return SCH_MAX_TASKS;
	}

	SCH_tasks_G[index].pTask = p_function;
	SCH_tasks_G[index].Delay = DELAY;
	SCH_tasks_G[index].Period = PERIOD;
	SCH_tasks_G[index].RunMe = 0;
	SCH_tasks_G[index].TaskID = index;
	return index;
}


void SCH_Update(void){
	uint8_t index;
	for(index = 0; index < SCH_MAX_TASKS; index++){
		if(SCH_tasks_G[index].pTask){
			if(SCH_tasks_G[index].Delay == 0){
				SCH_tasks_G[index].RunMe += 1;
				if(SCH_tasks_G[index].Period){
					SCH_tasks_G[index].Delay = SCH_tasks_G[index].Period;
				}
			}
			else{
				SCH_tasks_G[index].Delay -= 1;
			}
		}
	}
}

void SCH_Dispatch_Tasks(void){
	unsigned char index;
	for(index = 0; index < SCH_MAX_TASKS; index++){
		if(!(SCH_tasks_G[index].pTask)) continue;
		if(SCH_tasks_G[index].RunMe > 0){
			(*SCH_tasks_G[index].pTask)();
			SCH_tasks_G[index].RunMe --;
		}
		if(SCH_tasks_G[index].Period == 0){
			SCH_Delete_Task(index);
		}
	}
}

uint8_t SCH_Delete_Task(uint32_t TASK_ID){
	 unsigned char return_code = 0;
	 if(SCH_tasks_G[TASK_ID].pTask == 0) {
		 return_code = 1;
	 }
	 else{
		 return_code = 0;
	 }
	 SCH_tasks_G[TASK_ID].pTask = 0;
	 SCH_tasks_G[TASK_ID].Delay = 0;
	 SCH_tasks_G[TASK_ID].Period = 0;
	 SCH_tasks_G[TASK_ID].RunMe = 0;

	 return return_code;
}


