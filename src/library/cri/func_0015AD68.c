#include "common.h"

typedef struct Object {
    u8 pad_00[0x1];
    s8 unknown_01;
    u8 pad_02[0x9E];
    s32 unknown_A0;
    s32 unknown_A4;
} Object;

void func_00153988(void);
void func_0015AE10(void *);
void func_001539A0(void);
void func_0015ACB8(void *);
void func_0015AF58(void *);

void func_0015A340(void *);

void func_0015AD68(Object *arg0)
{
    s8 temp_v1;

    if (arg0->unknown_A0 > 0) {
        func_00153988();
        func_0015AE10(arg0);
        func_001539A0();
    }
    temp_v1 = arg0->unknown_01;
    if (temp_v1 == 2) {
        func_0015ACB8(arg0);
    } else {
        if (temp_v1 != 1) {
            goto block_9;
        }
        func_0015A340(arg0);
    }
block_9:
    if (arg0->unknown_A4 <= 0) {
        return;
    }
    func_00153988();
    func_0015AF58(arg0);
    func_001539A0();
}
