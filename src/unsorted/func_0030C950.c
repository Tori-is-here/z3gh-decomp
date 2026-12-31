#include "m2c_prelude.h"
#include "vu_inline.h"
typedef struct Archive { u8 unknown_00[0x1C]; void **timelines; } Archive;
typedef struct Panel { u8 unknown_00[0x30]; f32 x; f32 y; } Panel;
typedef struct Track { s32 timeline; s32 unknown_04; s32 frame; u8 unknown_0C[0x54]; } Track;
typedef struct Option { u8 unknown_00[6]; u8 is_visible; u8 unknown_07[0xD]; } Option;
typedef struct Scene {
    u8 unknown_000[0x24];
    void *texture;
    u8 unknown_028[8];
    Archive *archive;
    u8 unknown_034[0x10];
    Panel *panel;
    u8 unknown_048[0x34];
    Track tracks[2];
    u8 unknown_13C[0x1B0];
    Option options[8];
} Scene;
extern Scene *D_00428554;
extern f32 D_00411CE0[];
extern f32 D_0042803C;
extern void *D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern s32 D_00427EB8;
extern s8 D_00584B92[];
extern void set_resource_translation_context(void *, s32);
extern void queue_zbuf_register_update(s32, s32);
extern void push_render_state_record(const void *);
extern void load_default_render_state_record(void *);
extern void pop_render_state_record(void);
extern void apply_render_position_vector(f32 *);
extern void prepare_and_render_timeline_record(void *, f32);
extern void func_0030A8F0(void);
extern void func_0030A160(s32);
extern void func_00309150(s32);
extern void func_003092B0(s32);
extern void func_00309A10(Option *);
static inline void select_resources(void *data, s32 base)
{
    D_004282F8 = data;
    D_00428300 = base;
    D_004282FC = 0;
    set_resource_translation_context(data, base);
    D_00427EB8 = 0;
}
static inline void render_track(Archive *archive, Track *track)
{
    prepare_and_render_timeline_record(archive->timelines[track->timeline], track->frame * D_0042803C);
    track->frame++;
}
void func_0030C950(void)
{
    Archive *archive = D_00428554->archive;
    void *texture = D_00428554->texture;
    f32 offset[4];
    s32 i;
    Panel *panel;

    panel = D_00428554->panel;
    offset[0] = panel->x;
    offset[1] = panel->y;
    offset[2] = 0.0f;
    vu_negate(offset, offset);
    select_resources(texture, 0x11405000);
    queue_zbuf_register_update(0, 1);
    push_render_state_record(0);
    load_default_render_state_record(0);
    apply_render_position_vector(D_00411CE0);
    render_track(archive, &D_00428554->tracks[0]);
    func_0030A8F0();
    render_track(archive, &D_00428554->tracks[1]);
    func_0030A160(D_00584B92[0]);
    func_00309150(0);
    func_003092B0(0);
    pop_render_state_record();
    push_render_state_record(0);
    apply_render_position_vector(offset);
    for (i = 0; i < 1 << D_00584B92[0]; i++) {
        Option *option = &D_00428554->options[i];

        if (option->is_visible)
            func_00309A10(option);
    }
    pop_render_state_record();
    queue_zbuf_register_update(0, 0);
}
