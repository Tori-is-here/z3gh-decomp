#include "common.h"

typedef struct Bits {
    u8 pad_000[0x82C];
    s32 command;
    u8 pad_830[0x38];
    void *decoder;
    u8 pad_86C[0xC];
    s32 stopped;
} Bits;

s32 func_00107E58(void *);
void func_001095D0(void);

s64 func_001045A8(Bits *arg0)
{
    s64 value;
    s32 tries = 0;

    for (value = *(volatile s64 *)0x10002000; value < 0 && !(*(volatile u32 *)0x10002010 & 0x4000);
         value = *(volatile s64 *)0x10002000) {
        u32 state = *(volatile u32 *)0x10002020;
        s32 left = ((state & 0xFF00) >> 1) + ((state & 0x30000) >> 9) - (state & 0x7F);
        if ((arg0->command == 0x20000000 || arg0->command == 0x30000000 || arg0->command == 0x40000000) &&
            (u32)left < 32 && *(volatile u32 *)0x1000B420 == 0) {
            func_00107E58(arg0->decoder);
            tries = 0;
            if (arg0->stopped != 0) {
                func_001095D0();
                break;
            }
        }
        if (tries++ > 500) {
            func_00107E58(arg0->decoder);
            tries = 0;
            if (arg0->stopped != 0) {
                func_001095D0();
                break;
            }
        }
    }
    arg0->command = 0;
    return value;
}
