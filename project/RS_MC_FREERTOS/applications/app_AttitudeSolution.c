#include "app.h"
#include "drv_uart.h"
#include "drv_gpt_pwm.h"
#include <stdio.h>
#include <math.h>

// ===== 机械臂真实尺寸参数 =====
#define L1 200.0f
#define L2 160.0f
#define BASE_H 80.0f
#define PI 3.1415926f

// 舵机零位偏移 (根据安装调整)
#define SERVO0_OFFSET 90.0f
#define SERVO1_OFFSET 90.0f
#define SERVO2_OFFSET 90.0f
#define SERVO3_OFFSET 150.0f

int Arm_IK_Pose(float x, float y, float z, float phi,
                float *t0, float *t1, float *t2, float *t3)
{
    float r = sqrtf(x*x + y*y);
    float z1 = z - BASE_H;

    // ---- 余弦定理 ----
    float D = (r*r + z1*z1 - L1*L1 - L2*L2) / (2 * L1 * L2);

    // 防止浮点误差
    if(D > 1.0f)  D = 1.0f;
    if(D < -1.0f) D = -1.0f;

    // 不可达检测
    if(D > 1 || D < -1)
        return -1;

    // ---- 肘关节 ----
    // 肘下解
//    *t2 = atan2f(-sqrtf(1 - D*D), D);
	*t2 = atan2f(sqrtf(1 - D*D), D);
    // ---- 肩关节 ----
    float k1 = L1 + L2 * cosf(*t2);
    float k2 = L2 * sinf(*t2);

    *t1 = atan2f(z1, r) - atan2f(k2, k1);

    // ---- 底座 ----
    *t0 = atan2f(y, x);

    // ---- 末端姿态 ----
    float phi_rad = phi * PI / 180.0f;
    *t3 = phi_rad + (*t1 + *t2);

    // ---- 弧度转角度 ----
    *t0 = *t0 * 180.0f / PI;
    *t1 = *t1 * 180.0f / PI;
    *t2 = *t2 * 180.0f / PI;
    *t3 = *t3 * 180.0f / PI;

    // ---- 舵机零位补偿 ----
//    *t0 += SERVO0_OFFSET;
    *t1 += SERVO1_OFFSET;
////    *t2 += SERVO2_OFFSET;
	*t2 = *t2 - 20;
    *t3 += SERVO3_OFFSET;

    return 0;
}

//// ===== 机械臂真实尺寸参数 =====
//#define L1 200.0f    // 大臂长度
//#define L2 160.0f    // 小臂长度
//#define BASE_H 80.0f // 底座高度
//#define PI 3.1415926f
////直接计算，无其他算法
//int Arm_IK_Pose(float x, float y, float z, float phi,
//                float *t0, float *t1, float *t2, float *t3)
//{
//    float r = sqrtf(x*x + y*y);
//    float z1 = z - BASE_H;

//    float D = (r*r + z1*z1 - L1*L1 - L2*L2) / (2 * L1 * L2);
//    if(D > 1 || D < -1) return -1;

//    *t2 = atan2f(-sqrtf(1 - D*D), D);

//    float k1 = L1 + L2 * cosf(*t2);
//    float k2 = L2 * sinf(*t2);

//    *t1 = atan2f(z1, r) - atan2f(k2, k1);

//    *t0 = atan2f(y, x);

//    float phi_rad = phi * PI / 180.0f;
//    *t3 = phi_rad - (*t1 + *t2);

//    *t0 *= 180/PI;
//    *t1 *= 180/PI;
//    *t2 *= 180/PI;
//    *t3 *= 180/PI;
//	
//    return 0;
//}
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//typedef struct
//{
//    float now;
//    float target;
//    float speed;
//} Joint_t;

//#define AXIS_NUM 5

//Joint_t joint[AXIS_NUM];

//typedef struct
//{
//    float x;
//    float y;
//    float z;
//    float phi;   // 末端俯仰角
//} Pose_t;


//#include <math.h>

//


//int Arm_IK(float x, float y, float z,
//           float *t0, float *t1, float *t2)
//{
//    float r = sqrtf(x*x + y*y);
//    float z1 = z - BASE_H;

//    float D = (r*r + z1*z1 - L1*L1 - L2*L2) / (2.0f * L1 * L2);

//    if(D > 1.0f || D < -1.0f)
//        return -1;   // 目标超出机械臂工作空间

//    // 肘部向下解（稳定，不容易打到自身）
//    *t2 = atan2f(-sqrtf(1 - D*D), D);

//    float k1 = L1 + L2 * cosf(*t2);
//    float k2 = L2 * sinf(*t2);

//    *t1 = atan2f(z1, r) - atan2f(k2, k1);

//    *t0 = atan2f(y, x);

//    // 转角度
//    *t0 *= 180.0f / PI;
//    *t1 *= 180.0f / PI;
//    *t2 *= 180.0f / PI;

//    return 0;
//}


////逆运动学 + 姿态解算模块（核心）
//int Arm_IK_Pose(Pose_t tar, float *theta)
//{
//    float t0,t1,t2,t3;

//    if(Arm_IK(tar.x, tar.y, tar.z, &t0, &t1, &t2) != 0)
//        return -1;

//    t3 = tar.phi - (t1 + t2);

//    theta[0] = t0;
//    theta[1] = t1;
//    theta[2] = t2;
//    theta[3] = t3;

//    return 0;
//}
////轨迹规划模块（让末端走直线）
//void Traj_Line(Pose_t start, Pose_t end, float t, Pose_t *out)
//{
//    out->x = start.x + (end.x - start.x) * t;
//    out->y = start.y + (end.y - start.y) * t;
//    out->z = start.z + (end.z - start.z) * t;
//    out->phi = start.phi + (end.phi - start.phi) * t;
//}

////插补器模块（多舵机同步平滑运动）
//void Joint_Interp(float *now, float *tar, float step, float *out)
//{
//    for(int i=0;i<AXIS_NUM;i++)
//    {
//        float err = tar[i] - now[i];

//        if(fabs(err) < step)
//            out[i] = tar[i];
//        else
//            out[i] = now[i] + step * (err > 0 ? 1 : -1);
//    }
//}

////总控制调度
//void Arm_MoveL(Pose_t target, float speed)
//{
//    Pose_t start = arm_now_pose;
//    int steps = 100;

//    for(int i=0;i<=steps;i++)
//    {
//        Pose_t p;
//        Traj_Line(start, target, (float)i/steps, &p);

//        float theta[5];
//        if(Arm_IK_Pose(p, theta) == 0)
//        {
//            Joint_Interp(joint_now, theta, speed, joint_cmd);
//            Servo_Output(joint_cmd);
//        }

//        delay_ms(10);
//    }
//}


