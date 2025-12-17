#include "stm32f10x.h"                  // Device header
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include "Init.h"

#define USART_TX_PIN GPIO_Pin_9
#define USART_RX_PIN GPIO_Pin_10
#define USART_PORT GPIOA

uint8_t Serial_RxData[12];
int Serial_RxFlag = 0;

/* ==============================================================================================
                                        USART1初始化函数
   ============================================================================================== */

/**
 * @brief USART1串口初始化
 * @note 配置波特率9600，8数据位，1停止位，无校验位
 *       使用GPIOA9(TX)和GPIOA10(RX)，启用接收中断
 */
void USART1_Serial_Init(void)
{
    /* ======================================================================
                               Step 1: 时钟使能
       ====================================================================== */
    
    // 使能USART1和GPIOA时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);

    /* ======================================================================
                               Step 2: GPIO配置
       ====================================================================== */
    
    // PA9: USART1_TX - 复用推挽输出
    GPIOx_Init(USART_PORT, GPIO_Mode_AF_PP, USART_TX_PIN, GPIO_Speed_50MHz);
    // PA10: USART1_RX - 上拉输入
    GPIOx_Init(USART_PORT, GPIO_Mode_IPU, USART_RX_PIN, GPIO_Speed_50MHz);

    /* ======================================================================
                               Step 3: USART参数配置
       ====================================================================== */
    
    USART_InitTypeDef USART_InitStructure;
    USART_InitStructure.USART_BaudRate = 9600;                                      // 波特率
    USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None; // 无硬件流控
    USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;                 // 收发模式
    USART_InitStructure.USART_Parity = USART_Parity_No;                             // 无校验位
    USART_InitStructure.USART_StopBits = USART_StopBits_1;                          // 1停止位
    USART_InitStructure.USART_WordLength = USART_WordLength_8b;                     // 8数据位
    
    USART_Init(USART1, &USART_InitStructure);

    /* ======================================================================
                               Step 4: 中断配置
       ====================================================================== */
    
    // 使能接收缓冲区非空中断
    USART_ITConfig(USART1, USART_IT_RXNE, ENABLE);
    
    // 配置NVIC中断
    AutoInitNVIC(NVIC_PriorityGroup_2, USART1_IRQn, 1, 0);
    
    /* ======================================================================
                               Step 5: 使能USART
       ====================================================================== */
    
    USART_Cmd(USART1, ENABLE);
}

/* ==============================================================================================
                                        数据发送函数
   ============================================================================================== */

/**
 * @brief 发送单个字节
 * @param Byte 要发送的字节数据
 */
void Serial_SendByte(uint8_t Byte)
{
    USART_SendData(USART1, Byte);
    // 等待发送完成
    while (USART_GetFlagStatus(USART1, USART_FLAG_TXE) == RESET);
}

/**
 * @brief 发送字节数组
 * @param Array 要发送的数组指针
 * @param Length 数组长度
 */
void Serial_SendArray(uint8_t *Array, uint16_t Length)
{
    for (int index = 0; index < Length; index++) {
        Serial_SendByte(Array[index]);
    }
}

/**
 * @brief 发送字符串
 * @param String 要发送的字符串指针(以'\0'结尾)
 */
void Serial_SendString(char *String)
{
    for (int index = 0; String[index] != '\0'; index++) {
        Serial_SendByte(String[index]);
    }
}

/**
 * @brief 格式化输出函数(类似printf)
 * @param format 格式化字符串
 * @param ... 可变参数列表
 * 
 * @example 
 * Serial_Printf("Speed: %d, Angle: %d\r\n", speed, angle);
 */
void Serial_Printf(char *format, ...)
{
    char Temp_String[100];   // 临时格式化缓冲区
    
    // 处理可变参数
    va_list arg;
    va_start(arg, format);
    vsprintf(Temp_String, format, arg);
    va_end(arg);
    
    // 发送格式化后的字符串
    Serial_SendString(Temp_String);
}

/* ==============================================================================================
                                        数据接收函数
   ============================================================================================== */

/**
 * @brief 获取串口接收标志
 * @return 1: 收到新数据, 0: 无新数据
 * @note 读取后自动清除标志位，保证数据不重复处理
 */
uint8_t Serial_GetRxFlag(void)
{
    if (Serial_RxFlag == 1){
        Serial_RxFlag = 0;   // 读取后清除标志
        return 1;
    }
    return 0;
}

/* ==============================================================================================
                                        中断服务函数
   ============================================================================================== */

int heartbeat_received;
char heartbeat_check;

void USART1_IRQHandler(void) 
{
    static uint8_t Rx_State = 0;    // 接收状态机状态
    static uint8_t index = 0;       // 数据缓冲区索引
    // 检查接收中断标志
    if (USART_GetITStatus(USART1, USART_IT_RXNE) == SET) {
		////////////////////////////////////////////////////////
        uint8_t RxData = USART_ReceiveData(USART1);
		
		if(Rx_State == 0){
			if(RxData == '@'){ // 等待包头
				Rx_State = 1;
				index = 0;
			}
		}else if(Rx_State == 1){
			if(RxData == '$'){ // 等待包尾
				Rx_State = 0;
				if(Serial_RxData[0] == 'H'){
					heartbeat_received = 1;
					heartbeat_check = Serial_RxData[1];
				}
			}else if(index < sizeof(Serial_RxData) - 1) { // 防止数组越界
				Serial_RxData[index] = RxData;
				index++;
            } else {
				Rx_State = 0;
			}
		}
		
        /////////////////////////////////////////////////////////
        USART_ClearITPendingBit(USART1, USART_IT_RXNE);
    }
}

