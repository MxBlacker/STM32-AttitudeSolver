#include "stm32f10x.h"                  // Device header
#include "MPU6050.h"
#include <math.h>

// 姿态解算结构体
typedef struct{
    float roll;
    float pitch;
    float yaw;
} Attitude_t;

// 常量定义
#define GYRO_SCALE      131.0f    // ±250dps灵敏度
#define ACC_SCALE       16384.0f  // ±2g灵敏度
#define RAD_TO_DEG      57.29578f // 弧度转角度
#define DT              0.01f     // 10ms采样周期
#define ALPHA           0.96f     // 互补滤波系数

// 全局姿态变量
Attitude_t attitude;

// 初始化姿态
void Attitude_Init(void) {
    attitude.roll = 0.0f;
    attitude.pitch = 0.0f;
    attitude.yaw = 0.0f;
}

// 互补滤波姿态解算
void ComplementaryFilter_Update(MPU6050_Data* mpu_data) {
    float ax, ay, az;  // 加速度计值 (g)
    float gx, gy, gz;  // 陀螺仪值 (度/秒)
    
    // 1. 原始数据归一化
    ax = (float)mpu_data->acc_x / ACC_SCALE;
    ay = (float)mpu_data->acc_y / ACC_SCALE;
    az = (float)mpu_data->acc_z / ACC_SCALE;
    
    gx = (float)mpu_data->gyro_x / GYRO_SCALE;
    gy = (float)mpu_data->gyro_y / GYRO_SCALE;
    gz = (float)mpu_data->gyro_z / GYRO_SCALE;
    
    // 2. 从加速度计计算倾斜角（排除yaw）
    // 加速度计roll角（绕X轴）
    float acc_roll = atan2f(ay, sqrtf(ax*ax + az*az + 0.0001f)) * RAD_TO_DEG;
    
    // 加速度计pitch角（绕Y轴）
    float acc_pitch = atan2f(-ax, sqrtf(ay*ay + az*az + 0.0001f)) * RAD_TO_DEG;
    
    // 3. 互补滤波融合
    // roll角融合：ALPHA部分来自陀螺仪积分，(1-ALPHA)部分来自加速度计
    attitude.roll = ALPHA * (attitude.roll + gx * DT) + (1.0f - ALPHA) * acc_roll;
    
    // pitch角融合
    attitude.pitch = ALPHA * (attitude.pitch + gy * DT) + (1.0f - ALPHA) * acc_pitch;
    
    // 4. yaw角只能通过陀螺仪积分（加速度计无法测量）
    attitude.yaw += gz * DT;
    
    // 5. 角度归一化到-180°~180°
    if(attitude.roll > 180.0f) attitude.roll -= 360.0f;
    if(attitude.roll < -180.0f) attitude.roll += 360.0f;
    
    if(attitude.pitch > 180.0f) attitude.pitch -= 360.0f;
    if(attitude.pitch < -180.0f) attitude.pitch += 360.0f;
    
    if(attitude.yaw > 180.0f) attitude.yaw -= 360.0f;
    if(attitude.yaw < -180.0f) attitude.yaw += 360.0f;
}

// 获取当前欧拉角（用于OLED显示）
void Get_Euler_Angles(float* roll, float* pitch, float* yaw) {
    *roll = attitude.roll;
    *pitch = attitude.pitch;
    *yaw = attitude.yaw;
}
