#include "motor_thread.h"
#include "encodermotor.h"
#include "stdio.h"
#include "app.h"
/* motor_thread entry function */
/* pvParameters contains TaskHandle_t */
void motor_thread_entry(void * pvParameters)
{
    FSP_PARAMETER_NOT_USED(pvParameters);
	int dipangflag=0;
	extern motor_t motor_a;
	extern motor_t motor_b;
    /* TODO: add your own code here */
    while(1)
    {
		if(dipangflag==0)
		{
			dipangflag=1;
			MOTOR_Init();
//			motor_set_direction(&motor_b,1);
//			motor_set_pwm(&motor_b,20);
//			motor_set_direction(&motor_a,1);
//			motor_set_pwm(&motor_a,20);
		}
        vTaskDelay(100);
    }
}
