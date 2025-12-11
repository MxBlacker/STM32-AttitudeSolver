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

int main(void){
	
    //OLED初始化
    OLED_Init();
    OLED_Clear();

    //菜单初始化
    interface_init();
    show_interface();

    //以防万一，开一下时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE);

    while(1){

    }

}
