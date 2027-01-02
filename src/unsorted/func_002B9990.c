#include "m2c_prelude.h"

typedef struct Selection {
    s32 count;
    s32 actions[7];
} Selection;
typedef struct Page {
    s32 first;
    s32 cursor;
    s16 actions[9];
    s16 count;
} Page;
typedef struct Animation {
    s32 kind;
    s32 unknown_04;
    s32 frame;
    s32 unknown_0C;
    s32 label;
    u8 unknown_14[0x1C];
} Animation;
typedef struct Menu {
    u8 unknown_000[8];
    u8 *textures;
    s32 state;
    s32 mode;
    s32 is_closing;
    s32 player;
    s32 character;
    s32 cost;
    s32 page;
    s32 unknown_028;
    u8 *owned;
    s32 equipped[7];
    Page pages[4];
    Selection selection;
    Animation animations[5];
} Menu;
typedef struct Timeline {
    u8 unknown_00[0xC];
    void *effect;
} Timeline;
typedef struct Layout {
    u8 unknown_00[0x1C];
    Timeline **timelines;
} Layout;
typedef struct Scene {
    u8 unknown_00[0x10];
    Layout *layout;
    u8 *textures;
    u8 unknown_18[0x24];
    s32 texture_flags;
} Scene;
typedef struct Action {
    s64 users;
    u8 cost;
    u8 unknown_09;
    u8 page;
    u8 shops;
    u8 unknown_0C[0x1C];
} Action;
typedef struct Record {
    u8 unknown_00[0x18];
    s16 texture;
    u8 unknown_1A[6];
    f32 x;
    f32 y;
    u8 unknown_28[8];
    f32 left;
    f32 top;
    f32 right;
    f32 bottom;
} Record;
typedef struct Position {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Position;
typedef struct Bytes {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} Bytes;
typedef struct Color {
    f32 r;
    f32 g;
    f32 b;
    f32 a;
    Bytes fog;
    s32 is_set;
    s32 unknown_18[2];
} Color;
extern Scene *g_mode_reset_word_004284C8;
extern Action g_character_action_metadata_records[];
extern u8 *D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern s32 g_mode_render_context_reset_word_00427EB8;
extern f32 D_0042803C;
extern f32 D_00427CEC;
extern f32 D_00427CF0;
extern f32 D_00427CF4;
extern f32 D_00427CF8;
extern f32 D_00427CFC;
extern f32 D_00427D00;
extern f32 D_00427D04;
extern f32 D_00427D08;
extern f32 D_00427D0C;
extern f32 D_00427D10;
extern void *memcpy(void *, const void *, u32);
extern void set_resource_translation_context(u8 *, s32);
extern void push_render_state_record(void *);
extern void push_render_state_mask(s32, s32);
extern void pop_render_state_record(void);
extern void pop_render_state_mask(void);
extern void apply_render_color_record(Color *);
extern void apply_render_position_vector(Position *);
extern void apply_render_effect(void *, f32, s32, s32, s32);
extern void prepare_and_render_timeline_record(void *, f32);
extern Record *acquire_render_record_buffer(void *, f32);
extern void render_record_if_active();
extern void enqueue_render_graph_record(Record *, s32);
extern s8 D_0046A5B1[];
extern s8 D_0046A5CA[];
extern void func_002B9440(Record *, u8 *, s32, s32);

static s32 func_002B80E0(s32 number)
{
    switch (D_0046A5B1[0]) {
    case 1:
        if (!((&g_character_action_metadata_records[number])->shops & 0x40))
            return 0;
        break;

    case 2:
        if (!((&g_character_action_metadata_records[number])->shops & 0x80))
            return 0;
        break;

    case 3:
        if (((!((&g_character_action_metadata_records[number])->shops & 0x10)) && (D_0046A5CA[0] != 3))
                ? (1)
                : (0)) {
            return 0;
        }
        break;

    case 0:

    case 4:

    case 5:

    case 6:

    default:
        break;
    }

    return 1;
}

static inline void use_textures(s32 flags, u8 *textures)
{
    D_004282F8 = textures;
    D_004282FC = 0;
    D_00428300 = flags;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

static inline s32 selected_action(Menu *menu)
{
    s32 i;
    Selection *selection;
    s32 total;
    s32 j;
    menu = menu;
    selection = &menu->selection;
    i = 0;
    for (; i < selection->count; i++) {
        Selection *list = &menu->selection;
        total = 0;
        for (j = 0; j < selection->count; j++) {
            if (j > i)
                break;
            total += g_character_action_metadata_records[list->actions[j]].cost & 7;
        }

        if (menu->cost == total)
            return selection->actions[i];
    }

    return -1;
}

static inline s32 is_free(Menu *menu, s32 action)
{
    s32 i = 0;
    for (; i < 7; i++) {
        if (menu->equipped[i] <= 0)
            break;
        if (menu->equipped[i] == action)
            return 0;
    }

    return 1;
}

static inline void clear_color(Color *color)
{
    s32 none;
    Bytes fog;
    none = 0;
    color->r = (color->g = (color->b = (color->a = 1.0f)));
    memcpy(&fog, &none, 4);
    color->fog = fog;
    color->is_set = 1;
}

void func_002B9990(Menu *menu)
{
    s32 total_cost;
    s32 is_found;
    s32 page;
    Animation *animation;
    Record *record;
    s32 flags;
    Layout *layout;
    s32 number;
    u32 text_flags;
    Selection *selection;
    s32 i;
    s8 frame;
    layout = g_mode_reset_word_004284C8->layout;
    push_render_state_record(0);
    push_render_state_mask(0, 0);
    if (menu->state == 6) {
        Color color;
        clear_color(&color);
        color.r = 0.6f;
        color.g = 0.6f;
        color.b = 0.6f;
        color.a = 1.0f;
        apply_render_color_record(&color);
    } else if (menu->is_closing && (menu->state != 5)) {
        Color color;
        clear_color(&color);
        color.r = 0.6f;
        color.g = 0.6f;
        color.b = 0.6f;
        color.a = 1.0f;
        apply_render_color_record(&color);
    }
    animation = &menu->animations[0];
    if (!(&menu->animations[0])->unknown_0C) {
        s32 temp5;
        Position position;
        flags = (g_mode_reset_word_004284C8->texture_flags + 0x500) + ((menu->mode >> 1) << 12);
        temp5 = 1;
        text_flags = ((menu->mode >> temp5) << 12) + g_mode_reset_word_004284C8->texture_flags;
        use_textures(flags, g_mode_reset_word_004284C8->textures);
        record =
            acquire_render_record_buffer(layout->timelines[animation->kind], animation->frame * D_0042803C);
        render_record_if_active(record);
        enqueue_render_graph_record(record, 1);
        selection = &menu->selection;
        push_render_state_record(0);
        position.x = D_00427CEC;
        position.y = D_00427CF0;
        position.z = 0.0f;
        position.w = 1.0f;
        apply_render_position_vector(&position);
        total_cost = 0;
        is_found = 0;
        i = 0;
        for (; i < selection->count;) {
            number = selection->actions[i];
            if ((number > 0) && (number <= 594)) {
                page = (&g_character_action_metadata_records[number])->cost & 7;
                total_cost += page;
                position.x = 0.0f;
                position.y = D_00427CF4 * page;
                position.z = 0.0f;
                position.w = 1.0f;
                apply_render_position_vector(&position);
                push_render_state_record(0);
                frame = 0;
                if (total_cost == menu->cost) {
                    is_found = 1;
                    frame = is_found;
                    if (!is_free(menu, selected_action(menu)))
                        frame = 2;
                    else if (!func_002B80E0(selected_action(menu)))
                        frame = 3;
                }
                record = acquire_render_record_buffer(layout->timelines[64], frame);
                record->texture = -1;
                record->top = (-D_00427CF4) * page;
                if ((record->top + record->y) < D_00427D0C)
                    record->top = D_00427D04 - record->y;
                record->bottom = D_00427CF4 * page;
                if ((record->bottom + record->y) > D_00427D10)
                    record->bottom = D_00427D08 - record->y;
                record->right = D_00427D00;
                record->x += D_00427CFC;
                render_record_if_active(record);
                enqueue_render_graph_record(record, 1);
                pop_render_state_record();
                page = (&g_character_action_metadata_records[number])->page & 3;
                push_render_state_record(0);
                if (total_cost == menu->cost)
                    apply_render_effect(layout->timelines[17]->effect, menu->animations[2].frame * D_0042803C,
                                        0, 0, 0);
                use_textures(flags, g_mode_reset_word_004284C8->textures);
                prepare_and_render_timeline_record(layout->timelines[18], page);
                pop_render_state_record();
                use_textures(text_flags, menu->textures);
                record = acquire_render_record_buffer(layout->timelines[63], 0.0f);
                record->texture = number;
                func_002B9440(record, menu->textures, number, 0xC);
                record->right *= 0.8f;
                record->top *= 0.9f;
                record->bottom *= 0.9f;
                record->x += D_00427CF8;
                render_record_if_active();
                enqueue_render_graph_record(record, 1);
                apply_render_position_vector(&position);
            }
            i++;
        }

        if (!is_found) {
            static f32 lowest = 160.0f;
            static f32 highest = 360.0f;
            record = acquire_render_record_buffer(layout->timelines[64], 1.0f);
            record->texture = -1;
            record->right = D_00427D00;
            record->x += D_00427CFC;
            record->y += D_00427CF4;
            record->top = -D_00427CF4;
            if ((record->top + record->y) < lowest)
                record->top = D_00427D04 - record->y;
            record->bottom = D_00427CF4;
            if ((record->bottom + record->y) > highest)
                record->bottom = D_00427D08 - record->y;
            render_record_if_active(record);
            enqueue_render_graph_record(record, 1);
        }
        pop_render_state_record();
    }
    pop_render_state_mask();
    pop_render_state_record();
}
