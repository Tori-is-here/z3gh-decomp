#include "common.h"

#define SWAP16(value) ((((value) >> 8) & 0xFF) | (((value) << 8) & 0xFF00))
#define SWAP32(value)                                                                                        \
    (((u32)(value) >> 24) | ((value) << 24) | ((((value) << 8) & 0xFF0000) | (((value) >> 8) & 0xFF00)))

s32 func_00153DC0(const u8 *, s32, u8 *, u8 *);

s32 func_00153F70(const u8 *arg0, s32 arg1, s32 *arg2, s16 *arg3, s16 *arg4, s32 *arg5, s32 *arg6, s32 *arg7,
                  s32 *arg8)
{
    u8 version;
    u8 other;
    s32 result;
    s32 limit;
    s32 offset;

    *arg3 = 0;
    result = func_00153DC0(arg0, arg1, &version, &other);
    if (result != 0)
        return result;
    limit = 0x30;
    if (version == 4)
        limit = 0x3C;
    if (arg1 < limit)
        return -1;
    if ((u16)SWAP16(*(const u16 *)arg0) != 0x8000)
        return -2;
    if ((s16)SWAP16(*(const s16 *)&arg0[2]) < limit - 4)
        return -1;
    offset = version != 4 ? 0x14 : 0x20;
    *arg2 = (s16)SWAP16(*(const s16 *)&arg0[offset]);
    offset += 2;
    *arg3 = SWAP16(*(const s16 *)&arg0[offset]);
    offset += 2;
    if (*arg3 != 1)
        return -2;
    offset += 2;
    *arg4 = SWAP16(*(const s16 *)&arg0[offset]);
    offset += 2;
    *arg5 = SWAP32(*(const s32 *)&arg0[offset]);
    offset += 4;
    *arg6 = SWAP32(*(const s32 *)&arg0[offset]);
    offset += 4;
    *arg7 = SWAP32(*(const s32 *)&arg0[offset]);
    offset += 4;
    *arg8 = SWAP32(*(const s32 *)&arg0[offset]);
    return result;
}
