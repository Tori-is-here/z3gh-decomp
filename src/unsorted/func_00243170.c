#include "m2c_prelude.h"

extern u8 *D_00427A04;
extern u8 *g_render_data_base;
extern u8 D_00541CE0[][0x70];
extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern void set_resource_translation_context(u8 *, s32);
extern s32 func_0021EC40(u32);
extern void func_00243250(s32, void *, s32, s32);
static inline void use_textures(u8 *textures, s32 flags)
{
    D_004282F8 = textures;
    D_004282FC = 0;
    D_00428300 = flags;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}
void func_00243170(void)
{
    u8 *textures = *(u8 **)(D_00427A04 + 0x10F0);
    s32 i;

    if (*(s16 *)(D_00427A04 + 0x1070) != 3)
        return;
    for (i = 0; i < *(s32 *)(g_render_data_base + 0x8918); i++) {
        s32 color = func_0021EC40(i);
        use_textures(textures, 0x4001000);
        func_00243250(i, D_00541CE0[i] + 0x3A0, color, 1);
    }
}
