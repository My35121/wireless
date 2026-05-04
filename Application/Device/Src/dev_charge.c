#include "dev_charge.h"


void Charge_Start(void)
{
    // 充电开始
    HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_1);    
    HAL_TIMEx_PWMN_Start(&htim1,  TIM_CHANNEL_1);
    HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_2); 
    HAL_TIMEx_PWMN_Start(&htim1,  TIM_CHANNEL_2);
}

void Charge_Stop(void)
{
    // 充电停止
    HAL_TIM_PWM_Stop(&htim1, TIM_CHANNEL_1);    
    HAL_TIMEx_PWMN_Stop(&htim1,  TIM_CHANNEL_1);
    HAL_TIM_PWM_Stop(&htim1, TIM_CHANNEL_2);
    HAL_TIMEx_PWMN_Stop(&htim1,  TIM_CHANNEL_2);
	//风扇停止
	HAL_TIM_PWM_Stop(&htim1, TIM_CHANNEL_4);   
}


int led_count = 0;

void Charge_LED_ON(void)
{
    // 充电指示灯打开
    HAL_GPIO_WritePin(LED_B_GPIO_Port, LED_B_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(LED_W_GPIO_Port, LED_W_Pin, GPIO_PIN_SET);
	
	led_count ++;
}

void Charge_LED_OFF(void)
{
    // 充电指示灯关闭
    HAL_GPIO_WritePin(LED_B_GPIO_Port, LED_B_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(LED_W_GPIO_Port, LED_W_Pin, GPIO_PIN_RESET);
	
	led_count = 0;
}

