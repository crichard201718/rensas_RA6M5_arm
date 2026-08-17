#include "pwm_thread4.h"
#include "drv_gpt_pwm.h"
#include "drv_uart.h"
#include <stdio.h>
#include "app.h"

float b_t4 = 0;
extern float b_t2;
//¼ÆÊýÖµ£º62500
/* pwm_thread4 entry function */
/* pvParameters contains TaskHandle_t */
extern uint8_t M0;
extern uint8_t M3;

void pwm_thread4_entry(void * pvParameters)
{
    FSP_PARAMETER_NOT_USED(pvParameters);
	GptPWMDrvInit();
	GptPWM4Start();
	bool Init_flag4 = 0;
    /* TODO: add your own code here */
    while(1)
    {
//		vTaskDelay(10000);
		GptPWM4Start();
//		if(Init_flag4 == 0)
//		{
//			Init_flag4 = 1;
//			PWM4_Servo270_SetAngle(180);
//		}
		if(M0 == 1&&M3 == 1)
		{
			M0 = 0;
			M3 = 0;
//			b_t2 = 90;
			b_t4 = 180;
		}
		PWM4_Servo270_SetAngle((uint16_t)b_t4);
        vTaskDelay(10);
    }
}
