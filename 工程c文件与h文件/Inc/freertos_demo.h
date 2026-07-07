#ifndef __FREERTOS_DEMO_H_
#define __FREERTOS_DEMO_H_

#include "main.h"

void freertos_start(void);
void start_task(void * pvParameters);
void task1(void * pvParameters);
void task2(void * pvParameters);
void task3(void * pvParameters);

#endif
