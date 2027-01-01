#include "common.h"

void func_00186A00(void *);
void func_001898D0(void *);
void func_00188E10(s32);
void func_0016AE00(s8 *);
void func_0018C748(s32);
void func_00183D80(void *);
void func_0018B360(void *);
void func_00184AD8(void *);
s32 func_00184B58(void *);
s32 func_0018B740(s32, ...);
void *memset(void *, s32, u32);

extern s32 D_003DD0B0;
extern s32 D_0041CF70;

void func_00184548(void *arg0)
{
    s32 temp_a0;
    s32 temp_a0_3;
    s8 *temp_a0_2;
    void **temp_a0_4;
    void **temp_a0_5;

    if (arg0 != 0) {
        func_00186A00(arg0);
        (*(s32 *)((u8 *)arg0 + 4)) = 0;
        func_001898D0(arg0);
        temp_a0 = (*(s32 *)((u8 *)arg0 + 0xAC));
        if (temp_a0 != 0) {
            func_00188E10(temp_a0);
        }
        temp_a0_2 = (*(s8 **)((u8 *)arg0 + 0x4C));
        if (temp_a0_2 != 0) {
            func_0016AE00(temp_a0_2);
        }
        temp_a0_3 = (*(s32 *)((u8 *)arg0 + 0x44));
        if (temp_a0_3 != 0) {
            func_0018C748(temp_a0_3);
        }
        temp_a0_4 = (*(void ***)((u8 *)arg0 + 0x1D4));
        if (temp_a0_4 != 0) {
            (*(s32(**)(void **))((u8 *)*temp_a0_4 + 0xC))(temp_a0_4);
        }
        temp_a0_5 = (*(void ***)((u8 *)arg0 + 0x1F4));
        if (temp_a0_5 != 0) {
            (*(s32(**)(void **))((u8 *)*temp_a0_5 + 0xC))(temp_a0_5);
        }
        if ((*(s32 *)((u8 *)arg0 + 0x40)) != 0) {
            func_00183D80(*(s32 *)((u8 *)arg0 + 0x40));
        }
        func_0018B360((u8 *)arg0 + 0x294);
        func_00184AD8(arg0);
        if (func_00184B58(arg0) != 0) {
            func_0018B740((s32)&D_0041CF70);
        }
        memset(arg0, 0, 0x2B8);
        (*(s32 *)((u8 *)arg0 + 4)) = 0;
        *(s32 **)arg0 = &D_003DD0B0;
    }
}
