#include "common.h"

typedef struct Header {
    s8 bytes[11];
} Header;

typedef struct Object {
    u8 pad_00[0xC];
    void *unknown_0C;
    u8 pad_10[0x18];
    s8 unknown_28;
    u8 pad_29[0x3];
    s32 unknown_2C;
} Object;

extern Header D_003DE8C8;
extern s32 D_0041E980[];
extern s32 D_0041E990[];

s32 func_00190D68(Header *, void *, s32);

s32 func_00190CC0(void *arg0, s32 arg1, Object *arg2)
{
    Header header;

    if (func_00190D68(&header, arg0, arg1) == 0)
        return 0;
    arg2->unknown_0C = 0;
    arg2->unknown_28 = D_0041E980[(u8)header.bytes[6]];
    arg2->unknown_2C = D_0041E990[(u8)header.bytes[3]];
    D_003DE8C8 = header;
    return 1;
}
