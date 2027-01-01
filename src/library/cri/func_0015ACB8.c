#include "common.h"

typedef struct Object {
    u8 pad_00[0x4];
    void *unknown_04;
} Object;

typedef struct Object2 {
    u8 pad_00[0x98];
    s16 unknown_98;
} Object2;

s32 func_00152538(void *);
void func_00152C10(void *);
void func_0015A6F8(void *);
void func_0015AA60(void *);
void func_0015AC28(void *);

void func_0015ACB8(Object *arg0)
{
    s16 temp_a0;
    Object2 *temp_s0;

    temp_s0 = arg0->unknown_04;
    if (func_00152538(temp_s0) == 0) {
        func_0015A6F8(arg0);
    }
    func_00152C10(temp_s0);
    if (func_00152538(temp_s0) == 3) {
        func_0015AA60(arg0);
    }
    temp_a0 = temp_s0->unknown_98;
    if ((temp_a0 == 0xA) || (temp_a0 == 0x14) || (temp_a0 == 0xB) || (temp_a0 == 0xC) || (temp_a0 == 0xF)) {
        func_0015AC28(arg0);
    }
}
