#ifndef __DETECT_H
#define __DETECT_H

#include "stdbool.h"
#include "stdint.h"
#include "dev_charge.h"
#include "cmsis_os.h"
#include "drv_adc.h"
//状态量
typedef enum
{
    NOTHING_FOUND,
    ROBOT_FOUND,
    RUBBISH_FOUND,
    CHARGING,
	LOWCURRENT,
} Detect_Status;

typedef struct
{
    float rubbish_threshold;    //垃圾检测阈值 正值
    float robot_threshold;     //线圈检测阈值 负值
    uint16_t found_counter;           //检测到的计数器
} THRESHOLD_t;

//设置PWM空闲/工作时的参数
typedef struct
{
    bool is_start;
    uint16_t start_count;
    uint16_t off_count;
	uint16_t start_period;
	uint16_t off_period;
	uint16_t exit_charging_time;
}PWM_Config_t;

    // 状态检测相关
    typedef struct
{
    float base_current;
    float detect_current;
    Detect_Status status;
    bool Init_Flag;
	int charging_time;
	int lowcurrent_time;
} Detect_t;

extern Detect_t Detect;
extern PWM_Config_t PWM_Config;

void Current_Base_Detect(void);
void Detect_proccess(void);
void Detect_PWM(void);
void Charge_PWM(void);
void Test_Detect_PWM(void);
#endif
