/*
 * Filename：MySPI.c
 * Author: MaiXiangBao
 * Function: SPI Init and stuffs
 */
 
#include "stm32f10x.h"                  // Device header
#include "Init.h"

#define HIGH 1
#define LOW 0

/**
 *@brief SPI Slave Select 封装一下
 *@note MySPI_Write_SlaveSelect 对应 PA4
 */
void MySPI_W_SS(uint8_t BitValue){
    GPIO_WriteBit(GPIOA, GPIO_Pin_4, (BitAction)BitValue);
}

/**
 *@brief SPI Serial Clock 封装一下
 *@note MySPI_Write_SerialClock 对应 PA5
 */
void MySPI_W_SCK(uint8_t BitValue){
    GPIO_WriteBit(GPIOA, GPIO_Pin_5, (BitAction)BitValue);
}

/**
 *@brief SPI Main Output Slave Input
 *@note MySPI_Write_MainOutputSlaveInput 对应 PA7
 */
void MySPI_W_MOSI(uint8_t BitValue){
    GPIO_WriteBit(GPIOA, GPIO_Pin_7, (BitAction)BitValue);
}

/**
 *@brief SPI Main Input Slave Output
 *@note MySPI_Read_MainInputSlaveOutput 对应 PA6
 */
uint8_t MySPI_R_MISO(void){
    return (uint8_t)GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_6);
}

void MySPI_Init(void){

    GPIOx_Init(GPIOA, GPIO_Mode_Out_PP, GPIO_Pin_4, GPIO_Speed_50MHz); // Chip Select
    GPIOx_Init(GPIOA, GPIO_Mode_Out_PP, GPIO_Pin_5, GPIO_Speed_50MHz); // SCLK
    GPIOx_Init(GPIOA, GPIO_Mode_IPU, GPIO_Pin_6, GPIO_Speed_50MHz); // DO
    GPIOx_Init(GPIOA, GPIO_Mode_Out_PP, GPIO_Pin_7, GPIO_Speed_50MHz); // DI

    MySPI_W_SS(HIGH);
    MySPI_W_SCK(LOW);

}

/**
 *@brief SPI Start
 *@note MySPI_Start
 */
void MySPI_Start(void){ // 起始信号是SlaveSelect的LOW
    MySPI_W_SS(LOW);
}

/**
 *@brief SPI Stop
 *@note MySPI_Stop
 */
void MySPI_Stop(void){ // 起始信号是SlaveSelect的LOW
    MySPI_W_SS(HIGH);
}

/**
 *@brief 交换字节
 *@note ByteSend是要发送的字节，同时也会接收一个字节
 *@param ByteSend 需要发送的字节
 */
uint8_t MySPI_SwapByte(uint8_t ByteSend){

    uint8_t ByteReceive = 0x00;

    for(int i = 0;i < 8;i++){
        MySPI_W_MOSI(ByteSend & (0x80 >> i));
        MySPI_W_SCK(HIGH); // 上升沿，此时从机会输出自己身上的数据

        if(MySPI_R_MISO() == 1)
            ByteReceive |= (0x80 >> i);
          
        MySPI_W_SCK(LOW); // 下降沿，此时从机会读取MOSI上的数据
    }

    return ByteReceive;

}


