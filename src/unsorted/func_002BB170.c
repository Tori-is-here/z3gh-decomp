#include "m2c_prelude.h"
s32 query_render_animation_mask(s32, void *, f32);
extern f32 D_0042803C;
extern u8 *g_mode_reset_word_004284C8;
extern void func_002BA3B0();
void func_002BB170(u8 *arg0)
{
    u8 *entry = g_mode_reset_word_004284C8 + *((s32 *)(arg0 + 0x30)) * 0x1CC;
    u8 *slot = entry + 0x44;
    if (query_render_animation_mask(
            *((s32 *)(*((u8 **)(*((u8 **)(g_mode_reset_word_004284C8 + 0x10)) + 0x1C)) + *((s32 *)(entry + 0x150)) * 4)),
            g_mode_reset_word_004284C8, *((s32 *)(entry + 0x158)) * D_0042803C) == 0xFF) {
        void *callback;
        *((s32 *)(slot + 0xC)) = 6;
        if (func_002BA3B0 == 0) {
            callback = 0;
        } else {
            callback = func_002BA3B0;
        }
        *((void **)(arg0 + 0x1C)) = callback;
    }
}
