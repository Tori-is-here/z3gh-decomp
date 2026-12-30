#include "m2c_prelude.h"

void advance_render_animation_node(s32, float);
void set_resource_translation_context(s32, s32);
typedef struct { s32 a, b, c, d; } E16;
extern E16 *D_00410610[];
extern u8 *D_00427A04;
extern s32 D_00427EB8;
extern u8 *D_00428160;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern s32 D_0057E804[];
extern s32 D_0057E80C[];
extern s32 D_0057E850[];
extern s32 D_0057E854[];
extern s32 D_0057E858[];
extern s32 D_0057E85C[];
#define D_0057E804 (*D_0057E804)
#define D_0057E80C (*D_0057E80C)
#define D_0057E850 (*D_0057E850)
#define D_0057E854 (*D_0057E854)
#define D_0057E858 (*D_0057E858)
#define D_0057E85C (*D_0057E85C)

typedef struct {
    s8 pad_0[0x10EC];
    s32 unk_10EC;
    s32 unk_10F0;
    s8 pad_10F4[0x1C];
    s32 unk_1110;
} S_temp_s2;

void func_002F3920(void)
{
    S_temp_s2 *temp_s2;
    s32 var_s1;
    s32 var_s0;
    s32 t;
    temp_s2 = (S_temp_s2 *)D_00427A04;
    var_s1 = 0;
    if (*((s32 *)(D_00428160 + 0x892C)) != 0)
        return;
    if (D_0057E804 == 0)
        return;
    if (D_0057E80C != 0 && D_0057E858 != 0) {
        t = temp_s2->unk_10F0;
        D_004282F8 = t;
        D_00428300 = 0x04001000;
        D_004282FC = 0;
        set_resource_translation_context(t, 0x04001000);
        D_00427EB8 = 0;
        advance_render_animation_node(D_0057E858, 1.0f);
    }
    if (D_0057E85C != 0) {
        switch (D_00410610[D_0057E850][D_0057E854].a) {
        case 0:
            var_s1 = temp_s2->unk_10EC;
            var_s0 = 0x04000000;
            break;

        case 1:
            var_s1 = temp_s2->unk_1110;
            var_s0 = 0x04010000;
            break;

        case 2:
            var_s1 = temp_s2->unk_10F0;
            var_s0 = 0x04001000;
            break;
        }

        D_004282F8 = var_s1;
        D_004282FC = 0;
        D_00428300 = var_s0;
        set_resource_translation_context(var_s1, var_s0);
        D_00427EB8 = 0;
        advance_render_animation_node(D_0057E85C, 1.0f);
    }
}
