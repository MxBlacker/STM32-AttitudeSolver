#ifndef __ATTITUDE_H
#define __ATTITUDE_H

void Attitude_Init(void);
void ComplementaryFilter_Update(MPU6050_Data* mpu_data);
void Get_Euler_Angles(float* roll, float* pitch, float* yaw);

#endif
