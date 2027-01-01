#include "common.h"

typedef struct Object {
    u8 pad_00[0x8];
    u8 *unknown_08;
    u8 pad_0C[0x4];
    s32 unknown_10;
    u8 pad_14[0x28];
    s16 unknown_3C;
    s16 unknown_3E;
} Object;

s32 func_0015E928(void *, s32, s32);
void func_0015E318(void *, s32);
void func_0015E308(u8 *, s32, s32);
s32 func_0015E158(void *, s32);
void func_0015E250(void *);
void func_0015E0B8(void *);
s32 func_0015E008(s32, s32, s32, s32, s32);
s32 func_0015E1C8(void *);
void func_0015F888(void *, s32);

extern s32 D_003C7958;

void func_0015F978(Object *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4)
{
    func_0015E928(arg0->unknown_08, arg0->unknown_3E << 0xB, arg0->unknown_3C << 0xB);
    func_0015E318(arg0->unknown_08, D_003C7958);
    func_0015E308(arg0->unknown_08, 0, 0);
    func_0015E158(arg0->unknown_08, 0);
    func_0015E250(arg0->unknown_08);
    func_0015E0B8(arg0->unknown_08);
    func_0015E008((s32)arg0->unknown_08, arg1, arg2, arg3, arg4);
    func_0015E1C8(arg0->unknown_08);
    func_0015F888(arg0, arg0->unknown_10);
}
