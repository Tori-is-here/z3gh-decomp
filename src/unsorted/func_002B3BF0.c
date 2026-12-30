#include "m2c_prelude.h"
#include "vu_inline.h"
extern f32 D_00412618[], D_00412628[], D_00412638[];
extern u8 D_00570B10[];
s32 func_002B3BF0(s32 **arg0)
{
    f32 values[4];
    u8 *entry;
    u8 *dst;
    u8 *src;
    entry = D_00570B10 + *(*arg0) * 0x90;
    values[0] = D_00412618[0];
    values[1] = D_00412628[0];
    values[2] = D_00412638[0];
    values[3] = 0;
    dst = *((u8 *volatile *)(entry + 8)) + 0x10;
    vu_copy(dst, values);
    src = entry + 0x20;
    entry = *((u8 *volatile *)(entry + 8));
    entry = entry + 0x20;
    vu_copy(entry, src);
    return 0;
}
