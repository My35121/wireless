/**
 * @file data_task.c
* @author My
 * @brief 
 * @version 1.0
 * @date 2026-4-10
 * 
 * @copyright Copyright (c) 2026
 * 
 * @note 此文件主要为需要周期性持续运行的程序
 */

#include "data_task.h"

void StartDataProcessTask(void *argument)
{
    /* Infinite loop */
    for(;;)
    {
        // Read ADC data
        if (ADC_DATA_READY_BIT)
        {
            // Process ADC data
            ADC1_Read();
        }
		
        /*定时发送PWM，开启充电模式时持续发送
			调试模式下不持续输出pwm,可在user_config文件中启用
		*/
		#if THRESHOLD_DEBUG == 0
		if(Detect.status == CHARGING)
			Charge_PWM();
		
		else
		Detect_PWM();
		
		#elif THRESHOLD_DEBUG ==1
		/*usart 调试用 adc_data.adc_list_record[0] 原始数据  
						filter.filter_charge_i滤波后数据  
						Detect.base_current基准空载电流*/
		WL_UART_printf("%.3f,%.3f,%.3f,%.3f\n",filter.filter_charge_i,(float)adc_data.adc_list_record[0],Detect.base_current,Detect.status);
		
		#elif THRESHOLD_DEBUG == 2
		
		WL_UART_printf("%.3f,%.3f,%.3f,%.3f\n",filter.filter_charge_i,(float)adc_data.adc_list_record[0],Detect.base_current,Detect.status);
		Detect_PWM();
		
	    #endif
		

		osDelay(1);
    }
        
				
}
