#include "results_panel_task.h"

s32 func_0021EA90(s32);
s32 func_0025E760(s32, s32);

void func_00258E20(PanelState *arg0)
{
    s32 v;
    s32 a1;
    u8 *r;
    s32 i;
    u8 *s3x = ((u8 *)arg0->render_task) + 0x30;
    for (i = 0; i < 2; i++) {
        v = func_0021EA90(arg0->characters[i]);
        if (v == -1)
            v = 2;
        if (find_character_animation_scale_key_index(arg0->characters[0]) & 1)
            a1 = (find_character_animation_scale_key_index(arg0->characters[i]) & 1) * 2 + 0xA2;
        else
            a1 = (find_character_animation_scale_key_index(arg0->characters[i]) & 1) * 2 + 0xA1;
        r = (u8 *)func_0025E760(*((s32 *)(s3x + 4)), a1);
        if (r != 0)
            set_render_record_value((Node *)r, 0, v);
    }
}
