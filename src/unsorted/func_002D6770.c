#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Descriptor {
    u8 unknown_00[4];
    void *matrix;
} Descriptor;

typedef struct State {
    s32 animation;
    u8 unknown_04[0xC];
    f32 first[4];
    f32 second[4];
} State;

typedef struct Action {
    u8 unknown_00[0x10];
    Descriptor *descriptor;
    u8 unknown_14[0x1C];
    State state;
} Action;

typedef struct Resource {
    u8 unknown_00[0xA4];
    u8 *data;
} Resource;

typedef struct Context {
    u8 unknown_00[4];
    Resource *resource;
    u8 unknown_08[0x1C];
} Context;

typedef struct Scene {
    u8 unknown_000[0xA0];
    f32 first[4];
    f32 second[4];
    u8 unknown_0C0[0x1A4];
    f32 *focus;
} Scene;

extern f32 D_0044AAB8[], D_0044AAF8[];
extern s32 D_004D27E0[];
extern Context *D_004D27D4[];
extern s32 D_00427D50;
extern Scene *g_render_data_base;
extern s32 g_mode_render_context_reset_word_00427EB8;
extern void *memcpy(void *, const void *, u32);
extern void func_001F8900(void *);
extern void set_resource_translation_context(u8 *, s32);
extern s32 func_001B2D20(void);
extern void func_001F6BE0(Action *);
extern void func_001F6B60(Action *);
extern void push_vu_register_state(const void *);
extern void pop_vu_register_states(u32);
extern void process_transform_matrix_descriptor(void *);

static inline void vu_interpolate(void *from, f32 ratio, void *dst, void *to)
{
    u32 bits;

    /* VU0 macro code */
    asm volatile {
        lqc2 vf1, 0(from)
        lqc2 vf2, 0(to)
        mfc1 bits, ratio
        nop
        qmtc2 bits, vf3
        vsub.xyz vf2, vf2, vf1
        vaddax.xyz ACC, vf1, vf0
        vmaddx.xyz vf1, vf2, vf3
        sqc2 vf1, 0(dst)
    }
}

static inline void vu_move(void *offset)
{
    asm volatile {
        lqc2 vf1, 0(offset)
        vmulax.xyzw ACC, vf28, vf1x
        vmadday.xyzw ACC, vf29, vf1y
        vmaddaz.xyzw ACC, vf30, vf1z
        vmaddw.xyzw vf31, vf31, vf0w
    }
}

static inline void get_focus(f32 *position)
{
    if (func_001B2D20() == 1) {
        vu_clear(position);
        return;
    }
    if (D_00427D50 != 0)
        vu_copy(position, g_render_data_base->focus);
    else
        vu_interpolate(g_render_data_base->first, 0.5f, position, g_render_data_base->second);
    position[1] = 0.0f;
}

void func_002D6770(Action *action)
{
    State *state = &action->state;
    f32 position[4];
    u8 *data;
    s32 index;

    if (state->animation != 0) {
        memcpy(D_0044AAB8, state->first, 16);
        memcpy(D_0044AAF8, state->second, 16);
    }
    func_001F8900(action->descriptor);
    index = D_004D27E0[0];
    data = D_004D27D4[0][index].resource->data;
    if (data != 0) {
        g_mode_render_context_reset_word_00427EB8 = 1;
        set_resource_translation_context(data, 0x2002000);
    }
    get_focus(position);
    func_001F6BE0(action);
    push_vu_register_state(0);
    vu_move(position);
    process_transform_matrix_descriptor(action->descriptor->matrix);
    pop_vu_register_states(1);
    func_001F6B60(action);
}
