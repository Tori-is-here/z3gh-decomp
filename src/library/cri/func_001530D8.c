#include "common.h"

typedef struct Format {
    s16 tag;
    s16 channels;
    s32 rate;
    s32 bytes;
    s16 block;
    s16 bits;
} Format;

s32 memcmp(const void *, const void *, u32);

extern const char *D_003B87E8;
extern const char *D_003B87EC;

s32 func_001530D8(u8 *arg0, s32 arg1, s16 *arg2, s8 *arg3, s8 *arg4, s8 *arg5, s8 *arg6, s32 *arg7, s32 *arg8,
                  s32 *arg9, s16 *arg10)
{
    s32 i;
    s32 size;
    Format *format;

    for (i = 0; i < arg1; i++) {
        if (!memcmp(arg0 + i, D_003B87E8, 4))
            break;
    }

    if (i == arg1)
        return -1;
    if (i % 4)
        return -1;
    format = (Format *)(arg0 + i + 8);
    if (format->tag >= 2)
        return -1;
    for (i = 0; i < arg1; i++) {
        if (!memcmp(arg0 + i, D_003B87EC, 4))
            break;
    }

    if (i == arg1)
        return -1;
    size = *(s32 *)(arg0 + i + 4);
    *arg2 = i + 8;
    *arg3 = -1;
    *arg7 = format->rate;
    *arg6 = format->channels;
    *arg4 = format->bits;
    *arg5 = format->block;
    *arg8 = size / *arg5;
    *arg9 = 1;
    if (*arg4 == 16) {
        *arg10 = 0;
    } else if (*arg4 == 8) {
        *arg10 = 1;
    } else if (*arg4 == 4) {
        *arg5 = *arg6 * 2;
        *arg9 = 4;
        *arg8 = size / 2 / *arg6;
        *arg4 = 16;
        *arg10 = 2;
    }
    if (*arg4 == 0)
        return -1;
    if (*arg5 == 0)
        return -1;
    if (*arg6 != 1 && *arg6 != 2)
        return -1;
    if (*arg7 == 0)
        return -1;
    return 0;
}
