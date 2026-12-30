#include "m2c_prelude.h"
typedef struct Color { f32 r, g, b, a; u8 b0, b1, b2, b3; s32 unknown_14; f32 unknown_18; f32 unknown_1C; } Color;
typedef struct Timeline { u8 unknown_00[0xC]; void *effect; } Timeline;
typedef struct Assets { u8 unknown_00[0x14]; void **sources; u8 unknown_18[4]; void **timelines; } Assets;
typedef struct Menu { u8 unknown_000[0x28]; Assets *assets; u8 *digits; u8 *textures; u8 unknown_034[0x298]; s32 frame; } Menu;
typedef struct Row { s32 item; s32 unknown_04; s32 price; s16 kind; s16 unknown_0E; s32 flags; } Row;
typedef struct Record { u8 unknown_00[0x18]; s16 texture; u8 unknown_1A[0x1E]; f32 scale; } Record;
extern Menu *D_004283A8;
extern f32 D_0042803C;
extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern void set_resource_translation_context(u8 *, s32);
extern void push_render_state_record(const void *);
extern void pop_render_state_record(void);
extern void apply_render_color_record(const Color *);
extern Record *acquire_render_record_buffer(void *, f32);
extern void func_00271320(Record *, u8 *, s32, s32);
extern void render_record_if_active(Record *);
extern void enqueue_render_graph_record(Record *, s32);
extern void build_and_dispatch_render_records_from_source_graph(void *, s32, f32);
extern void prepare_and_render_timeline_record(void *, f32);
extern void apply_render_effect(void *, f32, s32, s32, s32);
static inline void use_textures(u8 *textures, s32 flags)
{
    D_004282F8 = textures;
    D_004282FC = 0;
    D_00428300 = flags;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}
void func_00278420(Row *row, s32 is_selected)
{
    s32 price;
    s32 ones, thousands, millions;
    Assets *assets;
    Record *record;
    push_render_state_record(0);
    price = row->price;
    ones = price % 1000;
    thousands = price / 1000 % 1000;
    millions = price / 1000000 % 1000;
    if (millions != 0)
        thousands += 1000;
    if (thousands != 0)
        ones += 1000;
    assets = D_004283A8->assets;
    use_textures(D_004283A8->textures, 0x11401280);
    push_render_state_record(0);
    if (row->flags & 1) {
        Color color = {0.5f, 0.5f, 0.5f, 1.0f};
        apply_render_color_record(&color);
    }
    record = acquire_render_record_buffer(assets->timelines[78], 0.0f);
    record->texture = row->item;
    func_00271320(record, D_004283A8->textures, record->texture, 9);
    record->scale *= 0.8f;
    render_record_if_active(record);
    enqueue_render_graph_record(record, 1);
    use_textures(D_004283A8->digits, 0x11401200);
    build_and_dispatch_render_records_from_source_graph(assets->sources[4], 1, ones);
    build_and_dispatch_render_records_from_source_graph(assets->sources[5], 1, thousands);
    build_and_dispatch_render_records_from_source_graph(assets->sources[6], 1, millions);
    {
        s32 numbers[4] = {13, 14, 15, 16};
        push_render_state_record(0);
        if (is_selected)
            apply_render_effect(((Timeline *)assets->timelines[12])->effect, D_004283A8->frame * D_0042803C, 0, 0, 0);
        if (row->item != 0x242)
            prepare_and_render_timeline_record(assets->timelines[numbers[row->kind]], 0.0f);
        else
            build_and_dispatch_render_records_from_source_graph(assets->sources[2], 1, 0.0f);
    }
    pop_render_state_record();
    pop_render_state_record();
    if (row->flags & 2)
        prepare_and_render_timeline_record(assets->timelines[41], 0.0f);
    if (row->flags & 4)
        prepare_and_render_timeline_record(assets->timelines[42], 0.0f);
    pop_render_state_record();
}
