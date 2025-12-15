#ifndef __MYSPI
#define __MYSPI

void MySPI_Init(void);

void MySPI_Start(void);
void MySPI_Stop(void);

uint8_t MySPI_SwapByte(uint8_t ByteSend);

#endif
