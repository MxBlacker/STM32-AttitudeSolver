/*
 * Filename：main.c
 * Author: MaiXiangBao
 * Function: main
 */

#include "stm32f10x.h"                  // Device header
#include "Timer.h"
#include "Menu.h"
#include "OLED.h"
#include "Init.h"
#include "AD.h"
#include "W25Q64.h"
#include "Serial.h"
#include "Delay.h"

int main(void){
	// 以防万一，开一下时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE);
    
    // OLED初始化
    OLED_Init();
    OLED_Clear();

    // 按钮初始化
    GPIOx_Init(GPIOB, GPIO_Mode_IPD, GPIO_Pin_12, GPIO_Speed_50MHz); // 下移
    GPIOx_Init(GPIOB, GPIO_Mode_IPD, GPIO_Pin_15, GPIO_Speed_50MHz); // 确定
    GPIOx_Init(GPIOA, GPIO_Mode_IPD, GPIO_Pin_11, GPIO_Speed_50MHz); // 返回

    // TIM2中断使能
    TIMx_Init(TIM2, 1000, 72, INTERRUPT_MODE, 0);

    // 菜单初始化
    interface_init();
    show_interface();

    // ADC初始化
    AD_Init();

    // W25Q64初始化
    W25Q64_Init();

	// USART初始化
	USART1_Serial_Init();
	Menu_ShowDisconnected();
	
	int HEART_CHECK = 0;
	
	int FIXTHIS = 0;
	
    while(1){		
			
		FIXTHIS++;
		
		Delay_ms(10);
		Serial_Printf("@H%1d$", HEART_CHECK);
		
		if(Serial_GetRxFlag()){
			FIXTHIS = 0;
			Menu_ShowConnected();
			Menu_Update_Euler();
		}else{
			FIXTHIS++;
			if(FIXTHIS > 10){
				Menu_ShowDisconnected();
			}
		}
    }

}
