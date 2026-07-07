#include "led.h"

/**
 * @description: ¹Ø±ÕLEDµÆ
 * @param {uint8_t} LED_COLOR
 */
void LED_Turn_On(uint16_t LED_COLOR)
{
	HAL_GPIO_WritePin (LED_RED_GPIO_Port,LED_COLOR,GPIO_PIN_RESET);
}

/**
 * @description: ¿ªÆôLEDµÆ
 * @param {uint8_t} LED_COLOR
 */
void LED_Turn_Off(uint16_t LED_COLOR)
{
	HAL_GPIO_WritePin (LED_RED_GPIO_Port,LED_COLOR,GPIO_PIN_SET);
}

/**
 * @description: ·­×ªLEDµÆ×´Ì¬
 * @param {uint8_t} LED_COLOR
 */
void LED_Toggle(uint16_t LED_COLOR)
{
	HAL_GPIO_TogglePin(LED_RED_GPIO_Port,LED_COLOR);
}
