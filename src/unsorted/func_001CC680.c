#include "m2c_prelude.h"

extern void dispatch_character_action_callback(s32, void *);
extern s32 test_character_animation_event_condition(void *, s32, s32);
extern s16 D_004208A0[];
extern void *g_render_data_base;
extern s32 D_00428168;
extern s32 D_0042816C;
extern void func_001B27F0();
extern void func_001B2B00();
typedef struct Character { s8 pad[0x1CFC]; s32 id; s8 pad2[0x1E8]; s32 value; } Character;

s32 func_001CC680(void *arg0, s32 *arg1)
{
    struct {
        s32 a, b, c, d;
        void (*e)();
        void (*f)();
    } sp50;
    void *temp_s0;
    Character *temp_s2;
    s16 *var_s1;
    temp_s0 = g_render_data_base;
    temp_s2 = *(void **)((s8 *)temp_s0 + 0x8974);
    D_00428168 = -1;
    D_0042816C = 0;
    *arg1 = 0;
    var_s1 = D_004208A0;
    while (*var_s1 != -1) {
        if (temp_s2->id == *var_s1 &&
            test_character_animation_event_condition(temp_s2, var_s1[1], 2) != 0) {
            sp50.a = *(s32 *)((s8 *)temp_s0 + 0x8974);
            sp50.b = *(s32 *)((s8 *)temp_s0 + 0x8978);
            sp50.c = temp_s2->value;
            sp50.d = 10;
            sp50.e = func_001B2B00;
            sp50.f = func_001B27F0;
            *(s16 *)((s8 *)temp_s0 + 0x8984) = 0;
            dispatch_character_action_callback(4, &sp50);
            D_00428168 = 0;
            D_0042816C = var_s1[1];
            *arg1 = 1;
            break;
        }
        var_s1 += 2;
    }
    return 1;
}
