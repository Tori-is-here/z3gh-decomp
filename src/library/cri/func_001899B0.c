#include "common.h"

typedef struct Object {
    u8 pad_00[0x190];
    s32 unknown_190;
    u8 pad_194[0x14];
    s32 unknown_1A8;
} Object;

void func_00189A50(Object *);
void func_00189C00(Object *);

void func_001899B0(Object *arg0)
{
    if (arg0->unknown_190 != 0) {
        volatile s32 *state = &arg0->unknown_1A8;
        if (*state != 1) {
            func_00189A50(arg0);
            func_00189C00(arg0);
        }
    }
}
