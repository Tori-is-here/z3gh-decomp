#include "m2c_prelude.h"
typedef struct {
    u8 pad00[0xC];
    void *effect;
} MenuTimeline;
typedef struct {
    u8 pad00[0x1C];
    MenuTimeline **timeline;
} MenuTimelineBank;
typedef struct {
    s32 index;
    u8 pad04[4];
    s32 tick;
    s32 hidden;
    u8 pad10[0x20];
} MenuTrack;
typedef struct {
    u8 pad00[0x14];
    MenuTimelineBank *bank;
    void *resource;
    u8 pad1C[0x14];
    s32 selection, left_selection, right_selection;
    u8 pad3C[4];
    MenuTrack tracks[7];
} InventoryMenu;
extern InventoryMenu *volatile D_00428398;

extern void *D_004282F8;
extern u32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern f32 D_0042803C;
extern void set_resource_translation_context(void *, u32);
extern void queue_zbuf_register_update(s32, s32);
extern void push_render_state_record(void *);
extern void pop_render_state_record(void);
extern void load_default_render_state_record(void *);
extern void prepare_and_render_timeline_record(MenuTimeline *, f32);
extern void apply_render_effect(void *, s32, s32, s32, f32);

#define DRAW_TRACK(i) do {     InventoryMenu *menu;     push_render_state_record(0);     menu = D_00428398;     prepare_and_render_timeline_record(bank->timeline[menu->tracks[i].index],                                       (f32)menu->tracks[i].tick * D_0042803C);     pop_render_state_record(); } while (0)

#define DRAW_EFFECT(t, object, selector) do {     track = &D_00428398->tracks[t];     push_render_state_record(0);     apply_render_effect(bank->timeline[track->index]->effect, 0, 0, 0,                         (f32)track->tick * D_0042803C);     prepare_and_render_timeline_record(bank->timeline[object], (f32)D_00428398->selector);     pop_render_state_record(); } while (0)

void func_00273480(void)
{
    void *header = D_00428398->resource;
    MenuTimelineBank *bank;
    MenuTrack *track;
    D_004282F8 = header;
    D_00428300 = 0x11401500;
    D_004282FC = 0;
    set_resource_translation_context(header, 0x11401500);
    g_mode_render_context_reset_word_00427EB8 = 0;
    queue_zbuf_register_update(0, 1);
    bank = D_00428398->bank;
    push_render_state_record(0);
    load_default_render_state_record(0);
    DRAW_EFFECT(1, 6, left_selection);
    track = &D_00428398->tracks[2];
    if (!track->hidden) {
        push_render_state_record(0);
        apply_render_effect(bank->timeline[track->index]->effect, 0, 0, 0,
                            (f32)track->tick * D_0042803C);
        prepare_and_render_timeline_record(bank->timeline[6], (f32)D_00428398->right_selection);
        pop_render_state_record();
    }
    DRAW_TRACK(0);
    DRAW_TRACK(3);
    DRAW_TRACK(4);
    DRAW_EFFECT(5, 16, selection);
    DRAW_EFFECT(6, 20, selection);
    pop_render_state_record();
    queue_zbuf_register_update(0, 0);
}
