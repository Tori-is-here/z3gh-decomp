#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Record {
    u8 unknown_00[0x24];
    f32 y;
    u8 unknown_28[0xC];
    f32 top;
    u8 unknown_38[4];
    f32 height;
} Record;

typedef struct Resources {
    u8 unknown_00[0x1C];
    void **timelines;
} Resources;

typedef struct Animation {
    s32 timeline;
    s32 unknown_04;
    s32 frame;
    u8 unknown_0C[0x24];
} Animation;

typedef struct Entry {
    s32 capsule;
    u8 unknown_04[3];
    u8 used;
} Entry;

typedef struct Menu {
    u8 unknown_000[0x20];
    Resources *resources;
    void *textures;
    u8 unknown_028[0x20];
    s32 cursor;
    s32 points;
    s32 level;
    s32 unknown_054;
    s32 total;
    u8 unknown_05C[0x48];
    Animation animations[3];
    u8 unknown_134[0x628];
    Entry entries[11];
} Menu;

typedef struct Scroll {
    s32 time;
    s32 direction;
} Scroll;

typedef struct Task {
    u8 unknown_00[0x30];
    Scroll scroll;
} Task;

typedef struct Timeline {
    u8 unknown_00[0xC];
    void *effect;
} Timeline;

extern Menu *D_0042839C;
extern f32 D_0042803C, D_00427C28, D_00427C2C;
extern s32 g_mode_render_context_reset_word_00427EB8, D_004282FC, D_00428300;
extern void *D_004282F8;
extern Record *acquire_render_record_buffer(void *, f32);
extern void apply_render_effect(void *, f32, f32 *, f32 *, s32);
extern void apply_render_position_vector(f32 *);
extern void enqueue_render_graph_record(Record *, s32);
extern void func_00274580(Task *);
extern void func_00274850(void);
extern void func_00274A50(void);
extern void func_00274F30(void);
extern void func_00275180(Entry *);
extern void load_default_render_state_record(void *);
extern void pop_render_state_record(void);
extern void prepare_and_render_timeline_record(void *, f32);
extern void push_render_state_record(const void *);
extern void queue_gs_scissor_rect(const f32 *, u32);
extern void queue_zbuf_register_update(u32, u32);
extern void render_record_if_active(Record *);
extern void set_resource_translation_context(void *, s32);
extern s32 update_render_state_token_pair(s32, u32);

static inline void use_textures(void *textures, s32 flags)
{
    D_004282F8 = textures;
    D_004282FC = 0;
    D_00428300 = flags;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

static inline void draw_animation(void **timelines, Animation *animation)
{
    prepare_and_render_timeline_record(timelines[animation->timeline], animation->frame * D_0042803C);
}

static inline void draw_frame(Resources *resources)
{
    Record *record = acquire_render_record_buffer(resources->timelines[57], 0.0f);
    f32 rect[4];

    rect[0] = 0.0f;
    rect[1] = record->y + record->top;
    rect[2] = 800.0f;
    rect[3] = record->y + record->height;
    queue_gs_scissor_rect(rect, 0);
    enqueue_render_graph_record(record, 1);
}

static inline void draw_scroll_bar(void)
{
    Record *record;
    f32 step;

    push_render_state_record(NULL);
    record = acquire_render_record_buffer(D_0042839C->resources->timelines[15], 0.0f);
    step = record->height / D_0042839C->total;
    record->y += step * D_0042839C->points;
    record->height /= D_0042839C->total / 9.0f;
    render_record_if_active(record);
    enqueue_render_graph_record(record, 1);
    pop_render_state_record();
}

static inline s32 set_token(void)
{
    s32 token = 0x30000;

    return update_render_state_token_pair(0, token);
}

void func_00275360(Task *task)
{
    Animation *current;
    s32 i;
    s32 token;
    f32 position[4];
    Resources *resources;
    Entry *entry;
    Scroll *scroll;
    Menu *menu;
    Animation *animation;
    s32 used;

    func_00274580(task);
    use_textures(D_0042839C->textures, 0x11401300);
    token = set_token();
    queue_zbuf_register_update(0, 1);
    resources = D_0042839C->resources;
    push_render_state_record(NULL);
    load_default_render_state_record(NULL);
    scroll = &task->scroll;
    scroll->time++;
    vu_clear(position);
    draw_frame(resources);
    push_render_state_record(NULL);
    if (scroll->direction > 0) {
        position[1] = -D_00427C28 * (scroll->time * D_0042803C) / D_00427C2C;
        apply_render_position_vector(position);
        prepare_and_render_timeline_record(resources->timelines[58], 0.0f);
    } else {
        position[1] = D_00427C28 * (scroll->time * D_0042803C) / D_00427C2C;
        apply_render_position_vector(position);
        push_render_state_record(NULL);
        position[1] = -D_00427C28;
        apply_render_position_vector(position);
        prepare_and_render_timeline_record(resources->timelines[58], 0.0f);
        pop_render_state_record();
    }
    push_render_state_record(NULL);
    load_default_render_state_record(NULL);
    menu = D_0042839C;
    current = &menu->animations[2];
    entry = &menu->entries[menu->cursor + 1];
    used = 0;
    push_render_state_record(NULL);
    position[1] = D_00427C28 * D_0042839C->cursor;
    apply_render_position_vector(position);
    if (entry->used != 0)
        used = 1;
    apply_render_effect(((Timeline *)resources->timelines[10])->effect, used, NULL, NULL, 0);
    prepare_and_render_timeline_record(resources->timelines[current->timeline], current->frame * D_0042803C);
    pop_render_state_record();
    prepare_and_render_timeline_record(resources->timelines[57], 0.0f);
    pop_render_state_record();
    push_render_state_record(NULL);
    position[1] = D_00427C28;
    if (scroll->direction < 0) {
        position[1] = -D_00427C28;
        apply_render_position_vector(position);
        position[1] = D_00427C28;
    }
    for (i = 0; i < 11; i++) {
        if (scroll->direction > 0) {
            if (i == 0)
                continue;
        } else {
            if (i == 10)
                continue;
        }
        func_00275180(&D_0042839C->entries[i]);
        apply_render_position_vector(position);
    }
    pop_render_state_record();
    func_00274F30();
    func_00274850();
    func_00274A50();
    pop_render_state_record();
    queue_gs_scissor_rect(NULL, 0);
    prepare_and_render_timeline_record(resources->timelines[1], 0.0f);
    animation = &D_0042839C->animations[0];
    draw_animation(resources->timelines, animation);
    animation->frame++;
    animation = &D_0042839C->animations[1];
    draw_animation(resources->timelines, animation);
    animation->frame++;
    prepare_and_render_timeline_record(resources->timelines[59], 0.0f);
    if (D_0042839C->total >= 10)
        draw_scroll_bar();
    pop_render_state_record();
    queue_zbuf_register_update(0, 0);
    update_render_state_token_pair(0, token);
}
