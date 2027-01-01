#include "common.h"

typedef struct Header {
    u8 pad_00[7];
    u8 unknown_07;
    u8 unknown_08;
    u8 unknown_09;
    u8 pad_0A[2];
    s32 unknown_0C;
    u8 pad_10[0x1A];
    u16 unknown_2A;
} Header;

s32 func_00152D20(Header *arg0, s32 arg1, s16 *arg2, s8 *arg3, s8 *arg4, s8 *arg5, s8 *arg6, s32 *arg7,
                  s32 *arg8, s32 *arg9, s16 *arg10)
{
    *arg2 = arg0->unknown_07 << 4;
    *arg6 = (arg0->unknown_09 & 3) + 1;
    *arg7 = arg0->unknown_2A;
    switch (arg0->unknown_08) {
    case 0:
        *arg4 = 16;
        *arg5 = *arg6 * 2;
        *arg9 = 1;
        *arg10 = 0;
        *arg8 = arg0->unknown_0C / 2;
        break;
    case 1:
        *arg4 = 8;
        {
            s32 size = *arg6;
            *arg5 = size;
        }
        *arg9 = 1;
        *arg10 = 1;
        *arg8 = arg0->unknown_0C;
        break;
    case 2:
    case 3:
        *arg4 = 4;
        {
            s32 size = *arg6;
            *arg5 = size;
        }
        *arg9 = 2;
        *arg10 = 2;
        *arg8 = arg0->unknown_0C * 2;
        break;
    }
    *arg5 = 2;
    *arg9 = 1;
    *arg8 = arg0->unknown_0C / 2;
    *arg4 = 16;
    *arg3 = -1;
    return 0;
}
