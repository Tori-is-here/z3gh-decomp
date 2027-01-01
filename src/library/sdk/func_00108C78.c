#include "common.h"

typedef struct Object {
    u8 pad_00[0x108];
    s32 unknown_108;
    u8 pad_10C[0x54];
    s32 unknown_160;
    u8 pad_164[0x20];
    s32 unknown_184;
    u8 pad_188[0x40];
    void *unknown_1C8;
    u8 pad_1CC[0x8];
    void *unknown_1D4;
    void *unknown_1D8;
    u8 pad_1DC[0x8];
    void *unknown_1E4;
    void *unknown_1E8;
    u8 pad_1EC[0x8];
    void *unknown_1F4;
} Object;

void func_001084D8(Object *, void *, s32);
void func_00108798(Object *, void *, void *, s32);

void func_00108C78(Object *arg0, s32 arg1, s32 arg2)
{
    if (arg2 != 0) {
        if (arg0->unknown_184 == 3) {
            func_001084D8(arg0, arg0->unknown_160 == 3 ? arg0->unknown_1D4 : arg0->unknown_1C8, arg1 - 1);
        } else {
            void *first;
            void *second;
            if (arg0->unknown_160 == 3) {
                first = arg0->unknown_1E4;
                second = arg0->unknown_1F4;
            } else {
                first = arg0->unknown_1D8;
                second = arg0->unknown_1E8;
            }
            func_00108798(arg0, first, second, arg1 - 1);
        }
    }
    if (arg0->unknown_108 == 1)
        arg0->unknown_108 = 2;
}
