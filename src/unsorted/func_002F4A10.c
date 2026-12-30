#include "m2c_prelude.h"

s32 func_00230260(s32);
void advance_render_animation_node(s32, float);
void set_resource_translation_context(s32, s32);
extern void (*D_00410640[])(void);
extern void (*D_00410644[])(void);
extern s32 g_mode_render_context_reset_word_00427EB8;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern void *D_00428538;

void func_002F4A10(void)
{
    s8 *p;
    s8 *base;
    s32 index;
    s32 resource;
    s8 kind;
    p = D_00428538;
    resource = *(s32 *)(p + 0x54);
    D_004282F8 = resource;
    D_00428300 = 0x05000000;
    D_004282FC = 0;
    set_resource_translation_context(resource, 0x05000000);
    g_mode_render_context_reset_word_00427EB8 = 0;
    advance_render_animation_node(*(s32 *)(p + 4), 1.0f);
    if (func_00230260(*(s32 *)(p + 4)) == 0xFF) {
        *(s32 *)(p + 0xC) = -1;
        if (*(s8 **)(p + 0x18) && (**(s8 **)(p + 0x18) & 1)) {
            base = *(s8 **)(p + 0x58);
            index = *(s32 *)(p + 0x48);
            *(s8 **)(p + 0x4C) = base + *(s32 *)(*(s32 *)(base + 0x14) + (s32)base + (index - *(s32 *)(base + 0x18)) * 4);
            kind = (*(s8 **)(p + 0x18))[2];
            if (kind == 0 || kind == 2) {
                D_00410640[0]();
            } else {
                D_00410644[0]();
            }
        }
    }
}
