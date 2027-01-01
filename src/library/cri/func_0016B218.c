#include "common.h"

typedef struct Object {
    u8 pad_00[0x24];
    s32 unknown_24;
} Object;

void func_0016B640(s32 *);
extern s32 D_0041B3C8;

s32 func_0016B218(Object *arg0)
{
    if (arg0 == NULL) {
        func_0016B640(&D_0041B3C8);
        return -1;
    }
    return arg0->unknown_24;
}
