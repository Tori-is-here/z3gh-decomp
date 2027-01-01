#include "common.h"

typedef struct Pool {
    u8 pad_00[0x4C];
    u8 *unknown_4C;
    u8 *unknown_50;
    s32 unknown_54;
    u8 *unknown_58;
} Pool;

extern Pool D_004394F0;
extern u8 D_0041C9E0[];

void func_0017CD68(void *, s32, s32);
void func_00182720(void *, s32);
void func_0017CB88(void *, const void *, s32);

void func_001823B0(s32 arg0, s32 arg1)
{
    u8 *data = ~63 & (arg1 + 63);

    func_0017CD68(~63 & (arg1 + 63), 0, arg0 * 256 + 0x800);
    func_00182720(arg0 * 1024 + data + 0x420, 0x1BE0);
    func_0017CB88(&D_004394F0, D_0041C9E0, 16);
    D_004394F0.unknown_4C = arg0 * 1024 + data;
    D_004394F0.unknown_50 = arg0 * 1024 + 0x420 + data;
    D_004394F0.unknown_54 = arg0;
    D_004394F0.unknown_58 = data;
}
