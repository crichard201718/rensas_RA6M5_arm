/*
 * app_pwm.c
 *
 *  Created on: 2023年4月23日
 *      Author: slhuan
 */

#include "app.h"
#include "drv_uart.h"
#include "drv_gpt_pwm.h"
#include "hal_systick.h"
#include <stdio.h>

void BreathingLights(void)
{
    SystickInit();
    UARTDrvInit();
    GptPWMDrvInit();
}

