#include "common.h"

typedef struct Object {
    u8 pad_00[0x8];
    s32 unknown_08;
    u8 pad_0C[0x39];
    s8 unknown_45;
    u8 pad_46[0xA];
    s32 unknown_50;
} Object;

void func_0015E688(void *);
s32 func_00171E80(s32 *);
extern s32 D_003C6A18;

void func_0015EB00(Object *arg0)
{
    if ((arg0->unknown_50 != 0) && (arg0->unknown_08 == 0)) {
        arg0->unknown_45 = 1;
        do {
            if (func_00171E80(&D_003C6A18) == 1) {
                func_0015E688(arg0);
                D_003C6A18 = 0;
            }
        } while (arg0->unknown_45 != 0);
    }
}
