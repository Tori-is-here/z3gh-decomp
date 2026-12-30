#include "m2c_prelude.h"
s32 func_0021EA20(s32);
void func_0021EA50(s32);
u8 *func_0021EA70(s32);
u8 *func_0021EC40(s32);
u8 *func_0021EC70(s32);
void build_render_record_from_timeline(s32, void *, f32);
void load_default_render_state_record(s32);
void pop_render_state_record(void);
void push_render_state_record(s32);
void set_resource_translation_context(s32,s32);
extern u8 *D_00427A04;
extern s32 D_00427EB8,D_004282F8,D_004282FC,D_00428300;
extern f32 D_00428304;
typedef struct {void *p; u8 pad[96];} Record;
extern Record D_00541F3C[];
void func_00242020(s32 arg0)
{
    f32 goal;
    u8 *base;
    s32 state;
    s32 mode;
    s32 flags;
    f32 value;
    s32 context;
    f32 x;
    s32 old;
    u8 *b;
    u8 *a;
    u8 *c;
    s32 obj;
    f32 step;
    base = D_00427A04;
    obj = func_0021EA20(arg0);
    a = func_0021EC70(obj);
    b = func_0021EA70(obj);
    c = func_0021EC40(obj);
    func_0021EA50(obj);
    context = *((s32 *)(base + 0x1110));
    D_004282F8 = context;
    D_00428300 = 0x04010000;
    D_004282FC = 0;
    state = -1;
    set_resource_translation_context(context, 0x04010000);
    D_00427EB8 = 0;
    mode = *((s32 *)(a + 0x18));
    switch (mode) {
    case 0:
        goal = 0.0f;
        break;

    case 1:
        goal = 50.0f;
        break;

    case 2:
        goal = 100.0f;
        break;
    }

    flags = *((s32 *)c);
    if (flags & 0x80) {
        *((f32 *)(c + 0x2C)) = goal;
        state = 1;
        value = goal;
    } else if (flags & 0x2000) {
        state = 3;
        value = *((f32 *)(c + 0x2C)) + D_00428304;
        *((f32 *)(c + 0x2C)) = value;
    } else {
        old = *((s32 *)(b + 0x18));
        if (old < mode) {
            state = 1;
            switch (old) {
            case 0:
                *((f32 *)(c + 0x2C)) = 0.0f;
                break;

            case 1:
                *((f32 *)(c + 0x2C)) = 50.0f;
                break;

            case 2:
                *((f32 *)(c + 0x2C)) = 100.0f;
                break;
            }

        } else if (old > mode) {
            state = 2;
            switch (old) {
            case 0:
                *((f32 *)(c + 0x2C)) = 0.0f;
                break;

            case 1:
                *((f32 *)(c + 0x2C)) = 50.0f;
                break;

            case 2:
                *((f32 *)(c + 0x2C)) = 100.0f;
                break;
            }
        }
        x = *((f32 *)(c + 0x2C));
        if (x < goal) {
            state = 1;
            step = x + D_00428304;
            *((f32 *)(c + 0x2C)) = step;
            if (!(step <= goal))
                *((f32 *)(c + 0x2C)) = goal;
            value = *((f32 *)(c + 0x2C));
        } else if (!(x <= goal)) {
            state = 2;
            step = (*((f32 *)(c + 0x2C)) -= D_00428304);
            if (step < goal)
                *((f32 *)(c + 0x2C)) = goal;
            value = 100.0f - *((f32 *)(c + 0x2C));
        }
    }
    if (state != -1) {
        push_render_state_record(0);
        load_default_render_state_record(0);
        build_render_record_from_timeline((*((s32 **)((*((u8 **)(base + 0x1114))) + 0x1C)))[(state + 0x2C) + (arg0 * 4)], D_00541F3C[arg0].p, value);
        pop_render_state_record();
    }
    *((s32 *)(((u8 *)D_00541F3C[arg0].p) + 4)) |= 0x18;
}
