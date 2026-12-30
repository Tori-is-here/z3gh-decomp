#include "m2c_prelude.h"

s32 func_0031F620(s32, s32, void *, s32);
void func_0028DFB0(s32);
extern s32 func_00294200[];
extern s32 D_00422F10[];
extern s32 D_004283EC;
extern s32 D_004283F8;
extern void (*D_00428444)();
typedef struct { s32 v; s32 pad[15]; } E64;
extern E64 D_00586588[];
extern void func_00292410();
extern void func_002928C0();

typedef struct { u8 pad[0x10]; s32 size; u16 flags; u8 pad2[0x2A]; } Item;

void func_0028E100(u8 *arg0, Item *arg1, s32 arg2)
{
    s32 i;
    s32 n = 0x6B;
    for (i = 0; i < arg2; i++, arg1++) {
        n -= ((u32)(arg1->size + 0x3FF)) >> 10;
        if (arg1->flags & 0x20) {
            n -= 1;
        }
    }

    if (D_00586588[D_004283EC].v >= n) {
        if (func_0031F620(D_004283EC, 0, D_00422F10, n) != 0) {
            func_0028DFB0(0x13);
            *((s32 **)(arg0 + 0x1C)) = (func_00294200 == 0) ? (0) : (func_00294200);
            D_004283F8 = 3;
            D_00428444 = func_002928C0;
        } else {
            func_0028DFB0(0x11);
            *((s32 **)(arg0 + 0x1C)) = (func_00294200 == 0) ? (0) : (func_00294200);
            D_00428444 = func_00292410;
        }
    } else {
        func_0028DFB0(0xF);
        *((s32 **)(arg0 + 0x1C)) = (func_00294200 == 0) ? (0) : (func_00294200);
        D_00428444 = func_002928C0;
    }
}
