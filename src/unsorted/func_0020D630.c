#include "m2c_prelude.h"

extern s32 func_00248190(s32 bank);
extern s32 func_0024B2F0(s32 bank, s32 variant);
extern u8 *D_0054312C[];
extern u8 *D_00542778[];
extern u8 **D_004279D4;

u8 *func_0020D630(s32 bank, s32 kind, s32 index)
{
    u8 *descriptor;
    u8 *result;

    /* The retail dispatcher only supplies a pointer for kinds 0 through 8. */
    switch ((u32)kind) {
    case 0:
        descriptor = (u8 *)func_0024B2F0(bank, -1);
        result = ((u8 **)(descriptor + 0x20))[*(s32 *)(descriptor + 0x0C) + index];
        break;
    case 1:
        result = bank == -1 ? D_0054312C[index] :
            (descriptor = (u8 *)func_0024B2F0(bank, -1),
             ((u8 **)(descriptor + 0x18))[*(s32 *)(descriptor + 0x10) + index]);
        break;
    case 2:
        descriptor = (u8 *)func_0024B2F0(bank, -1);
        result = ((u8 **)(descriptor + 0x20))[*(s32 *)(descriptor + 0x08) + index];
        break;
    case 3:
        result = D_0054312C[index];
        break;
    case 4:
        result = D_00542778[index];
        break;
    case 5:
        descriptor = (u8 *)func_00248190(bank);
        result = ((u8 **)(descriptor + 0x14))[*(s32 *)(descriptor + 0x0C) + index];
        break;
    case 6:
        descriptor = (u8 *)func_00248190(bank);
        result = ((u8 **)(descriptor + 0x14))[*(s32 *)(descriptor + 0x08) + index];
        break;
    case 7:
        result = D_004279D4[index];
        break;
    case 8:
        if (bank == -1) {
            result = D_0054312C[index];
        } else {
            descriptor = (u8 *)func_0024B2F0(bank, 1);
            result = ((u8 **)(descriptor + 0x18))[*(s32 *)(descriptor + 0x10) + index];
        }
        break;
    }
    return result;
}
