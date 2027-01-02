#include "m2c_prelude.h"

typedef struct Record {
    u8 unknown_00[0x18];
    s16 frame;
} Record;

typedef struct Timeline {
    u8 unknown_00[0xC];
    void *effect;
} Timeline;

typedef struct Resources {
    u8 unknown_00[0x1C];
    Timeline **timelines;
} Resources;

typedef struct Animation {
    s32 timeline;
    s32 unknown_04;
    s32 frame;
    s32 done;
    u8 unknown_10[0x20];
} Animation;

typedef struct Capsule {
    u8 unknown_00[8];
    u8 level;
    u8 unknown_09[2];
    u8 flags;
    u8 unknown_0C[0x1C];
} Capsule;

typedef struct Scene {
    u8 unknown_00[0x30];
    Resources *resources;
    void *icons, *panels, *texts;
    u8 unknown_40[8];
    s32 state;
    s32 unknown_4C;
    s32 capsule;
    s32 texture_flags;
    s32 owned;
    s32 selected;
    s16 unknown_60;
    Animation animations[2];
} Scene;

extern Scene *g_mode_reset_word_004283C0;
extern Capsule g_character_action_metadata_records[];
extern f32 D_0042803C;
extern s32 g_mode_render_context_reset_word_00427EB8, D_004282FC, D_00428300;
extern void *D_004282F8;
extern Record *acquire_render_record_buffer(void *, f32);
extern void apply_render_effect(void *, f32, f32 *, f32 *, s32);
extern void enqueue_render_graph_record(Record *, s32);
extern void load_default_render_state_record(void *);
extern void pop_render_state_record(void);
extern void prepare_and_render_timeline_record(void *, f32);
extern void push_render_state_record(const void *);
extern void queue_zbuf_register_update(u32, u32);
extern void render_record_if_active(Record *);
extern void set_resource_translation_context(void *, s32);
extern s32 update_render_state_token_pair(s32, u32);
extern u8 *D_004282C0;

/* Static in the original: the caller relies on the registers that it leaves alone. */
static void func_002881E0(u8 *arg0, u8 *arg1, s32 arg2, s32 arg3)
{
    f32 width, height;
    s32 *table;
    table = (s32 *)*(s32 *)(arg1 + 0x14);
    table = (s32 *)((u8 *)table + (s32)arg1);
    arg1 += table[arg2 - *(s32 *)(arg1 + 0x18)];
    width = (f32)*(s16 *)(arg1 + 0x10);
    height = (f32)*(s16 *)(arg1 + 0x12);
    if (arg3 & 1) {
        *(f32 *)(arg0 + 0x34) = 0.0f;
        *(f32 *)(arg0 + 0x3C) = height * *(f32 *)(D_004282C0 + 0x3C);
    } else if (arg3 & 2) {
        *(f32 *)(arg0 + 0x34) = -height * *(f32 *)(D_004282C0 + 0x3C);
        *(f32 *)(arg0 + 0x3C) = 0.0f;
    } else {
        *(f32 *)(arg0 + 0x34) = (-height / 2.0f) * *(f32 *)(D_004282C0 + 0x3C);
        *(f32 *)(arg0 + 0x3C) = (height / 2.0f) * *(f32 *)(D_004282C0 + 0x3C);
    }
    if (arg3 & 8) {
        *(f32 *)(arg0 + 0x30) = 0.0f;
        *(f32 *)(arg0 + 0x38) = width * *(f32 *)(D_004282C0 + 0x38);
    } else if (arg3 & 0x10) {
        *(f32 *)(arg0 + 0x30) = -width * *(f32 *)(D_004282C0 + 0x38);
        *(f32 *)(arg0 + 0x38) = 0.0f;
    } else {
        *(f32 *)(arg0 + 0x30) = (-width / 2.0f) * *(f32 *)(D_004282C0 + 0x38);
        *(f32 *)(arg0 + 0x38) = (width / 2.0f) * *(f32 *)(D_004282C0 + 0x38);
    }
    *(s32 *)(arg0 + 0x40) = 0;
    *(s32 *)(arg0 + 0x44) = 0;
    *(f32 *)(arg0 + 0x48) = width;
    *(f32 *)(arg0 + 0x4C) = height;
}

static inline void use_textures(void *textures, s32 flags)
{
    D_004282F8 = textures;
    D_004282FC = 0;
    D_00428300 = flags;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

static inline void use_panels(void)
{
    void *textures = g_mode_reset_word_004283C0->panels;
    s32 flags = g_mode_reset_word_004283C0->texture_flags + 0xF00;

    use_textures(textures, flags);
}

static inline void use_icons(void)
{
    void *textures = g_mode_reset_word_004283C0->icons;
    s32 flags = g_mode_reset_word_004283C0->texture_flags + 0x500;

    use_textures(textures, flags);
}

static inline void draw_text(Timeline *timeline, void *textures, s32 frame, s32 flags)
{
    Record *record = acquire_render_record_buffer(timeline, 0.0f);

    record->frame = frame;
    func_002881E0((u8 *)record, textures, record->frame, flags);
    render_record_if_active(record);
    enqueue_render_graph_record(record, 1);
}

void func_00288330(void)
{
    Resources *resources;
    s32 token;
    s32 panel;
    s32 first_shown;
    s32 name_shown;
    s32 third_shown;
    s32 level_shown;
    s32 fourth_shown;
    void *texts;
    s32 second_shown;
    Animation *animation;
    Capsule *capsule;
    s32 fifth_shown;
    s32 sixth_shown;
    s32 level;

    queue_zbuf_register_update(0, 1);
    token = update_render_state_token_pair(0, 0x30000);
    resources = g_mode_reset_word_004283C0->resources;
    animation = &g_mode_reset_word_004283C0->animations[0];
    push_render_state_record(NULL);
    load_default_render_state_record(NULL);
    push_render_state_record(NULL);
    apply_render_effect(resources->timelines[animation->timeline]->effect, animation->frame * D_0042803C, NULL,
                        NULL, 0);
    if (g_mode_reset_word_004283C0->owned != 0) {
        level_shown = g_mode_reset_word_004283C0->selected;
        panel = !level_shown;
        first_shown = level_shown;
        second_shown = first_shown;
        name_shown = second_shown;
        third_shown = name_shown;
        fourth_shown = third_shown;
        fifth_shown = panel;
        sixth_shown = panel;
    } else {
        fifth_shown = g_mode_reset_word_004283C0->selected;
        panel = fifth_shown != 0;
        sixth_shown = fifth_shown;
        level_shown = !fifth_shown;
        first_shown = level_shown;
        second_shown = first_shown;
        name_shown = second_shown;
        third_shown = name_shown;
        fourth_shown = third_shown;
    }
    if (g_mode_reset_word_004283C0->state < 3 || g_mode_reset_word_004283C0->state > 7) {
        level_shown = 0;
        first_shown = 0;
        second_shown = 0;
        name_shown = 0;
        third_shown = 0;
        fourth_shown = 0;
        fifth_shown = 0;
        sixth_shown = 0;
    }
    capsule = &g_character_action_metadata_records[g_mode_reset_word_004283C0->capsule];
    if ((capsule->level & 7) <= 0)
        level_shown = 0;
    else
        level = capsule->level & 7;
    if (capsule->flags & 1)
        first_shown = 0;
    if (!(capsule->flags & 8))
        second_shown = 0;
    use_panels();
    prepare_and_render_timeline_record(resources->timelines[panel], 0.0f);
    use_icons();
    if (first_shown != 0)
        prepare_and_render_timeline_record(resources->timelines[8], 0.0f);
    if (level_shown != 0)
        prepare_and_render_timeline_record(resources->timelines[7], level - 1);
    if (second_shown)
        prepare_and_render_timeline_record(resources->timelines[9], 0.0f);
    texts = g_mode_reset_word_004283C0->texts;
    use_textures(texts, g_mode_reset_word_004283C0->texture_flags);
    if (name_shown)
        draw_text(resources->timelines[15], texts, 0, 0x24);
    if (third_shown)
        draw_text(resources->timelines[17], texts, 2, 9);
    if (fourth_shown)
        draw_text(resources->timelines[16], texts, 3, 9);
    if (fifth_shown)
        draw_text(resources->timelines[18], texts, 1, 9);
    if (sixth_shown)
        draw_text(resources->timelines[19], texts, 4, 9);
    pop_render_state_record();
    use_icons();
    animation = &g_mode_reset_word_004283C0->animations[1];
    if (g_mode_reset_word_004283C0->unknown_60 != 0 && animation->done == 0)
        prepare_and_render_timeline_record(resources->timelines[animation->timeline], animation->frame * D_0042803C);
    pop_render_state_record();
    update_render_state_token_pair(0, token);
    queue_zbuf_register_update(0, 0);
}
