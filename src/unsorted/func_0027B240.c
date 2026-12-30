#include "m2c_prelude.h"

#include "progress_menu_task.h"
typedef struct {
    u8 prefix[0x1C];
    void **timelines;
} MenuRenderResources;

extern u8 *volatile D_004283A8;
extern f32 D_0042803C;
extern f32 D_004960D4[];
extern s8 D_0040BE60[2][28];
extern u32 D_0040BEA0[2][28];

extern void func_00278AC0(void);
extern u32 query_render_animation_mask(void *, f32);
extern u32 advance_pseudorandom_state(s32);
extern s32 func_00271500(void);
extern void func_00271520(s32, s32);
extern void set_audio_route_gain(s32, f32);
extern void set_audio_route_state(s32, char);
extern s32 request_audio_resource_on_route(s32, u32, s32);
extern void func_0027A4A0(MenuTask *);

#define WORD(record, offset) M2C_FIELD(record, s32 *, offset)
#define ADVANCE(counter) ((counter) = (s32)((u32)(counter) + 1u))

void func_0027B240(MenuTask *task)
{
    u8 *scene;
    MenuRenderResources *render;
    u8 *record;
    u8 *next_record;
    u32 mask;
    u32 slot;
    u32 audio_id;
    scene = D_004283A8;
    ADVANCE(WORD(scene, 0x1DC));
    scene = D_004283A8;
    ADVANCE(WORD(scene, 0x20c));
    scene = D_004283A8;
    ADVANCE(WORD(scene, 0x23c));
    scene = D_004283A8;
    ADVANCE(WORD(scene, 0x26c));
    scene = D_004283A8;
    ADVANCE(WORD(scene, 0x29c));
    scene = D_004283A8;
    ADVANCE(WORD(scene, 0x2CC));
    scene = D_004283A8;
    ADVANCE(WORD(scene, 0x3BC));
    func_00278AC0();
    mask = ~0u;
    scene = D_004283A8;
    render = M2C_FIELD(scene, MenuRenderResources **, 0x28);
    mask &=
        query_render_animation_mask(render->timelines[WORD(scene, 0x1D4)], WORD(scene, 0x1DC) * D_0042803C);
    scene = D_004283A8;
    mask &=
        query_render_animation_mask(render->timelines[WORD(scene, 0x234)], WORD(scene, 0x23c) * D_0042803C);
    if (mask != 0xFF)
        return;
    slot = advance_pseudorandom_state(0x20) & 3u;
    record = D_004283A8 + 0x204;
    WORD(record, 0x10) = D_0040BE60[(u8)func_00271500()][slot];
    func_00271520(1, D_0040BE60[(u8)func_00271500()][slot]);
    audio_id = D_0040BEA0[(u8)func_00271500()][slot];
    set_audio_route_gain(1, D_004960D4[0]);
    set_audio_route_state(1, 0);
    request_audio_resource_on_route(1, audio_id | 0x20000u, 0);
    scene = D_004283A8;
    WORD(scene, 0x264) = 0x2D;
    WORD(scene, 0x270) = 0;
    WORD(scene, 0x26c) = 10000;
    scene = D_004283A8;
    WORD(scene, 0x2a0) = 0;
    next_record = scene + 0x294;
    if (WORD(D_004283A8, 0x6C) > 4) {
        WORD(next_record, 0) = 0x2C;
        WORD(next_record, 8) = 0;
    } else {
        WORD(next_record, 0) = 0x2E;
        WORD(next_record, 8) = 10000;
    }
    task->step.menu = (func_0027A4A0 == 0) ? (0) : (func_0027A4A0);
}
