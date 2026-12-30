#include "m2c_prelude.h"

extern s32 D_004285F8, D_00428658, D_004283EC, D_004283F0;
extern u8 *D_0042864C, *D_00428450;
extern u8 D_0046A5B0[];
extern u64 D_0046A5B8[];
extern u32 D_0046A5C0[];
extern u8 D_0046A5D7[], D_0046A5D8[];
extern void (*D_00428444)(void);
typedef void (*TaskTick)(void *);
extern void func_00294200(void *);
extern void func_0028F600(void);
extern void func_002901D0(void);
extern void func_0028DFB0(s32);
extern s32 func_001F2300(void *, u32);
extern void func_001F2700(void *, void *);
extern void release_pool_block(void *);

extern s8 D_0046A5C8[];
extern s8 D_0046A5C7[];
extern s8 D_0046A5C9[];
void func_0028F6B0(u8 *task)
{
    TaskTick tick;
    switch (D_004285F8) {
    case 2:
        if (D_00428658 == 0xD6C0)
            goto accepted;

    case 3:
        func_0028DFB0(9);
        tick = func_00294200;
        *((TaskTick *)(task + 0x1C)) = (tick == 0) ? (0) : (tick);
        D_00428444 = func_0028F600;
        if (D_0042864C != 0) {
            release_pool_block(D_0042864C);
            D_0042864C = 0;
        }
        return;

    default:
        return;
    }

accepted:
    D_00428450 = D_0042864C;

    D_0042864C = 0;
    if (func_001F2300(D_00428450, 0xD6C0) != 0) {
        func_0028DFB0(9);
        tick = func_00294200;
        *((TaskTick *)(task + 0x1C)) = (tick == 0) ? (0) : (tick);
        D_00428444 = func_0028F600;
        release_pool_block(D_00428450);
        D_00428450 = 0;
        return;
    }
    D_0046A5B8[0] = 1;
    D_0046A5C0[0] = 1;
    func_001F2700(D_0046A5B0, D_00428450);
    *((s64 *)D_0046A5B8) = *((s64 *)(((u8 *)D_0046A5B0) + 0xB8));
    *((s32 *)D_0046A5C0) = *((s32 *)(((u8 *)D_0046A5B0) + 0xAC));
    D_0046A5C9[0] = 0;
    D_0046A5C8[0] = 0;
    D_0046A5C7[0] = 0;
    release_pool_block(D_00428450);
    D_00428450 = 0;
    D_0046A5D7[0] = (u8)D_004283EC;
    D_0046A5D8[0] = 0;
    func_0028DFB0(0xA);
    tick = func_00294200;
    *((TaskTick *)(task + 0x1C)) = (tick == 0) ? (0) : (tick);
    D_00428444 = func_002901D0;
    D_004283F0 = 0x78;
}
