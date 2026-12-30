#include "m2c_prelude.h"

void func_001B2D60(void);
extern void (*const D_0041F968[])();
extern void (*const D_0041F970[])();
extern void *D_00428160;
extern s32 D_00428164;

void func_001AF9D0(void)
{
    void *base = D_00428160;
    s32 a;
    s32 b;
    *((f32 *)(((s8 *)D_00428160) + 0x8950)) = *((f32 *)(((s8 *)D_00428160) + 0x894C));
    *((f32 *)(((s8 *)D_00428160) + 0x894C)) =
        *((f32 *)(((s8 *)D_00428160) + 0x8930)) + *((f32 *)(((s8 *)D_00428160) + 0x894C));
    if (!(*((f32 *)(((s8 *)D_00428160) + 0x894C)) <= 100000000.0f)) {
        *((f32 *)(((s8 *)D_00428160) + 0x8950)) = 0.0f;
        *((f32 *)(((s8 *)D_00428160) + 0x894C)) = *((f32 *)(((s8 *)D_00428160) + 0x8930));
    }
    if (!(*((f32 *)(((s8 *)base) + 0x894C)) < 180.0f) && *((s16 *)(((s8 *)base) + 0x8984)) == 0 &&
        (a = *((s16 *)(((s8 *)base) + 0x14DC))) != 0x1B && (b = *((s16 *)(((s8 *)base) + 0x350c))) != 0x1B) {
        if (a == 0x1D && b == 0x1D)
            return;
        switch (*((s16 *)(((s8 *)base) + 0x7E2))) {
        case 3:

        case 6:
            func_001B2D60();
            break;

        case 0:
            if (*((s32 *)(((s8 *)base) + 0x8944)) >= 0) {
                D_00428164 = -1;
                goto call_second;
            }
            if (*((s32 *)(((s8 *)base) + 0x8940)) < 0) {
                D_00428164 = 0;
            } else {
                D_00428164 = 1;
            }
            if (*((s16 *)(((s8 *)base) + 0x800)) != 0) {
                D_0041F968[0]();
            } else {
            call_second:
                D_0041F970[0]();
            }
            break;

        case 4:
            D_00428164 = -1;
            D_0041F970[0]();
            break;

        default:
            D_0041F968[0]();
            break;
        }
    }
}
