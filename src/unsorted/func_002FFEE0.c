#include "m2c_prelude.h"
typedef void (*Callback)(void *);
typedef struct Panel {
    void *animation;
    void *parts[36];
    u8 unknown_94[0x2C];
    f32 time;
    s16 state;
    u16 part_ids[36];
} Panel;
typedef struct Task { u8 unknown_00[0x1C]; Callback next; u8 unknown_20[0x10]; Panel *panel; } Task;
typedef struct Resources { u8 unknown_00[0xC]; void *data; } Resources;
extern Resources *D_00428550;
extern void *D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern s32 D_00427EB8;
extern f32 D_0042803C;
extern void func_00134600(f32 *, s32);
extern void set_resource_translation_context(void *, s32);
extern void advance_render_animation_node(void *, f32);
extern void collect_render_queue_records(void *);
extern void append_render_queue_record(void *);
extern void flush_render_queue_records(void);
extern void func_002FFD10(void *);
static inline void select_resources(void *data, s32 base)
{
    D_004282F8 = data;
    D_00428300 = base;
    D_004282FC = 0;
    set_resource_translation_context(data, base);
    D_00427EB8 = 0;
}
static inline Callback check_callback(Callback callback)
{
    return callback == 0 ? 0 : callback;
}
void func_002FFEE0(Task *task)
{
    Panel *panel = task->panel;
    Resources *resources = D_00428550;
    void *animation;
    s32 i;

    func_00134600(0, 0);
    select_resources(resources->data, 0x6000);
    select_resources(D_00428550->data, 0x6000);
    animation = panel->animation;
    if (animation != 0) {
        advance_render_animation_node(animation, 1.0f);
        collect_render_queue_records(animation);
    }
    if (panel->state == 2) {
        for (i = 0; i < 36; i++) {
            if (panel->part_ids[i] != 0xFFFF)
                append_render_queue_record(panel->parts[i]);
        }
    }
    flush_render_queue_records();
    panel->time -= D_0042803C;
    if (panel->time > 0.0f)
        return;
    panel->state = 2;
    task->next = check_callback(func_002FFD10);
}
