/** 
 * Filename：MyDMA.c
 * Author: MaiXiangBao
 * Function: DMA Init and stuffs
 */

#include "stm32f10x.h"
#include "Init.h"

uint32_t MyDMA_Size;

/**
 *@brief DMA初始化封装
 *@param DAMy_Channelx y:1~2 x:1~7 for DMA1; 1~5 for DMA2
 *@param BaseAddress 起始地址
 *@param Datasize 字宽，一般用DMA_Peripheral(Memory)Datasize_Byte
 *@param Inc 是否自增，DMA_Peripheral(Memory)Inc_Enable / ~_Disable
 *@param DIR DMA_DIR_PeripheralDST(外设做目的地) DMA_DIR_PeripheralSRC(外设做源)
 *@param Buffersize 传输寄存器的参数 0~65535，即传输次数
 *@param Mode DMA_Mode_Circular / DMA_Mode_Normal
 *@param M2M DMA_M2M_Enable软件触发 / ~Disable硬件触发
 *@param Priority DMA_Priority_Medium就行
 */
void MyDMA_Init(DMA_Channel_TypeDef* DMAy_Channelx,
                uint32_t PeriphBaseAddress, uint32_t PeriphDataSize, uint32_t PeriphInc,
                uint32_t MemoryBaseAddress, uint32_t MemoryDataSize, uint32_t MemoryInc,
                uint32_t DIR, uint32_t Size, uint32_t Mode, uint32_t M2M, uint32_t Priority){

    MyDMA_Size = Size; 

    RCC_AHBPeriphClockCmd(RCC_AHBPeriph_DMA1, ENABLE);

    DMA_InitTypeDef DMA_InitStructure;
    DMA_InitStructure.DMA_BufferSize = Size;            // 缓冲器大小，即传输计数器
    DMA_InitStructure.DMA_DIR = DIR;                   // 传输方向
    DMA_InitStructure.DMA_M2M = M2M;                   // 选择硬件触发还是软件触发
    DMA_InitStructure.DMA_MemoryBaseAddr = MemoryBaseAddress;        // 存储器站点的起始地址
    DMA_InitStructure.DMA_MemoryDataSize = MemoryDataSize;        // 数据宽度
    DMA_InitStructure.DMA_MemoryInc = MemoryInc;             // 是否自增
    DMA_InitStructure.DMA_Mode = Mode;                  // 传输模式，即是否自动重装
    DMA_InitStructure.DMA_PeripheralBaseAddr = PeriphBaseAddress;    // 外设站点的起始地址
    DMA_InitStructure.DMA_PeripheralDataSize = PeriphDataSize;    // 数据宽度
    DMA_InitStructure.DMA_PeripheralInc = PeriphInc;         // 是否自增
    DMA_InitStructure.DMA_Priority = Priority;           // 优先级
    DMA_Init(DMA1_Channel1, &DMA_InitStructure);

    DMA_Cmd(DMAy_Channelx, DISABLE);
    //本来是要使能的，但因为"计数器不为0"和"触发信号"都满足了，所以一旦使能，就会开始运输
    //所以这里我们先不使能
}   

/**
 *@note 判断的标志位有时可能需要手动来改
 */
void MyDMA_Transfer(DMA_Channel_TypeDef* DMAy_Channelx){

    DMA_Cmd(DMAy_Channelx, DISABLE);
    DMA_SetCurrDataCounter(DMAy_Channelx, MyDMA_Size);
    DMA_Cmd(DMAy_Channelx, ENABLE);

    while(DMA_GetFlagStatus(DMA1_FLAG_TC1) == RESET);
    DMA_ClearFlag(DMA1_FLAG_TC1);

}
