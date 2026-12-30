#include "m2c_prelude.h"

typedef struct { u8 *p; s32 v; } Msg;

void func_00145710(u8 *);
void func_0024B710(s32, Msg);
s32 query_character_animation_action_eligibility(u8 *);

void begin_character_animation_transition_status(u8 *arg0)
{
    s32 v;
    if (*((s32 *)(arg0 + 0x1CF0)) >= 0)
        return;
    {
        Msg a;
        a.p = arg0;
        a.v = 5;
        func_0024B710(-1, a);
        if (*((s16 *)(arg0 + 0x13A4)) > -1) {
            if (*((s32 *)(arg0 + 0x13B4)) <= 0) {
                Msg b;
                u8 *t;
                b.p = arg0;
                b.v = 6;
                func_0024B710(-1, b);
                *((s32 *)(arg0 + 0x1864)) = 0xBF800000;
                t = arg0 + 0x1AA0;
                if (*((s32 *)(arg0 + 0x1AA4)) > 0) {
                    func_00145710(t);
                    *((s32 *)(t + 4)) = 0;
                }
                *((s32 *)(arg0 + 0x1CF0)) = -1;
                return;
            }
            v = *((s32 *)(arg0 + 0x13B4));
        } else if (query_character_animation_action_eligibility(arg0) != 0) {
            Msg c;
            u8 *t;
            c.p = arg0;
            c.v = 6;
            func_0024B710(-1, c);
            *((s32 *)(arg0 + 0x1864)) = 0xBF800000;
            t = arg0 + 0x1AA0;
            if (*((s32 *)(arg0 + 0x1AA4)) > 0) {
                func_00145710(t);
                *((s32 *)(t + 4)) = 0;
            }
            *((s32 *)(arg0 + 0x1CF0)) = -1;
            return;
        } else {
            v = 1;
        }
        *((s32 *)(arg0 + 0x1CF0)) = v;
    }
}
