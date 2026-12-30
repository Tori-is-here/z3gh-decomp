#include "m2c_prelude.h"

typedef struct Resource { s32 count10[4]; s32 unknown_10; s32 unknown_14; s32 unknown_18; } Resource;
typedef struct Record { u8 unknown_00[8]; u8 *textures; Resource *resource; s32 palette; s32 flags; u8 unknown_18[8]; void **first; void **second; } Record;
typedef struct Arguments { f32 x, y, z, unknown_0C; s32 node; s32 record; } Arguments;
typedef struct Task { s32 *owner; u8 unknown_04[12]; void *callback; u8 unknown_14[0x1C]; f32 time; } Task;
extern Record D_005713F0[][4];
extern s32 D_004284C4, D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern u8 *D_004282F8;
extern void set_render_runtime_word_00231E00(s32);
extern void set_resource_translation_context(u8 *, s32);
extern void push_render_state_record(const void *);
extern void pop_render_state_record(void);
extern void advance_render_animation_node(void *, f32);
extern void collect_render_queue_records(void *);
extern void flush_render_queue_records(void);
extern void apply_render_position_vector(f32 *);
static inline void use_textures(u8 *textures, s32 palette, s32 flags)
{
    D_004282F8 = textures;
    D_004282FC = palette;
    D_00428300 = flags;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = palette;
}
static inline void apply_position(f32 x, f32 y, f32 z)
{
    f32 position[4] = {0};
    position[0] = x;
    position[1] = y;
    position[2] = z;
    apply_render_position_vector(position);
}
s32 func_002B6990(Task *task, u8 *script)
{
    Arguments *arguments = *(Arguments **)(script + 0x2C);
    Record *record = &D_005713F0[*task->owner][arguments->record];
    f32 z = arguments->z;
    f32 y = arguments->y;
    s32 node = arguments->node;
    f32 x = arguments->x;
    s32 i;
    set_render_runtime_word_00231E00(D_004284C4);
    use_textures(record->textures, record->palette, record->flags);
    push_render_state_record(0);
    if (node == -1) {
        for (i = 0; i < record->resource->unknown_18; i++) {
            push_render_state_record(0);
            advance_render_animation_node(record->second[i], 1.0f);
            pop_render_state_record();
            collect_render_queue_records(record->second[i]);
        }
    } else {
        push_render_state_record(0);
        apply_position(z, y, x);
        advance_render_animation_node(record->second[node], 1.0f);
        pop_render_state_record();
        collect_render_queue_records(record->second[node]);
    }
    pop_render_state_record();
    flush_render_queue_records();
    if (task->time <= -2.0f)
        return 3;
    if (task->time <= 0.0f) {
        task->callback = 0;
        return 1;
    }
    task->time -= 1.0f;
    return 3;
}
