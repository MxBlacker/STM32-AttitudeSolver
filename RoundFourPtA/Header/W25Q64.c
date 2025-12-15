/*
 * Filename：W25Q64.c
 * Author: MaiXiangBao
 * Function: W25Q64 stuffs
 */
 
#include "stm32f10x.h"                  // Device header
#include "MySPI.h"
#include "W25Q64_Ins.h"

void W25Q64_Init(void){
    MySPI_Init();
} 

/**
 *@brief W25Q64-ID获取
 *@param MID 厂商ID
 *@param DID 设备ID
 */
void W25Q64_ReadID(uint8_t* MID, uint16_t* DID){

    MySPI_Start();
    MySPI_SwapByte(W25Q64_JEDEC_ID); // 读ID号的指令

    *MID = MySPI_SwapByte(W25Q64_DUMMY_BYTE);
    *DID = MySPI_SwapByte(W25Q64_DUMMY_BYTE); // 高八位
    *DID <<= 8;
    *DID |= MySPI_SwapByte(W25Q64_DUMMY_BYTE);// 低八位

}

/**
 *@brief W25Q64写使能
 */
void W25Q64_WriteEnable(void){
    MySPI_Start();
    MySPI_SwapByte(W25Q64_WRITE_ENABLE);
    MySPI_Stop();
}

/**
 *@brief W25Q64写使能
 */
void W25Q64_WriteDisable(void){
    MySPI_Start();
    MySPI_SwapByte(W25Q64_WRITE_DISABLE);
    MySPI_Stop();
}

/**
 *@brief 等待BUSY位
 */
void W25Q64_WaitBusy(void){
    
    uint32_t Timeout = 100000;

    MySPI_Start();
    MySPI_SwapByte(W25Q64_READ_STATUS_REGISTER_1);
    while(MySPI_SwapByte(W25Q64_DUMMY_BYTE) & 0x01 == 0x01){
        Timeout--;
        if(Timeout <= 0){
            break;
        }
    }
    MySPI_Stop(); 

}

/**
 *@brief 页编程
 */
void W25Q64_PageProgram(uint32_t Address, uint8_t* DataArray, uint16_t Count){

    W25Q64_WriteEnable();

    MySPI_Start();
    MySPI_SwapByte(W25Q64_PAGE_PROGRAM);
    MySPI_SwapByte(Address >> 16);
    MySPI_SwapByte(Address >> 8);
    MySPI_SwapByte(Address);

    for(int i = 0;i < Count; i++)
        MySPI_SwapByte(DataArray[i]);

    MySPI_Stop(); 

    W25Q64_WaitBusy();

}

/**
 *@brief 扇区删除
 */
void W25Q64_SectorErase(uint32_t Address){

    W25Q64_WriteEnable();

    MySPI_Start();
    MySPI_SwapByte(W25Q64_SECTOR_ERASE_4KB);
    MySPI_SwapByte(Address >> 16);
    MySPI_SwapByte(Address >> 8);
    MySPI_SwapByte(Address);
    
    MySPI_Stop(); 
    
    W25Q64_WaitBusy();

}

/**
 *@brief 读取数据
 */
void W25Q64_ReadData(uint32_t Address, uint8_t* DataArray, uint16_t Count){

    MySPI_Start();
    MySPI_SwapByte(W25Q64_READ_DATA);
    MySPI_SwapByte(Address >> 16);
    MySPI_SwapByte(Address >> 8);
    MySPI_SwapByte(Address);
    
    for(int i = 0;i < Count; i++)
        DataArray[i] = MySPI_SwapByte(W25Q64_DUMMY_BYTE);

    MySPI_Stop(); 
    
}
