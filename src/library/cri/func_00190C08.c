#include "common.h"

typedef struct Header {
    u8 bytes[11];
} Header;

extern s32 D_0041E9A0[][16];
extern s32 D_0041EAA0[];
extern s32 D_0041E990[];

s32 func_00190D68(Header *, void *, s32);

s32 func_00190C08(void *arg0, s32 arg1)
{
    Header header;
    s32 rate;

    if (func_00190D68(&header, arg0, arg1) == 0)
        return -1;
    rate = D_0041E9A0[header.bytes[0]][header.bytes[2]];
    if (rate == -1)
        return -1;
    return D_0041EAA0[header.bytes[0]] * rate * 1000 / (D_0041E990[header.bytes[3]] * 8);
}
