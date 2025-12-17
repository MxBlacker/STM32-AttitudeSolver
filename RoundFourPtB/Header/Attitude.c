#include <math.h>
#include "stm32f10x.h"                  // Device header
#include "MPU6050.h"

// 姿态解算结构体
typedef struct {
    float roll;    // X轴旋转角（度）
    float pitch;   // Y轴旋转角（度）
    float yaw;     // Z轴旋转角（度）
} Attitude_t;

// ==================== 根据最大量程修正的常量 ====================
// 你的MPU6050配置：ACCEL_CONFIG=0x18, GYRO_CONFIG=0x18

// 陀螺仪：±2000°/s，灵敏度16.4 LSB/(°/s)
// 计算公式：度/秒 = 原始值 / 灵敏度
#define GYRO_SCALE          (2000.0f / 32768.0f)  // ±2000°/s量程

// 加速度计：±16g，灵敏度2048 LSB/g  
// 计算公式：g值 = 原始值 / 灵敏度
#define ACC_SCALE           (16.0f / 32768.0f)    // ±16g量程

// 其他常量
#define RAD_TO_DEG          57.2957795f  // 180/π
#define DT                  0.01f        // 10ms采样周期（100Hz）
#define ALPHA               0.96f        // 互补滤波系数

// 全局姿态变量
Attitude_t attitude;

// 初始化姿态
void Attitude_Init(void) {
    attitude.roll = 0.0f;
    attitude.pitch = 0.0f;
    attitude.yaw = 0.0f;
}

// 互补滤波姿态解算（已修正最大量程）
void ComplementaryFilter_Update(MPU6050_Data* mpu_data) {
    // 1. 根据最大量程转换原始数据
    float ax = (float)mpu_data->acc_x * ACC_SCALE;   // 单位：g
    float ay = (float)mpu_data->acc_y * ACC_SCALE;
    float az = (float)mpu_data->acc_z * ACC_SCALE;
    
    float gx = (float)mpu_data->gyro_x * GYRO_SCALE; // 单位：度/秒
    float gy = (float)mpu_data->gyro_y * GYRO_SCALE;
    float gz = (float)mpu_data->gyro_z * GYRO_SCALE;
    
    // 2. 从加速度计计算倾斜角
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

// 获取当前欧拉角
void Get_Euler_Angles(float* roll, float* pitch, float* yaw) {
    *roll = attitude.roll + 1;
    *pitch = attitude.pitch - 7;
    *yaw = attitude.yaw;
}
