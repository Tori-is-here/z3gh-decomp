#include "common.h"

#define IPU_CMD (*(volatile u32 *)0x10002000)
#define IPU_CTRL (*(volatile s32 *)0x10002010)
#define D3_CHCR (*(volatile u32 *)0x1000B000)
#define D3_MADR (*(volatile u32 *)0x1000B010)
#define D3_QWC (*(volatile u32 *)0x1000B020)
#define D_STAT (*(volatile u32 *)0x1000E010)

typedef struct Work {
    volatile s32 count;
    s32 error;
    s32 size;
    u32 address;
    s32 total;
} Work;

typedef struct Object {
    u8 pad_00[0x868];
    void *unknown_868;
} Object;

extern const char D_00414948[];

void func_001093A0(void);
s32 register_dma_queue_handler(s32, void (*)(void), s32, Work *);
s32 enable_dma_event(s32);
s32 disable_interrupts(void);
s32 enable_interrupts(void);
void func_00107DE0(void *, s32 *);
void func_00109738(Object *, const char *);
s32 DisableDmac(s32);
s32 RemoveDmacHandler(s32, s32);

void func_00108D08(Object *arg0, u32 address, s32 count)
{
    volatile u32 *channel;
    s32 start;
    s32 id;
    s32 command[8];
    Work work;
    s32 total = count / 1023 + 1;
    s32 enabled;

    work.size = count;
    work.address = (address + 0xFFC00) & 0x0FFFFFFF;
    work.error = 0;
    work.count = 0;
    work.total = total;
    while (IPU_CTRL < 0) {
    }
    id = register_dma_queue_handler(3, func_001093A0, 0, &work);
    D_STAT = 8;
    enable_dma_event(3);
    enabled = disable_interrupts();
    D3_MADR = address & 0x0FFFFFFF;
    channel = &D3_CHCR;
    start = 0x100;
    D3_QWC = 0xFFC0;
    do {
        *channel = start;
        if (enabled != 0) {
            enable_interrupts();
        }
    } while (0);
    IPU_CMD = 0x700003FF;
    command[0] = 4;
    func_00107DE0(arg0->unknown_868, command);
    while (work.count < work.total) {
    }
    if (work.error != 0) {
        func_00109738(arg0, D_00414948);
    }
    while (IPU_CTRL < 0) {
    }
    DisableDmac(3);
    RemoveDmacHandler(3, id);
}
