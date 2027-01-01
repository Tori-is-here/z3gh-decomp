#include "common.h"

typedef struct Object {
    u8 pad_00[0x1C];
    s32 unknown_1C;
    s32 unknown_20;
} Object;

void *func_001A1CE0(u8 *, s32);
s32 func_001A1EF8(void *, s32 *);
void func_001A1DA8(void *);
s32 func_00185740(void *);
s32 func_00185890(void *);

void func_00185770(u8 *arg0, u32 arg1, Object *arg2)
{
    s32 i;
    s32 valid;

    arg2->unknown_1C = -1;
    if (arg1 < 0x800 || arg0 == NULL)
        return;
    for (i = 2; i < 4; i++) {
        s32 offset = (i - 1) * 0x800;
        void *header = func_001A1CE0(arg0 + offset, arg1 - offset);
        if (header != NULL) {
            if (func_001A1EF8(header, &valid) == 0 || valid == 0) {
                arg2->unknown_1C = -1;
                arg2->unknown_20 = -1;
                func_001A1DA8(header);
            } else {
                arg2->unknown_1C = func_00185740(header);
                arg2->unknown_20 = func_00185890(header);
                func_001A1DA8(header);
                return;
            }
        }
    }
}
