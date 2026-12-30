#include "m2c_prelude.h"

M2C_UNK func_0020B650();
M2C_UNK func_0020BA90();
M2C_UNK func_0024E2F0();
M2C_UNK set_character_render_scalar_disabled();
typedef struct { s32 a, b, c, d; } E;
extern E *D_00427A64;
extern s8 D_00428074;
extern u8 *D_00428160;

typedef struct {
  f32 t; s16 fl; s16 p6; u8 *o; u8 pad[0x44 - 0xC]; u8 *e54; u8 *e58; s32 pad2; f32 v5c;
} S;

s32 func_00250B90(S *arg0)
{
    f32 f;
    s32 fl;
    s32 idx;
    u8 *o = arg0->o;
    fl = arg0->fl;
    idx = *((s32 *)(o + 0x1350));
    if (fl & 0x8000)
        return 1;
    if (!(fl & 0x4000) && (arg0->t <= 12.0f || fl & 0x2000)) {
        set_character_render_scalar_disabled(o);
        if (arg0->e54)
            func_0020BA90(arg0->e54);
        if (arg0->e58)
            func_0020BA90(arg0->e58);
        arg0->t = 12.0f;
        arg0->fl |= 0x4000;
    }
    f = (D_00428160) ? (*((f32 *)(D_00428160 + 0x8930))) : ((D_00428074 != 3) ? (1.0f) : (1.2f));
    arg0->t = arg0->t - f;
    if (arg0->t < 0.0f) {
        arg0->t = 0.0f;
        arg0->fl |= 0x8000;
    }
    if (D_00428160)
        f = *((f32 *)(D_00428160 + 0x8930));
    else
        f = (D_00428074 != 3) ? (1.0f) : (1.2f);
    arg0->v5c += f;
    if (D_00427A64[idx + 5].c == 0 && !(arg0->v5c <= 5.0f))
        func_0024E2F0(arg0, 1);
    else if (D_00427A64[idx + 5].d == 0 && !(arg0->v5c <= 10.0f))
        func_0024E2F0(arg0, 2);
    else if (D_00427A64[idx + 6].a == 0 && !(arg0->v5c <= 15.0f))
        func_0024E2F0(arg0, 3);
    if (arg0->e54) {
        func_0020B650(arg0->e54);
        if (*((s32 *)(arg0->e54 + 0x38)) < 0)
            arg0->e54 = 0;
    }
    if (arg0->e58) {
        func_0020B650(arg0->e58);
        if (*((s32 *)(arg0->e58 + 0x38)) < 0)
            arg0->e58 = 0;
    }
    return 0;
}
