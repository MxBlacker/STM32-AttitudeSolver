/*
 * Filename：main.c
 * Author: MaiXiangBao
 * Function: THIS STM32 SERVES AS A SLAVE FOR STM32A
 */

#include "stm32f10x.h"                  // Device header
#include "Timer.h"
#include "OLED.h"
#include "Init.h"
#include "MyI2C.h"
#include "MPU6050.h"
#include "Serial.h"
#include "Attitude.h"
#include "Delay.h"

extern float yaw;
extern float pitch;
extern float roll;
extern int yaw_offset;

int main(void){
	
	//以防万一，开一下时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE);
	
    //OLED初始化
    OLED_Init();
    OLED_Clear();

    //MPU6050初始化
    MPU6050_Init();

	//ATTITUDE初始化
	Attitude_Init();
	
	//USART
	USART1_Serial_Init();
	
	//TIM2
	TIMx_Init(TIM2, 1000, 72, INTERRUPT_MODE, 0);
	
	extern char heartbeat_check;
	extern int heartbeat_received;
	MPU6050_Data Data;
	
    while(1){
		
		MPU6050_GetData(&Data.acc_x, &Data.acc_y, &Data.acc_z, &Data.gyro_x ,&Data.gyro_y, &Data.gyro_z);
		ComplementaryFilter_Update(&Data);
        Get_Euler_Angles(&roll, &pitch, &yaw);
		
		OLED_ShowString(1, 1, "roll:");
		OLED_ShowString(2, 1, "pitch");
		OLED_ShowString(3, 1, "yaw :");	
		OLED_ShowSignedNum(1, 6, (int)(roll /81 *90), 3);
		OLED_ShowSignedNum(2, 6, (int)(pitch/75 *90), 3);
		OLED_ShowSignedNum(3, 6, (int)(yaw  /14 *90) - yaw_offset, 3);
		
		OLED_ShowNum(4,1, heartbeat_received, 1);
		
        if(heartbeat_received) {
            heartbeat_received = 0;
            // 发送当前姿态数据
            Serial_Printf("@%+04d%+04d%+04d$" ,(int)(roll /81 *90), (int)(pitch/75 *90), (int)(yaw  /14 *90) - yaw_offset);
            
			OLED_ShowNum(4,3, 1, 1);
			
        }
        
        // 5. 控制主循环频率
        Delay_ms(10);  // 100Hz
    }

}
