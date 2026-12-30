#include "m2c_prelude.h"
s32 func_0021EA20(s32);
s32 func_0021EA50(s32);
typedef struct GalleryGlyph GalleryGlyph;
void func_0023C4B0(GalleryGlyph **,s32,s32,s32,f32);
void build_render_record_from_timeline(const void *,void *,f32);
void load_default_render_state_record(s32);
void pop_render_state_record(void);
void push_render_state_record(s32);
void retire_tcb_record(void *);
void set_resource_translation_context(u8 *,s32);
extern u8 *D_00427A04;
extern s32 D_00427EB8;
extern u8 *D_00428160;
extern u8 *D_004282F8;
extern s32 D_004282FC,D_00428300;
extern f32 D_00428304;
extern void func_0023CE50(void *);
typedef struct Obj Obj;
extern void func_0023D3B0(Obj *);
typedef struct State {
 f32 time;
 s32 flags;
 s32 index;
 GalleryGlyph *data[3];
 u8 *record;
 u8 *child;
} State;
void func_0023D0E0(u8 *arg0)
{
    State *s;
    u8 *result;
    u8 *base;
    u8 *child;
    s32 n;
    u8 *resource;
    void *callback;
    if (*((s32 *)(D_00428160 + 0x892C)) != 0) {
        return;
    }
    s = (State *)(arg0 + 0x30);
    result = (u8 *)func_0021EA50(func_0021EA20(*((s32 *)(arg0 + 0x34))));
    s->time += D_00428304;
    if (*((s32 *)result) & 1 && (n = *((s32 *)(result + 0x14))) > 1 && n != s->index) {
        if (func_0023D3B0 == 0)
            callback = 0;
        else
            callback = func_0023D3B0;
        *((void **)(arg0 + 0x1C)) = callback;
        child = s->child;
        if (func_0023CE50 == 0)
            callback = 0;
        else
            callback = func_0023CE50;
        *((void **)(child + 0x1C)) = callback;
        s->time = 0.0f;
        base = D_00427A04;
        resource = *((u8 **)(base + 0x1110));
        D_004282F8 = resource;
        D_00428300 = 0x04010000;
        D_004282FC = 0;
        set_resource_translation_context(resource, 0x04010000);
        D_00427EB8 = 0;
        push_render_state_record(0);
        load_default_render_state_record(0);
        func_0023C4B0(s->data, s->flags, s->index, 1, s->time);
        if (s->flags & 1) {
            pop_render_state_record();
        }
        if (s->record) {
            *((s32 *)(s->record + 4)) ^= 1;
            push_render_state_record(0);
            build_render_record_from_timeline(
                *((void **)(*((u8 **)(*((u8 **)(base + 0x1114)) + 0x1C)) + (s->flags * 3 + 0x3B) * 4)),
                s->record, s->time);
            pop_render_state_record();
        }
        if (!(s->flags & 1)) {
            pop_render_state_record();
        }
        return;
    }
    base = D_00427A04;
    resource = *((u8 **)(base + 0x1110));
    D_004282F8 = resource;
    D_00428300 = 0x04010000;
    D_004282FC = 0;
    set_resource_translation_context(resource, 0x04010000);
    D_00427EB8 = 0;
    push_render_state_record(0);
    load_default_render_state_record(0);
    func_0023C4B0(s->data, s->flags, s->index, 2, s->time);
    if (s->flags & 1) {
        pop_render_state_record();
    }
    if (s->record) {
        *((s32 *)(s->record + 4)) ^= 1;
        push_render_state_record(0);
        build_render_record_from_timeline(
            *((void **)(*((u8 **)(*((u8 **)(base + 0x1114)) + 0x1C)) + (s->flags * 3 + 0x3C) * 4)), s->record,
            s->time);
        pop_render_state_record();
    }
    if (!(s->flags & 1)) {
        pop_render_state_record();
    }
    if (!(s->time < 7.0f)) {
        retire_tcb_record(arg0);
    }
}
