#include "m2c_prelude.h"
s32 func_0021EA20(s32);
s32 *func_0021EA50();
void func_0023C4B0(void *, s32, s32, s32, f32);
void build_render_record_from_timeline(s32, void *, f32);
void load_default_render_state_record();
void pop_render_state_record();
void push_render_state_record();
void set_resource_translation_context();
extern u8 *D_00427A04;
extern s32 D_00427EB8;
extern u8 *D_00428160;
extern s32 D_004282F8, D_004282FC, D_00428300;
extern f32 D_00428304;
extern void func_0023CD50();
extern void func_0023D0E0();
typedef struct Sub {
 f32 timer;
 s32 flags;
 s32 count;
 u8 pad[12];
 u8 *record;
 u8 *owner;
} Sub;
typedef struct Obj {
 u8 pad[0x1C];
 void *func;
 u8 pad2[0x10];
 Sub sub;
} Obj;
void func_0023D3B0(Obj *arg0)
{
    Sub *s;
    s32 *info;
    u8 *ctx;
    s32 count;
    s32 old;
    u8 *o;
    if (*((s32 *)(D_00428160 + 0x892C)) != 0) {
        return;
    }
    s = &arg0->sub;
    info = func_0021EA50(func_0021EA20(s->flags));
    load_default_render_state_record(0);
    if (info[0] & 1) {
        old = s->count;
        count = info[5];
        if (count != old && count > 1) {
            if (count >= 999) {
                if (old == 999)
                    return;
                s->count = 999;
            } else {
                s->count = count;
                s->timer = 0.0f;
            }
        }
    }
    ctx = D_00427A04;
    old = *((s32 *)(ctx + 0x1110));
    D_004282F8 = old;
    D_00428300 = 0x04010000;
    D_004282FC = 0;
    set_resource_translation_context(old, 0x04010000);
    D_00427EB8 = 0;
    push_render_state_record(0);
    load_default_render_state_record(0);
    func_0023C4B0(((u8 *)s) + 12, s->flags, s->count, 1, s->timer);
    if (s->flags & 1)
        pop_render_state_record();
    if (s->record) {
        *((s32 *)(s->record + 4)) ^= 1;
        push_render_state_record(0);
        build_render_record_from_timeline(
            *((s32 *)(*((u8 **)(*((u8 **)(ctx + 0x1114)) + 0x1C)) + (s->flags * 3 + 0x3B) * 4)), s->record,
            s->timer);
        pop_render_state_record();
    }
    if (!(s->flags & 1))
        pop_render_state_record();
    s->timer += D_00428304;
    if (!(info[0] & 1) && !(s->timer < 60.0f)) {
        arg0->func = (func_0023D0E0 == 0) ? (0) : (func_0023D0E0);
        o = s->owner;
        *((void **)(o + 0x1C)) = (func_0023CD50 == 0) ? (0) : (func_0023CD50);
        s->timer = 0.0f;
    }
}
