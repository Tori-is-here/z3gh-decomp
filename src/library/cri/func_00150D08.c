#include "common.h"

/* ".sd" or ".snd" header, big-endian fields read through a little-endian word */

#define LE32(p) (((p)[0] | ((p)[2] << 16)) | (((p)[3] << 24) | ((p)[1] << 8)))
#define SWAP32(value)                                                                                        \
    ((((u32)(value) >> 24) | ((value) << 24)) | ((((value) << 8) & 0xFF0000) | (((value) >> 8) & 0xFF00)))

u8 *func_00150D08(u8 *arg0, s32 arg1, s32 *arg2, s32 *arg3, s32 *arg4, s32 *arg5, s32 *arg6)
{
    u8 *data = arg0;
    s32 magic;
    u32 header;
    u32 size;
    u32 type;
    s32 value;

    magic = LE32(data);
    data += 4;
    if (magic != 0x0064732E && magic != 0x646E732E)
        return 0;
    header = LE32(data);
    data += 4;
    header = SWAP32(header);
    if (arg1 < (s32)header)
        return 0;
    size = LE32(data);
    data += 4;
    size = SWAP32(size);
    type = LE32(data);
    data += 4;
    type = SWAP32(type);
    switch (type) {
    case 1:
        *arg6 = 2;
        *arg4 = 8;
        break;
    case 2:
        *arg6 = 1;
        *arg4 = 8;
        break;
    case 3:
        *arg6 = 0;
        *arg4 = 16;
        break;
    default:
        return 0;
    }
    {
        s32 raw = LE32(data);
        data += 4;
        *arg2 = SWAP32(raw);
    }
    {
        s32 raw = LE32(data);
        data += 4;
        *arg3 = SWAP32(raw);
    }
    if (*arg6 == 2) {
        *arg5 = (s32)size / *arg3;
    } else if (*arg6 == 1) {
        *arg5 = (s32)size / *arg3;
    } else if (*arg6 == 0) {
        *arg5 = (s32)size / 2 / *arg3;
    } else {
        *arg5 = 0x7FFF0000;
    }
    return arg0 + header;
}
