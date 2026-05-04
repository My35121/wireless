/**
 * @file detect.c
 * @author My
 * @brief
 * @version 1.0
 * @date 2026-4-9
 *
 * @copyright Copyright (c) 2026
 *
 * @note 1.以下结构体内为可调节参数，数据直接使用adc读出数据经过平均滤波处理，滤波窗口大小由宏FILTER_SIZE设定
 *		 2. Threshold内为异物/线圈阈值识别基于基准数据的判断上下限，异物为正值，线圈为负，越接近0越敏感，可通过调试模式
 *		  （开启user_config文件中宏后，使用串口+vofa调用data_task中串口发送函数读取数据进行调整
 *       3.PWM_Config为调整pwm检测模式周期参数，单位都为ms start_period = 1 off_period = 100即为以100ms为周期，开启1ms
 */
 
#include "detect.h"

//识别阈值参数
THRESHOLD_t Threshold =
{
    .rubbish_threshold = 3,
    .robot_threshold = -1.2,
    .found_counter = 0,
};

//上车时工作探查PWM，默认100ms开1ms
PWM_Config_t PWM_Config =
{
    .is_start = 0,			//pwm探测开始标志位
    .start_count = 0,		//开始计数
    .off_count = 0,			//关闭计数
	.start_period = 1,		//设定开启周期	/ms
	.off_period = 100,		//总周期		ms
	.exit_charging_time = 500,		//无线充离开后退出计时
};

//硬件调试时PWM输出
PWM_Config_t Test_PWM_Config =
{
    .is_start = 0,			//pwm探测开始标志位
    .start_count = 0,		//开始计数
    .off_count = 0,			//关闭计数
	.start_period = 1,		//设定开启周期	/PWM波个数
	.off_period = 100,		//总周期			/PWM波个数
};

Detect_t Detect = 
{
    .base_current = 0,
    .detect_current = 0,
    .status = NOTHING_FOUND,
    .Init_Flag = false,
};

/*--------------------------------------------------------------------------------*/
void Detect_proccess(void);
void Current_Base_Detect(void);
/*---------------------------------函数实现----------------------------------------*/

/*
 * @brief 初始采集空载电流值
 * @note 只调用一次
 */
void Current_Base_Detect()
{
    if(Detect.Init_Flag)
    {
        return;
    }
	//延时，等待PWM开始
 	osDelay(300);
    double sum = 0;
    for (int i = 0; i < 200; i++)
    {
        Detect_proccess();
        sum += Detect.detect_current;
    }
    Detect.base_current = sum / 200;
    Detect.Init_Flag = true;
}


/*
 * @brief 主程序，根据电流检测判断状态
 */
void Detect_proccess()
{
		if(Detect.detect_current > 
			Detect.base_current + Threshold.rubbish_threshold)
		{
			Detect.status = RUBBISH_FOUND;
		}

		else if(Threshold.found_counter > 500)
		{
			Detect.status = CHARGING;
			Threshold.found_counter = 0;
		}

		else if(Detect.detect_current < 
				Detect.base_current + Threshold.robot_threshold)
		{
			Detect.status = ROBOT_FOUND;
			Threshold.found_counter++;
		}
		else
		{
			Detect.status = NOTHING_FOUND;
		}
	}

//所在主任务不能阻塞，或者放在中断中
void Detect_PWM()
{
    if (PWM_Config.start_count >= PWM_Config.start_period && PWM_Config.is_start == 1 )
    {
        PWM_Config.is_start = 0;
        PWM_Config.start_count = 0;
        Charge_Stop();
    }
    if (PWM_Config.is_start == 1)
    {
        PWM_Config.start_count++;
    }
	
    if (PWM_Config.is_start == 0 && PWM_Config.off_count >= PWM_Config.off_period - PWM_Config.start_period )
    {
        PWM_Config.is_start = 1;
        Charge_Start();
        PWM_Config.off_count = 0;
    }
    if (PWM_Config.is_start == 0)
    {
        PWM_Config.off_count++;
    }
}


/*此函数放置于stm32f1xx_it.c*/
void Test_Detect_PWM()
{
    if (Test_PWM_Config.start_count >= Test_PWM_Config.start_period && Test_PWM_Config.is_start == 1 )
    {
        Test_PWM_Config.is_start = 0;
        Test_PWM_Config.start_count = 0;
        Charge_Stop();
    }
    if (Test_PWM_Config.is_start == 1)
    {
        Test_PWM_Config.start_count++;
    }
	
    if (Test_PWM_Config.is_start == 0 && Test_PWM_Config.off_count >= Test_PWM_Config.off_period - Test_PWM_Config.start_period )
    {
        Test_PWM_Config.is_start = 1;
        Charge_Start();
        Test_PWM_Config.off_count = 0;
    }
    if (Test_PWM_Config.is_start == 0)
    {
        Test_PWM_Config.off_count++;
    }
}

void Charge_PWM()
{
	if(PWM_Config.is_start == 0)
	{
		Charge_Start();
		PWM_Config.is_start = 1; 
	}
	//检测到接收端后延时一段时间
	osDelay(PWM_Config.exit_charging_time);
}
