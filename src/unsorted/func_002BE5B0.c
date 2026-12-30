#include "m2c_prelude.h"
void func_002A4B30(s32);
s32 func_002A5070(s32,s32,s32,s32,s32,s32,s32);
extern f32 D_0042803C;
extern void func_002BE420();
extern f32 D_00411300[];
extern f32 D_00411304[];
extern f32 D_00411308[];
extern f32 D_0041130C[];
extern s32 D_00411310[];
extern s32 D_00411314[];
extern s32 D_00411318[];
extern f32 D_00411CA0[];
extern f32 D_00411CA4[];
extern f32 D_00411CA8[];
extern f32 D_00411CAC[];
extern s32 D_00411CB0[];
extern s32 D_00411CB4[];
extern s32 D_00411CB8[];
void func_002BE5B0(u8 *arg0)
{
    u8 *p = *((u8 **)(arg0 + 0x30));
    u16 flag = *((u16 *)(p + 0xB2));
    f32 t = *((f32 *)(p + 0xC0));
    f32 r;
    s32 idx;
    void (*fn)();
    if (t != 0.0f) {
        r = t - 0.125f * D_0042803C;
        *((f32 *)(p + 0xC0)) = r;
        if (r < 0.0f) {
            *((f32 *)(p + 0xC0)) = 0.0f;
        }
    }
    if (*((u16 *)(p + 0xB0)) == 3) {
        *((f32 *)(p + 0xBC)) = 0.0f;
    } else {
        if (*((u16 *)(p + 0xB0)) == 2) {
            t = *((f32 *)(p + 0xBC));
            if (!(t <= 0.0f)) {
                r = t - 2.0f * D_0042803C;
                *((f32 *)(p + 0xBC)) = r;
                if (r < 0.0f) {
                    *((f32 *)(p + 0xBC)) = 0.0f;
                }
            }
        } else {
            if (*((u16 *)(p + 0xB0)) == 4) {
                t = *((f32 *)(p + 0xBC));
                if (t < 20.0f) {
                    r = t + 2.0f * D_0042803C;
                    *((f32 *)(p + 0xBC)) = r;
                    if (!(r <= 20.0f)) {
                        *((f32 *)(p + 0xBC)) = 20.0f;
                    }
                }
            }
        }
    }
    if (((void *)(*((s32 *)p))) != 0) {
        func_002A4B30(*((s32 *)p));
    }
    if (*((s16 *)(p + 0xB4)) >= 0) {
        *((s32 *)p) = func_002A5070(*((s16 *)(p + 0xB4)), 0, *((s16 *)(p + 0xB6)), (flag & 0xFFFF) + 1, 0xF29,
                                   0xF2B, 0xF2A);
        idx = flag;
        idx = (idx & 0xFFFF) * 28;
        *((f32 *)(p + 0xc4)) = *((f32 *)(idx + (((u8 *)D_00411300) + *((s16 *)(p + 0xB4)) * 56)));
        *((f32 *)(p + 0xc8)) = *((f32 *)(idx + (((u8 *)D_00411304) + *((s16 *)(p + 0xB4)) * 56)));
        *((f32 *)(p + 0xcc)) = *((f32 *)(idx + (((u8 *)D_00411308) + *((s16 *)(p + 0xB4)) * 56)));
        *((f32 *)(p + 0xd0)) = *((f32 *)(idx + (((u8 *)D_0041130C) + *((s16 *)(p + 0xB4)) * 56)));
        *((s32 *)(p + 0xd4)) = *((s32 *)(idx + (((u8 *)D_00411310) + *((s16 *)(p + 0xB4)) * 56)));
        *((s32 *)(p + 0xd8)) = *((s32 *)(idx + (((u8 *)D_00411314) + *((s16 *)(p + 0xB4)) * 56)));
        *((s32 *)(p + 0xdc)) = *((s32 *)(idx + (((u8 *)D_00411318) + *((s16 *)(p + 0xB4)) * 56)));
    } else {
        *((s32 *)p) = func_002A5070(*((s16 *)(p + 0xB4)), 0, 0, (flag & 0xFFFF) + 1, -1, -1, -1);
        idx = flag;
        idx = (idx & 0xFFFF) * 28;
        *((f32 *)(p + 0xc4)) = *((f32 *)(((u8 *)D_00411CA0) + idx));
        *((f32 *)(p + 0xc8)) = *((f32 *)(((u8 *)D_00411CA4) + idx));
        *((f32 *)(p + 0xcc)) = *((f32 *)(((u8 *)D_00411CA8) + idx));
        *((f32 *)(p + 0xd0)) = *((f32 *)(((u8 *)D_00411CAC) + idx));
        *((s32 *)(p + 0xd4)) = *((s32 *)(((u8 *)D_00411CB0) + idx));
        *((s32 *)(p + 0xd8)) = *((s32 *)(((u8 *)D_00411CB4) + idx));
        *((s32 *)(p + 0xdc)) = *((s32 *)(((u8 *)D_00411CB8) + idx));
    }
    if (func_002BE420 == 0) {
        fn = 0;
    } else {
        fn = func_002BE420;
    }
    *((void (**)())(arg0 + 0x1C)) = fn;
}
