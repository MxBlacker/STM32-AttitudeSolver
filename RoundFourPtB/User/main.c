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
	
	//TIM2初始化
	TIMx_Init(TIM2, 1000, 72, INTERRUPT_MODE, 0);
	
    while(1){

    }

}
