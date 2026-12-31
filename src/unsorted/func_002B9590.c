#include "m2c_prelude.h"

typedef struct Track {
    s32 index;
    s32 unknown_04;
    s32 tick;
    s32 is_hidden;
    s32 other;
    u8 unknown_14[0x1C];
} Track;

typedef struct Page {
    s32 first;
    s32 cursor;
    s16 actions[9];
    s16 count;
} Page;

typedef struct Menu {
    u8 unknown_00[8];
    u8 *textures;
    s32 unknown_0C;
    s32 side;
    u8 unknown_14[8];
    s32 character;
    s32 unknown_20;
    s32 page;
    s32 unknown_28;
    u8 *owned;
    u8 unknown_30[0x1C];
    Page pages[1];
    u8 unknown_68[0xA4];
    Track tracks[4];
} Menu;

typedef struct Timeline {
    u8 unknown_00[0xC];
    void *effect;
} Timeline;

typedef struct Layout {
    u8 unknown_00[0x1C];
    Timeline **timelines;
} Layout;

typedef struct Work {
    u8 unknown_00[0x10];
    Layout *layout;
    u8 *textures;
    u8 unknown_18[0x24];
    s32 texture_flags;
} Work;

typedef struct Record {
    u8 unknown_00[0x18];
    s16 texture;
    u8 unknown_1A[0x16];
    f32 left, top, right, bottom;
    u8 unknown_40[0x10];
    f32 color[4];
} Record;

extern Work *g_mode_reset_word_004284C8;
extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern f32 D_0042803C;
extern s8 D_0040E450[];
extern void set_resource_translation_context(u8 *, s32);
extern void push_render_state_record(void *);
extern void push_render_state_mask(s32, s32);
extern void apply_render_effect(void *, f32, s32, s32, s32);
extern void prepare_and_render_timeline_record(void *, f32);
extern s32 func_002B8D60(Menu *, s32);
extern s32 func_002B80E0(s32);
extern void pop_render_state_record(void);
extern void pop_render_state_mask(void);
extern Record *acquire_render_record_buffer(void *, f32);
extern void func_002B9440(Record *, u8 *, s32, s32);
extern void render_record_if_active();
extern void enqueue_render_graph_record(Record *, s32);

static inline void use_textures(u8 *textures, s32 flags)
{
    D_004282F8 = textures;
    D_00428300 = flags;
    D_004282FC = 0;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

void func_002B9590(Menu *menu)
{
    Layout *layout = g_mode_reset_word_004284C8->layout;
    Track *track;
    Page *page;
    Record *record;
    s32 flags;
    s32 frame;
    s32 cursor;
    s32 action;
    s32 i;
    f32 alpha;

    push_render_state_record(0);
    push_render_state_mask(0, 0);
    track = &menu->tracks[0];
    if (track->is_hidden == 0) {
        page = &menu->pages[menu->page];
        flags = (menu->side >> 1) << 12;
        use_textures(g_mode_reset_word_004284C8->textures,
                     g_mode_reset_word_004284C8->texture_flags + 0x500 + flags);
        push_render_state_record(0);
        apply_render_effect(layout->timelines[track->index]->effect, (f32)track->tick * D_0042803C, 0, 0, 0);
        prepare_and_render_timeline_record(layout->timelines[track->other], (f32)track->tick * D_0042803C);
        prepare_and_render_timeline_record(layout->timelines[10], (f32)menu->page);
        cursor = page->cursor;
        frame = 0;
        push_render_state_record(0);
        if (func_002B8D60(menu, page->actions[cursor]) != 0)
            frame = 1;
        else if (func_002B80E0(page->actions[cursor]) == 0)
            frame = 2;
        apply_render_effect(layout->timelines[62]->effect, (f32)frame, 0, 0, 0);
        prepare_and_render_timeline_record(layout->timelines[61], (f32)cursor);
        pop_render_state_record();
        prepare_and_render_timeline_record(layout->timelines[menu->tracks[2].index],
                                           (f32)menu->tracks[2].tick * D_0042803C);
        prepare_and_render_timeline_record(layout->timelines[menu->tracks[3].index],
                                           (f32)menu->tracks[3].tick * D_0042803C);
        action = page->actions[page->cursor];
        if (action > 0)
            prepare_and_render_timeline_record(layout->timelines[65], (f32)(menu->owned[action] - 1));
        prepare_and_render_timeline_record(layout->timelines[D_0040E450[menu->character]], 0.0f);
        use_textures(menu->textures, g_mode_reset_word_004284C8->texture_flags + flags);
        for (i = 0; i < 9; i++) {
            action = page->actions[i];
            if (action <= 0)
                break;
            alpha = 1.0f;
            switch (func_002B8D60(menu, action)) {
            case 0:
                break;
            case 1:
                alpha *= 0.5f;
                break;
            case 2:
                alpha *= 0.5f;
                break;
            case 3:
                alpha *= 0.5f;
                break;
            }
            record = acquire_render_record_buffer(layout->timelines[61], (f32)i);
            record->texture = action;
            record->color[0] = 1.0f;
            record->color[1] = 1.0f;
            record->color[2] = 1.0f;
            record->color[3] = alpha;
            func_002B9440(record, menu->textures, action, 0xC);
            record->right *= 0.8f;
            record->top *= 0.9f;
            record->bottom *= 0.9f;
            render_record_if_active();
            enqueue_render_graph_record(record, 1);
        }
        pop_render_state_record();
    }
    pop_render_state_mask();
    pop_render_state_record();
}
