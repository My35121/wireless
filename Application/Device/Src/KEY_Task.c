/* Includes ------------------------------------------------------------------*/
#include "KEY_Task.h"

#define DEBOUNCE_TIME 60  // 消抖时间
#define KEY_RELEASED   GPIO_PIN_SET
#define KEY_PRESSED    GPIO_PIN_RESET

// 按键引脚定义

#define KEY1_PIN       GPIO_PIN_2
#define KEY_PORT       GPIOA



// 全局计数变量
uint8_t key1_num = 0;
uint8_t led1_cnt = 0;

/* 新增按键状态结构体 */
typedef struct {
  uint8_t last_state;      // 上次按键状态
  uint32_t last_time;      // 上次触发时间
} KeyState;

KeyState key1 = {KEY_RELEASED, 0};

/* Exported functions --------------------------------------------------------*/
void Key_Scan_Task(void)
{
  uint32_t current_time = HAL_GetTick();
  /*按键1扫描*/
  if (HAL_GPIO_ReadPin(KEY_PORT, KEY1_PIN) == KEY_PRESSED)
	{
    if ((key1.last_state == KEY_RELEASED) && 
        ((current_time - key1.last_time) > DEBOUNCE_TIME)) 
    {
      key1_num += 10;
      led1_cnt++;
      key1.last_state = KEY_PRESSED;
      key1.last_time = current_time;
    }
  }
	else
	{
    key1.last_state = KEY_RELEASED;
    }
}
