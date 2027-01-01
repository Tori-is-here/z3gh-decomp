#include "common.h"

typedef struct Info {
    u8 pad_00[0xC];
    const s32 *unknown_0C;
    u8 pad_10[0x18];
    u8 unknown_28;
    u8 pad_29[3];
    u32 unknown_2C;
} Info;

extern u8 D_00444FF0[];
extern const s32 D_0041E8C8[];

void *memcpy(void *, const void *, u32);
s32 func_0018C8B0(u8 *, s32, s32 *);

s32 func_00190AB8(const void *arg0, s32 arg1, Info *arg2)
{
    u8 *data;
    s32 offset;

    arg1 = arg1 < 0x801 ? arg1 : 0x800;
    memcpy(D_00444FF0, arg0, arg1);
    data = D_00444FF0;
    while (arg1 > 0) {
        if (func_0018C8B0(data, arg1, &offset) != 0) {
            arg2->unknown_0C = D_0041E8C8;
            arg2->unknown_28 = data[7];
            arg2->unknown_2C = (data[8] << 24) | (data[9] << 16) | (data[10] << 8) | data[11];
            return 1;
        }
        arg1 -= 4;
        data += 4;
    }
    return 0;
}
