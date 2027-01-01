#include "common.h"

typedef struct Source {
    s32 kind;
    s32 size;
    u8 pad_08[0xC];
    s32 count;
} Source;

void func_00182CE8(Source *arg0, s32 *arg1, s32 *arg2, s32 *arg3, s32 *arg4, s32 *arg5, s32 *arg6)
{
    s32 count = arg0->count;
    s32 size;
    s32 kind;

    if (count <= 0)
        count = 1;
    size = arg0->size;
    kind = arg0->kind;
    if (kind == 2) {
        *arg1 = size / 0x4000 * 0x800 * count;
        *arg2 = 0;
        *arg3 = 0;
        *arg4 = 0;
        *arg5 = 0;
        *arg6 = 0;
    } else if (kind == 3) {
        *arg1 = size / 0x4000 * 0x800 * count;
        *arg2 = 0;
        *arg3 = size / 0x4000 * 0x400 + 0x800;
        *arg4 = 0;
        *arg5 = 0;
        *arg6 = 0;
    } else {
        *arg1 = size / 0x4000 * 0x800 * count;
        *arg2 = 0;
        *arg3 = size / 0x4000 * 0x400 + 0x800;
        *arg4 = 0x5DCC;
        *arg5 = 0x5F0C;
        *arg6 = 0x81C0;
    }
}
