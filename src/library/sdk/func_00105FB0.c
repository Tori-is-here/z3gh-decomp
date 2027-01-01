#include "common.h"

typedef struct Event {
    s32 type;
    s32 words[7];
} Event;

typedef struct Bits {
    u8 pad_000[0xE8];
    s32 picture;
    u8 pad_0EC[0x48];
    s32 width;
    s32 height;
    u8 pad_13C[8];
    s32 rate;
    s32 buffer;
    u8 pad_14C[0x6DC];
    s32 busy;
    s32 command;
    u8 pad_830[0x20];
    s32 load_intra;
    s32 load_other;
    u8 pad_858[0x10];
    void *mpeg;
} Bits;

u32 func_00104728(Bits *, s32);
void func_00109738(void *, const char *);
void func_00106A68(Bits *);
s32 func_00107DE0(void *, Event *);
void func_00106898(Bits *);
void func_00105C98(void *);
s32 disable_interrupts(void);
s32 enable_interrupts(void);

extern u8 D_003A2EC0[];
extern u8 D_003A2F00[];
extern const char D_004145B0[];

#define IPU_CMD (*(volatile u32 *)0x10002000)

static __inline__ void load_table(Bits *bits, void *table, u32 command)
{
    Event event;
    s32 interrupts;

    event.type = 2;
    func_00107DE0(bits->mpeg, &event);
    func_00106A68(bits);
    IPU_CMD = 0;
    func_00106A68(bits);
    {
        s32 interrupts = disable_interrupts();
        *(volatile u32 *)0x1000B410 = (u32)table & 0x0FFFFFFF;
        *(volatile u32 *)0x1000B420 = 4;
        *(volatile u32 *)0x1000B400 = 0x101;
        if (interrupts != 0)
            enable_interrupts();
    }
    IPU_CMD = command;
    bits->command = 0x50000000;
    bits->busy = 1;
    func_00106A68(bits);
    event.type = 3;
    func_00107DE0(bits->mpeg, &event);
}

void func_00105FB0(Bits *arg0)
{
    u32 value;
    arg0->picture = 0;
    value = func_00104728(arg0, 32);
    arg0->width = value >> 20;
    arg0->height = (value >> 8) & 0xFFF;
    if (arg0->height > 0xAF0)
        func_00109738(arg0, D_004145B0);
    value = func_00104728(arg0, 30);
    arg0->rate = value >> 12;
    arg0->buffer = (value >> 1) & 0x3FF;
    arg0->load_intra = func_00104728(arg0, 1);
    if (arg0->load_intra != 0) {
        func_00106A68(arg0);
        IPU_CMD = 0x50000000;
        arg0->command = 0x50000000;
        arg0->busy = 1;
        func_00106A68(arg0);
    } else {
        load_table(arg0, D_003A2EC0, 0x50000000);
    }
    arg0->load_other = func_00104728(arg0, 1);
    if (arg0->load_other != 0) {
        func_00106A68(arg0);
        IPU_CMD = 0x58000000;
        arg0->command = 0x50000000;
        arg0->busy = 1;
        func_00106A68(arg0);
    } else {
        load_table(arg0, D_003A2F00, 0x58000000);
    }
    func_00106898(arg0);
    func_00105C98(arg0->mpeg);
}
