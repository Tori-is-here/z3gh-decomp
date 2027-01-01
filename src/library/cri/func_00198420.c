#include "common.h"

typedef struct Object {
    u8 pad_00[0x10];
    s32 unknown_10;
    u8 pad_14[8];
    s32 count;
    s32 unknown_20;
} Object;

extern Object D_0044A988;
extern void *D_0044A9B0[];
extern void *D_0044A9B8[];

s32 func_00198420(void)
{
    s32 i;

    if (D_0044A988.count < 1 || D_0044A988.count > 16)
        return -1;
    if (D_0044A988.unknown_10 == 0 || D_0044A988.unknown_20 == 0) {
        for (i = 0; i < 2; i++) {
            if (D_0044A9B0[i] == NULL)
                return -1;
        }
        for (i = 0; i < D_0044A988.count; i++) {
            if (D_0044A9B8[i] == NULL)
                return -1;
        }
    }
    return 0;
}
