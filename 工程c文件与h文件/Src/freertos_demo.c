#include "freertos_demo.h"

/*freertos相关的必备头文件*/
#include "FreeRTOS.h"
#include "task.h"

/*调用其它函数所需头文件*/
#include "led.h"

/*启动任务配置*/
#define START_TASK_STACK 128 //任务栈大小
#define START_TASK_PRIORITY 1 //任务优先级，值越大优先级越大
TaskHandle_t start_task_handle; //任务句柄
void start_task(void * pvParameters); //任务函数声明

/*任务1配置*/
#define TASK1_STACK 128
#define TASK1_PRIORITY 2
TaskHandle_t task1_handle;
void task1(void * pvParameters);
	
/*任务2配置*/
#define TASK2_STACK 128
#define TASK2_PRIORITY 3
TaskHandle_t task2_handle;
void task2(void * pvParameters);
	
/*任务3配置*/
#define TASK3_STACK 128
#define TASK3_PRIORITY 4
TaskHandle_t task3_handle;
void task3(void * pvParameters);
	

void freertos_start(void)
{
	/*1.创建一个启动任务*/
	xTaskCreate( (TaskFunction_t) start_task,
               (char *) start_task,
               (configSTACK_DEPTH_TYPE) START_TASK_STACK,
               (void *)  NULL,
               (UBaseType_t) START_TASK_PRIORITY,
               (TaskHandle_t *) &start_task_handle );
							 
	/*2.启动调度器*/
	vTaskStartScheduler();
}

/**
 * @description: 启动任务，用于创建其它任务
 * @param {void *} pvParameters
 * @return {*}
 */
void start_task(void * pvParameters)
{
	taskENTER_CRITICAL();
	
	xTaskCreate( (TaskFunction_t) task1,
               (char *) task1,
               (configSTACK_DEPTH_TYPE) TASK1_STACK,
               (void *)  NULL,
               (UBaseType_t) TASK1_PRIORITY,
               (TaskHandle_t *) &task1_handle );
	xTaskCreate( (TaskFunction_t) task2,
               (char *) task2,
               (configSTACK_DEPTH_TYPE) TASK2_STACK,
               (void *)  NULL,
               (UBaseType_t) TASK2_PRIORITY,
               (TaskHandle_t *) &task2_handle );
	xTaskCreate( (TaskFunction_t) task3,
               (char *) task3,
               (configSTACK_DEPTH_TYPE) TASK3_STACK,
               (void *)  NULL,
               (UBaseType_t) TASK3_PRIORITY,
               (TaskHandle_t *) &task3_handle );

	vTaskDelete(NULL);
							 
	taskEXIT_CRITICAL();
}

/**
 * @description: 任务1：实现红色LED以500ms的间隔亮灭
 * @param {void *} pvParameters
 * @return {*}
 */
void task1(void * pvParameters)
{
	
	while(1)
	{
		
		LED_Toggle(LED_RED_Pin);
		vTaskDelay(500);
	}
}

/**
 * @description: 任务2：实现绿色LED以500ms的间隔亮灭
 * @param {void *} pvParameters
 * @return {*}
 */
void task2(void * pvParameters)
{
	
	while(1)
	{
		//printf("task2运行...\r\n");
		LED_Toggle(LED_GREEN_Pin);
		vTaskDelay(500);
	}
}

/**
 * @description: 任务3：检测KEY1按键按下后删除任务1
 * @param {void *} pvParameters
 * @return {*}
 */
void task3(void * pvParameters)
{
	
	while(1)
	{
		//printf("task3运行...\r\n");
		if(HAL_GPIO_ReadPin (KEY1_GPIO_Port,KEY1_Pin) == GPIO_PIN_SET)
		{
			HAL_Delay(5);
			if(HAL_GPIO_ReadPin (KEY1_GPIO_Port,KEY1_Pin) == GPIO_PIN_SET)
			{
				if(task1_handle != NULL)
				{
					
					//printf("task1删除...\r\n");
				  vTaskDelete(task1_handle);
				}
				task1_handle = NULL;
			}
		}
		vTaskDelay(500);
	}
}
