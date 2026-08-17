#include "pwm_thread1.h"
#include "drv_gpt_pwm.h"
#include "drv_uart.h"
#include <stdio.h>
#include "app.h"
/* pwm_thread1 entry function */
/* pvParameters contains TaskHandle_t */
//¼ÆÊýÖµ£º2000000
extern float b_t0;
void pwm_thread1_entry(void * pvParameters)
{
    FSP_PARAMETER_NOT_USED(pvParameters);
	GptPWMDrvInit();
	GptPWM1Start();
	bool Init_flag1 = 0;
    /* TODO: add your own code here */
    while(1)
    {
		GptPWM1Start();
		if(Init_flag1 == 0)
		{
			Init_flag1 = 1;
			PWM1_Servo270_SetAngle(135);
			GptPWM1Start();
		}
//		PWM1_Servo270_SetAngle(135);
//		b_t0 = 135;
		PWM1_Servo270_SetAngle((uint8_t)b_t0);
        vTaskDelay(10);
    }
}
