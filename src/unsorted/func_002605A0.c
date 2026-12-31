#include "m2c_prelude.h"
typedef struct Setup {
    u8 unknown_00[0x52];
    s16 kind;
    s16 unknown_54;
    s16 unknown_56;
    s16 unknown_58;
    s16 unknown_5A;
    s16 quality;
    s16 unknown_5E;
    f32 unknown_60, unknown_64, unknown_68, unknown_6C, unknown_70, unknown_74, unknown_78, unknown_7C;
    f32 unknown_80, unknown_84, unknown_88, unknown_8C, unknown_90, unknown_94, unknown_98;
} Setup;
typedef struct Effect {
    s32 handle;
    s32 unknown_04;
    void *owner;
    u32 flags;
    s32 unknown_10;
    s32 segments;
    Setup *setup;
    s16 unknown_1C;
    s16 unknown_1E;
    f32 unknown_20, unknown_24, unknown_28, unknown_2C, unknown_30, unknown_34, unknown_38, unknown_3C;
    f32 unknown_40, unknown_44, unknown_48, unknown_4C, unknown_50, unknown_54;
} Effect;
extern u8 *g_render_data_base;
extern s8 D_00428074;
extern void (*D_00422570[])(Effect *);
extern void *memset(void *, s32, u32);
extern s32 func_0020FCE0(void);
extern void func_002603B0(Effect *);
extern void func_0025FFC0(Effect *);
extern void func_0025FE50(Effect *);
extern void func_0025FD80(Effect *);
static inline f32 frame_step(void)
{
    if (g_render_data_base)
        return *(f32 *)(g_render_data_base + 0x8930);
    return D_00428074 != 3 ? 1.0f : 1.2f;
}
static inline s32 segment_count(s32 quality)
{
    s32 count = 0x20;

    switch (quality) {
    case 0:
        count = 0x20;
        break;
    case 1:
        count = 0x10;
        break;
    case 2:
        count = 8;
        break;
    }
    return count;
}
void func_002605A0(void *owner, Setup *setup)
{
    Effect effect;

    memset(&effect, 0, sizeof(effect));
    effect.handle = func_0020FCE0();
    effect.owner = owner;
    effect.setup = setup;
    effect.unknown_10 = setup->unknown_5A;
    effect.unknown_20 = setup->unknown_68;
    effect.segments = segment_count(setup->quality);
    effect.unknown_28 = setup->unknown_6C;
    effect.unknown_1C = setup->unknown_54;
    effect.unknown_1E = setup->unknown_56;
    effect.unknown_30 = setup->unknown_74;
    effect.unknown_34 = setup->unknown_88;
    effect.unknown_38 = setup->unknown_8C;
    effect.unknown_3C = setup->unknown_90;
    effect.unknown_40 = setup->unknown_94;
    effect.unknown_44 = setup->unknown_98;
    effect.unknown_24 = setup->unknown_60;
    effect.unknown_2C = setup->unknown_64 * frame_step();
    effect.unknown_48 = setup->unknown_78;
    effect.unknown_4C = setup->unknown_7C;
    effect.unknown_50 = setup->unknown_80;
    effect.unknown_54 = setup->unknown_84;
    if (setup->unknown_5E)
        effect.flags |= 8;
    if (setup->unknown_60 > 1.0f)
        effect.flags |= 2;
    func_002603B0(&effect);
    func_0025FFC0(&effect);
    func_0025FE50(&effect);
    func_0025FD80(&effect);
    D_00422570[setup->kind](&effect);
}
