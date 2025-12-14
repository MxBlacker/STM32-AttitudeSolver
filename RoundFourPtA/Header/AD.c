/*
 * Filename：AD.c
 * Author: MaiXiangBao
 * Function: AD Init and AD stuffs
 */

#include "stm32f10x.h"                  // Device header
#include "Init.h"
#include "MyDMA.h"
#include "OLED.h"

uint16_t AD_Value[3];

/**
 *@brief AD的初始化函数，包含了MyDMA
 */
void AD_Init(void){

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC1, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
    RCC_ADCCLKConfig(RCC_PCLK2_Div6);

    GPIOx_Init(GPIOA, GPIO_Mode_AIN, GPIO_Pin_0, GPIO_Speed_50MHz);
    GPIOx_Init(GPIOA, GPIO_Mode_AIN, GPIO_Pin_1, GPIO_Speed_50MHz);
    GPIOx_Init(GPIOA, GPIO_Mode_AIN, GPIO_Pin_2, GPIO_Speed_50MHz);

    ADC_RegularChannelConfig(ADC1, ADC_Channel_0, 1, ADC_SampleTime_55Cycles5);
    ADC_RegularChannelConfig(ADC1, ADC_Channel_1, 2, ADC_SampleTime_55Cycles5);
    ADC_RegularChannelConfig(ADC1, ADC_Channel_2, 3, ADC_SampleTime_55Cycles5); 

    ADC_InitTypeDef ADC_InitStructure;
    ADC_InitStructure.ADC_ContinuousConvMode = ENABLE;
    ADC_InitStructure.ADC_DataAlign = ADC_DataAlign_Right;
    ADC_InitStructure.ADC_ExternalTrigConv = ADC_ExternalTrigConv_None;
    ADC_InitStructure.ADC_Mode = ADC_Mode_Independent;
    ADC_InitStructure.ADC_NbrOfChannel = 3;
    ADC_InitStructure.ADC_ScanConvMode = ENABLE; 
    ADC_Init(ADC1, &ADC_InitStructure);

    MyDMA_Init(DMA1_Channel1, 
        (uint32_t)&ADC1->DR, DMA_PeripheralDataSize_HalfWord, DMA_PeripheralInc_Disable, 
        (uint32_t)AD_Value, DMA_MemoryDataSize_HalfWord, DMA_MemoryInc_Enable, 
        DMA_DIR_PeripheralSRC, 3, DMA_Mode_Circular, DMA_M2M_Disable, DMA_Priority_Medium); // 硬件触发，循环模式

    ADC_DMACmd(ADC1, ENABLE);
    ADC_Cmd(ADC1, ENABLE);
    
    DMA_Cmd(DMA1_Channel1, ENABLE);

    ADC_ResetCalibration(ADC1);
    while(ADC_GetResetCalibrationStatus(ADC1) == SET);
    ADC_StartCalibration(ADC1);
    while(ADC_GetCalibrationStatus(ADC1) == SET);

    ADC_SoftwareStartConvCmd(ADC1, ENABLE);
}

uint16_t AD_GetValue(int i){
    return AD_Value[i];
}
