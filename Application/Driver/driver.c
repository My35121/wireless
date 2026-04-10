/**
 * @file driver.c
* @author My
 * @brief 
 * @version 1.0
 * @date 2026-4-10
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#include "driver.h"

/**
 * @brief Initializes all necessary peripherals for the driver module.
 * 
 */
void Driver_Init(void)
{
    // Initialize UART
    USART1_Init();
    USART3_Init();

    // Initialize ADC
    ADC1_Init();
}
