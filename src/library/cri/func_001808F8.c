#include "common.h"

typedef struct Object {
    u8 pad_00[0x358];
    s32 unknown_358;
} Object;

typedef struct Block {
    const u8 *data;
    s32 size;
} Block;

const u8 *func_0017F308(const u8 *, s32, s32);
s32 func_0017F170(const u8 *);

s32 func_001808F8(Object *arg0, Block *arg1)
{
    const u8 *data;
    s32 kind;

    if (arg0->unknown_358 != 0)
        return arg0->unknown_358;
    data = func_0017F308(arg1->data, arg1->size, 0x40);
    if (data == NULL)
        return arg0->unknown_358;
    data += 4;
    data = func_0017F308(data, arg1->size - (data - arg1->data), -1);
    if (data == NULL)
        return arg0->unknown_358;
    kind = func_0017F170(data);
    if (kind & 0x10)
        arg0->unknown_358 = 2;
    else if (kind != 0)
        arg0->unknown_358 = 1;
    return arg0->unknown_358;
}
