#include "common.h"

typedef struct Object {
    u8 pad_00[0x1];
    s8 unknown_01;
} Object;

void func_0016B640(s32 *);
extern s32 D_0041B3C8;

s8 func_0016B1E8(Object *arg0)
{
    if (arg0 == NULL) {
        func_0016B640(&D_0041B3C8);
        return -1;
    }
    return arg0->unknown_01;
}
