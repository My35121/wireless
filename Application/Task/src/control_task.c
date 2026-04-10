/**
 * @file control_task.c
 * @author My
 * @brief 
 * @version 1.0
 * @date 2026-4-10
 * 
 * @copyright Copyright (c) 2026
 * 
 * @note contrl.c文件主要是不同状态下指示灯的变化，主要运行逻辑在detect.c中，文件内附有参数说明
 */

#include "control_task.h"
#include "detect.h"


void StartControlTask(void *argument)
{   
	HAL_TIM_Base_Start_IT(&htim3);
    Current_Base_Detect();
    /* Infinite loop */
    for(;;)
    {
        //状态机判断主程序
		Detect_proccess();

		
        if(Detect.Init_Flag)
        {
			//正常进入程序且初始化采集电流成功，绿灯亮
            HAL_GPIO_WritePin(LED_G_GPIO_Port, LED_G_Pin, GPIO_PIN_SET);

            //检测状态机（外显指示灯）
            switch (Detect.status)
            {
            case NOTHING_FOUND:
            {
                Charge_LED_OFF();
                break;
            }
            case ROBOT_FOUND:
            {
                break;
            }
            case RUBBISH_FOUND:
            {
				//绿灯暗
                Charge_LED_OFF();
				HAL_GPIO_WritePin(LED_G_GPIO_Port, LED_G_Pin, GPIO_PIN_RESET);
                break;
            }
            case CHARGING:
            {
				//蓝灯亮
                Charge_LED_ON();
				
                break;
            }
			default:
				Charge_LED_OFF();
            }
        }
        //否则再次采集
        else
            Current_Base_Detect();

        osDelay(1);
    }
}
