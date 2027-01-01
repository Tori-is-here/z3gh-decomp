#include "common.h"

typedef struct Work {
    u32 size;
    u32 address;
} Work;

typedef struct Mpeg {
    u8 pad_000[0xEC];
    u32 unknown_0EC;
    u8 pad_0F0[0x738];
    s32 pending;
    s32 command;
    u8 pad_830[0x38];
    void *unknown_868;
} Mpeg;

typedef struct Source {
    u32 address;
    s32 unknown_04;
    s32 unknown_08;
    s32 unknown_0C;
    s32 unknown_10;
} Source;

#define IPU_CMD (*(volatile u32 *)0x10002000)
#define IPU_CTRL (*(volatile s32 *)0x10002010)
#define D_STAT (*(volatile u32 *)0x1000E010)
#define D3_CHCR (*(volatile u32 *)0x1000B000)
#define D3_MADR (*(volatile u32 *)0x1000B010)
#define D3_QWC (*(volatile u32 *)0x1000B020)
#define D4_CHCR (*(volatile u32 *)0x1000B400)
#define D4_MADR (*(volatile u32 *)0x1000B410)
#define D4_QWC (*(volatile u32 *)0x1000B420)

#define START_DMA(madr, qwc, chcr, address, size, mode)                                                      \
    {                                                                                                        \
        s32 enabled = disable_interrupts();                                                                  \
        madr = (address) & 0x0FFFFFFF;                                                                       \
        qwc = (size);                                                                                        \
        chcr = (mode);                                                                                       \
        if (enabled != 0) {                                                                                  \
            enable_interrupts();                                                                             \
        }                                                                                                    \
    }

#define START_DMA_MASKED(madr, qwc, chcr, address, size, mode)                                               \
    {                                                                                                        \
        s32 enabled = disable_interrupts();                                                                  \
        madr = (address);                                                                                    \
        qwc = (size);                                                                                        \
        chcr = (mode);                                                                                       \
        if (enabled != 0) {                                                                                  \
            enable_interrupts();                                                                             \
        }                                                                                                    \
    }

void func_001094E8(void);
void func_00108D08(Mpeg *, u32, s32);
void FlushCache_0010A4E0(s32);
s32 register_dma_queue_handler(s32, void (*)(void), s32, Work *);
s32 enable_dma_event(s32);
s32 disable_interrupts(void);
s32 enable_interrupts(void);
s32 func_00107DE0(void *, s32 *);
s32 DisableDmac(s32);
s32 RemoveDmacHandler(s32, s32);

static inline void wait_ipu(void)
{
    while (IPU_CTRL < 0) {
    }
}

static inline void send_command(Mpeg *mpeg, u32 command)
{
    IPU_CMD = command;
    mpeg->command = command & 0xF0000000;
    if (mpeg->command == 0x20000000 || mpeg->command == 0x30000000 || mpeg->command == 0x40000000) {
        mpeg->pending = 0;
    } else {
        mpeg->pending = 1;
    }
}

static inline void send_small(Mpeg *mpeg, u32 address, s32 blocks)
{
    s32 event[8];
    s32 words = blocks << 6;

    wait_ipu();
    START_DMA(D3_MADR, D3_QWC, D3_CHCR, address, words, 0x100);
    send_command(mpeg, 0x70000000 | blocks);
    event[0] = 4;
    func_00107DE0(mpeg->unknown_868, event);
    while ((D3_CHCR >> 8) & 1) {
    }
    wait_ipu();
}

void func_00108EC8(Mpeg *mpeg, Source *source)
{
    s32 event[8];
    Work work;
    s32 blocks = source->unknown_0C * source->unknown_10;
    s32 small;
    s32 id;

    event[0] = 2;
    func_00107DE0(mpeg->unknown_868, event);
    if (IPU_CTRL & 0x4000) {
        IPU_CTRL = 0x40000000;
    }
    small = blocks < 1024;
    wait_ipu();

    IPU_CMD = 0;
    mpeg->pending = 1;
    mpeg->command = 0;
    wait_ipu();
    FlushCache_0010A4E0(0);
    work.size = blocks * 24;
    work.address = source->address & 0x0FFFFFFF;
    if (work.size > 0xFFFF) {
        id = register_dma_queue_handler(4, func_001094E8, 0, &work);
        D_STAT = 16;
        enable_dma_event(4);
        START_DMA_MASKED(D4_MADR, D4_QWC, D4_CHCR, work.address, 0xFFFF, 0x101);
        work.address = (work.address + 0xFFFF0) & 0x0FFFFFFF;
        work.size -= 0xFFFF;
        if (small) {
            send_small(mpeg, mpeg->unknown_0EC, blocks);
        } else {
            func_00108D08(mpeg, mpeg->unknown_0EC, blocks);
        }
        DisableDmac(4);
        RemoveDmacHandler(4, id);
    } else {
        START_DMA(D4_MADR, D4_QWC, D4_CHCR, source->address, work.size, 0x101);
        work.size = 0;
        if (small) {
            send_small(mpeg, mpeg->unknown_0EC, blocks);
        } else {
            func_00108D08(mpeg, mpeg->unknown_0EC, blocks);
        }
    }
    event[0] = 3;
    func_00107DE0(mpeg->unknown_868, event);
}
