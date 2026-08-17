#include "app.h"
#include "drv_uart.h"
#include <stdio.h>
float a_t0;
float a_t1;
float a_t2;
float a_t3;

float b_t0 = 135;
float b_t1 = 60;
float b_t2 = 90;
float b_t3 = 0;

//float c_t0;
//float c_t1;
//float c_t2;
//float c_t3;

//float d_t0;
//float d_t1;
//float d_t2;
//float d_t3;

float phi;
extern float x;
extern float y;
extern float z;
extern uint8_t zhua_flag;

extern uint8_t enable_motor0;
extern uint8_t enable_motor3;

extern uint8_t ik_flag;
void Datadistribution(void)
{
	if(ik_flag == 1)
	{
		ik_flag = 0;
		Arm_IK_Pose(x, y, z, phi, &a_t0, &a_t1, &a_t2, &a_t3);
		b_t0 = (int)(a_t0);
		b_t1 = (int)(a_t1);
		b_t2 = (int)(a_t2);
		b_t3 = (int)(a_t3);
		static char message[100];
//		sprintf(message,"XYZ:%f,%f,%f\r\n",x,y,z);
//		uart7_txdata(message);
		sprintf(message,"JIAODUSHEZHI:%f,%f,%f,%f,%d\r\n",b_t0,b_t1,b_t2,b_t3,zhua_flag);
		uart7_txdata(message);
		enable_motor0 = 1;
		enable_motor3 = 1;
	}
}