#include "common.h"

typedef struct Bits {
    u8 pad_000[0xE8];
    s32 picture;
    u8 pad_0EC[0x88];
    s32 codes[4];
    s32 structure;
    s32 top_first;
    s32 unknown_18C;
    s32 unknown_190;
    s32 unknown_194;
    s32 unknown_198;
} Bits;

s32 func_00104728(Bits *, s32);

#define CTRL (*(volatile u32 *)0x10002010)

s32 func_00106690(Bits *arg0)
{
    arg0->codes[0] = func_00104728(arg0, 4);
    arg0->codes[1] = func_00104728(arg0, 4);
    arg0->codes[2] = func_00104728(arg0, 4);
    arg0->codes[3] = func_00104728(arg0, 4);
    {
        u32 value = func_00104728(arg0, 2) << 16;
        CTRL = (CTRL & 0xFFFCFFFF) | value;
    }
    arg0->structure = func_00104728(arg0, 2);
    if (arg0->picture == 0)
        arg0->picture = arg0->structure;
    arg0->top_first = func_00104728(arg0, 1);
    arg0->unknown_18C = func_00104728(arg0, 1);
    arg0->unknown_190 = func_00104728(arg0, 1);
    {
        u32 value = func_00104728(arg0, 1) << 22;
        CTRL = (CTRL & 0xFFBFFFFF) | value;
    }
    {
        u32 value = func_00104728(arg0, 1) << 21;
        CTRL = (CTRL & 0xFFDFFFFF) | value;
    }
    {
        u32 value = func_00104728(arg0, 1) << 20;
        CTRL = (CTRL & 0xFFEFFFFF) | value;
    }
    arg0->unknown_194 = func_00104728(arg0, 1);
    func_00104728(arg0, 1);
    arg0->unknown_198 = func_00104728(arg0, 1);
    if (func_00104728(arg0, 1) != 0) {
        func_00104728(arg0, 1);
        func_00104728(arg0, 3);
        func_00104728(arg0, 1);
        func_00104728(arg0, 7);
        func_00104728(arg0, 8);
    }
    __asm__ volatile(""); /* keeps the last call from becoming a jump */
}
