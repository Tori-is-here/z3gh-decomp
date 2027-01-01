#include "common.h"

typedef struct Dma {
    void *data;
    void *addr;
    u32 size;
    u32 mode;
} Dma;

typedef struct Packet {
    u32 packet_size : 8;
    u32 data_size : 24;
    void *data;
    u32 id;
    u32 option;
    s32 size;
    s32 flag;
    char text[80];
} Packet __attribute__((aligned(16)));

extern Packet D_0042CCC0;

void func_001164A8(s32, s32);
void func_0010A530(void);
u32 sceSifGetReg(u32);
void func_0010A660(u32, u32);
void sceSifWriteBackDCache(void *, s32);
u32 sceSifSetDma(Dma *, s32);

s32 func_001137C0(const char *arg0, s32 arg1)
{
    Dma dma;
    s32 i;
    void *addr;

    func_001164A8(0, 0);
    func_001164A8(1, 0);
    func_0010A530();
    addr = (void *)sceSifGetReg(0x80000000);
    D_0042CCC0.flag = arg1;
    for (i = 0; arg0[i] != 0; i++)
        D_0042CCC0.text[i] = arg0[i];
    D_0042CCC0.size = i;
    D_0042CCC0.data = 0;
    D_0042CCC0.data_size = 0;
    D_0042CCC0.packet_size = 0x68;
    D_0042CCC0.id = 0x80000003;
    dma.data = &D_0042CCC0;
    dma.addr = addr;
    dma.size = 0x68;
    dma.mode = 0x44;
    sceSifWriteBackDCache(&D_0042CCC0, 0x68);
    func_0010A660(4, 0x40000);
    if (sceSifSetDma(&dma, 1) != 0) {
        func_0010A660(4, 0x10000);
        func_0010A660(4, 0x20000);
        func_0010A660(0x80000002, 0);
        func_0010A660(0x80000000, 0);
        return 1;
    }
    return 0;
}
