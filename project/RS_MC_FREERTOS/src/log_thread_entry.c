#include "log_thread.h"
#include "drv_uart.h"
#include "hal_data.h"
#include <stdio.h>
#include "app.h"
/* log_thread entry function */
/* pvParameters contains TaskHandle_t */
void log_thread_entry(void * pvParameters)
{
    FSP_PARAMETER_NOT_USED(pvParameters);

    /* TODO: add your own code here */
    float a,b,c;
//	float x1 = 1.111, y2 = 2.222, z3 = 3.333;
    UARTDrvInit();
    bool init_flaglog = 0;
//    uint32_t count = 0;
    while(1)
    {
//        printf("\r\nLog: %d\r\n", count++);
		if(init_flaglog == 0)
		{
			init_flaglog = 1;
			circlebuf_init();
//			char message[100]={0};
//				sprintf(message,"Packet OK: x=%.3f, y=%.3f, z=%.3f\r\n",x1,y2,z3);
//                uart7_txdata(message);
		}
//		uart7_txdata("213");
		data_get2(&a,&b,&c);
		Datadistribution();
        vTaskDelay(10);
    }
}
