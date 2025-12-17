/*
 * Filename：MyI2C.c
 * Author: MaiXiangBao
 * Function: I2C Basic Transmission
 */
 
#include "stm32f10x.h"                  // Device header
#include "Init.h"
#include "Delay.h"

#define SCL_PORT GPIOB
#define SCL_PIN GPIO_Pin_10
#define SDA_PORT GPIOB
#define SDA_PIN GPIO_Pin_11


/**
 *@brief Write Serial Clock
 */
void MyI2C_W_SCL(uint8_t BitValue){
    GPIO_WriteBit(SCL_PORT, SCL_PIN, (BitAction)BitValue);
    Delay_us(10);
}

void MyI2C_W_SDA(uint8_t BitValue){
    GPIO_WriteBit(SDA_PORT, SDA_PIN, (BitAction)BitValue);
    Delay_us(10);
}

uint8_t MyI2C_R_SDA(void){
    uint8_t BitValue;
    BitValue = GPIO_ReadInputDataBit(SDA_PORT, SDA_PIN);
    Delay_us(10);
    return BitValue;
}

void MyI2C_Init(void){

    GPIOx_Init(SCL_PORT, GPIO_Mode_Out_OD, SCL_PIN, GPIO_Speed_50MHz);
    GPIOx_Init(SDA_PORT, GPIO_Mode_Out_OD, SDA_PIN, GPIO_Speed_50MHz);

}

void MyI2C_Start(void){

    MyI2C_W_SDA(1); // 先释放SDA和SCL
    MyI2C_W_SCL(1);
    MyI2C_W_SDA(0); // 再拉低
    MyI2C_W_SCL(0);

}

void MyI2C_Stop(void){

    MyI2C_W_SDA(0);
    MyI2C_W_SCL(1);
    MyI2C_W_SDA(1);

}

void MyI2C_SendByte(uint8_t Byte){

    for(int i = 0;i < 8;i++){
        MyI2C_W_SDA(Byte & (0x80 >> i));
        MyI2C_W_SCL(1);
        MyI2C_W_SCL(0);
    }

}

uint8_t MyI2C_ReceiveByte(void){

    uint8_t Byte = 0x00;
    MyI2C_W_SDA(1);
    for(int i = 0;i < 8;i++){
        MyI2C_W_SCL(1);
        if(MyI2C_R_SDA() == 1)
            Byte |= (0x80 >> i);
		MyI2C_W_SCL(0);
    }

    return Byte;
    
}

/**
 *@brief 发送应答
 */
void MyI2C_SendAck(uint8_t AckBit){
    MyI2C_W_SDA(AckBit);
    MyI2C_W_SCL(1);
    MyI2C_W_SCL(0);
}

/**
 *@brief 接收应答
 */
uint8_t MyI2C_ReceiveAck(void){

    uint8_t AckBit;
    MyI2C_W_SCL(1);
    MyI2C_W_SCL(0);
    AckBit = MyI2C_R_SDA();
    MyI2C_W_SCL(0);
    return AckBit;
	
}
