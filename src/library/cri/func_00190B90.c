#include "common.h"

typedef struct Header {
    u8 kind;
    u8 pad_01;
    u8 rate;
    u8 pad_03[1];
} Header;

void *func_00190D68(Header *, void *, s32);

extern s32 D_0041E9A0[][16];

s32 func_00190B90(void *arg0, s32 arg1)
{
    Header header;
    s32 rate;

    if (func_00190D68(&header, arg0, arg1) == NULL)
        return -1;
    rate = D_0041E9A0[header.kind][header.rate];
    if (rate == -1)
        return -1;
    return rate * 1000;
}
