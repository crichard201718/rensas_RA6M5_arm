#include "pwm_thread2.h"
#include "drv_gpt_pwm.h"
#include "drv_uart.h"
#include <stdio.h>
#include "app.h"



extern float b_t3;
//¼ÆÊýÖµ£º2000000
/* pwm_thread2 entry function */
/* pvParameters contains TaskHandle_t */
void pwm_thread2_entry(void * pvParameters)
{
    FSP_PARAMETER_NOT_USED(pvParameters);
	GptPWMDrvInit();
	GptPWM2Start();
	bool Init_flag2 = 0;
    /* TODO: add your own code here */
    while(1)
    {
		GptPWM2Start();
		if(Init_flag2 == 0)
		{
			Init_flag2 = 1;
			PWM2_Servo270_SetAngle(135);
		}
//		b_t3 = 150;
		PWM2_Servo270_SetAngle((uint8_t)b_t3);
//		PWM2_Servo270_SetAngle(195);
        vTaskDelay(1000);
    }
}
