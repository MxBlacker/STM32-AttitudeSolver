#ifndef __MyDMA
#define __MyDMA

void MyDMA_Init(DMA_Channel_TypeDef* DMAy_Channelx,
                uint32_t PeriphBaseAddress, uint32_t PeriphDataSize, uint32_t PeriphInc,
                uint32_t MemoryBaseAddress, uint32_t MemoryDataSize, uint32_t MemoryInc,
                uint32_t DIR, uint32_t Size, uint32_t Mode, uint32_t M2M, uint32_t Priority);
void MyDMA_Transfer(DMA_Channel_TypeDef* DMAy_Channelx);

#endif
