#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Vector {
    f32 x, y, z, w;
} Vector;

typedef struct Model {
    s32 unknown_00;
    u8 *matrices;
} Model;

typedef struct Work {
    s32 restore;
    u8 unknown_04[0xC];
    f32 first[4];
    f32 second[4];
} Work;

typedef struct Task {
    u8 unknown_00[0x10];
    Model *model;
    u8 unknown_14[0x1C];
    Work work;
} Task;

typedef struct Stage {
    u8 unknown_00[0xA4];
    u8 *textures;
} Stage;

typedef struct Slot {
    s32 unknown_00;
    Stage *stage;
    u8 unknown_08[0x1C];
} Slot;

typedef struct RenderData {
    u8 unknown_000[0xA0];
    f32 first[4];
    f32 second[4];
    u8 unknown_0C0[0x1A4];
    f32 *focus;
} RenderData;

extern RenderData *g_render_data_base;
extern f32 D_0044AAB8[], D_0044AAF8[];
extern s32 D_004D27E0[];
extern Slot *D_004D27D4[];
extern s32 D_00427D50, g_mode_render_context_reset_word_00427EB8;
extern void *memcpy(void *, const void *, u32);
extern void func_001F8900(Model *);
extern void set_resource_translation_context(u8 *, s32);
extern void push_vu_register_state(void *);
extern void pop_vu_register_states(s32);
extern void process_transform_matrix_descriptor(u8 *);

static inline void vu_middle(void *a, f32 t, void *dst, void *b)
{
    asm volatile {
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        mfc1 v0, t
        nop
        qmtc2 v0, vf3
        vsub.xyz vf2, vf2, vf1
        vaddax.xyz ACC, vf1, vf0x
        vmaddx.xyz vf1, vf2, vf3x
        sqc2 vf1, 0(dst)
    }
}

static inline u8 *get_textures(void)
{
    s32 index = D_004D27E0[0];

    return D_004D27D4[0][index].stage->textures;
}

void func_002D6430(Task *task)
{
    Work *work = &task->work;
    s32 count;
    s32 i;
    u8 *textures;

    if (work->restore != 0) {
        memcpy(D_0044AAB8, work->first, 16);
        memcpy(D_0044AAF8, work->second, 16);
    }
    func_001F8900(task->model);
    textures = get_textures();
    if (textures != 0) {
        g_mode_render_context_reset_word_00427EB8 = 1;
        set_resource_translation_context(textures, 0x2002000);
    }
    {
        Vector points[47] = {
            {1350.0f, 0.0f, -900.0f, 1.0f},  {1350.0f, 0.0f, -450.0f, 1.0f},  {1350.0f, 0.0f, 0.0f, 1.0f},
            {1350.0f, 0.0f, 450.0f, 1.0f},   {1350.0f, 0.0f, 900.0f, 1.0f},   {900.0f, 0.0f, -1350.0f, 1.0f},
            {900.0f, 0.0f, -900.0f, 1.0f},   {900.0f, 0.0f, -450.0f, 1.0f},   {900.0f, 0.0f, 0.0f, 1.0f},
            {900.0f, 0.0f, 450.0f, 1.0f},    {900.0f, 0.0f, 900.0f, 1.0f},    {900.0f, 0.0f, 1350.0f, 1.0f},
            {450.0f, 0.0f, -1350.0f, 1.0f},  {450.0f, 0.0f, -900.0f, 1.0f},   {450.0f, 0.0f, -450.0f, 1.0f},
            {450.0f, 0.0f, 0.0f, 1.0f},      {450.0f, 0.0f, 450.0f, 1.0f},    {450.0f, 0.0f, 900.0f, 1.0f},
            {450.0f, 0.0f, 1350.0f, 1.0f},   {0.0f, 0.0f, -1800.0f, 1.0f},    {0.0f, 0.0f, -1350.0f, 1.0f},
            {0.0f, 0.0f, -900.0f, 1.0f},     {0.0f, 0.0f, -450.0f, 1.0f},     {0.0f, 0.0f, 0.0f, 1.0f},
            {0.0f, 0.0f, 450.0f, 1.0f},      {0.0f, 0.0f, 900.0f, 1.0f},      {0.0f, 0.0f, 1350.0f, 1.0f},
            {0.0f, 0.0f, 1800.0f, 1.0f},     {-450.0f, 0.0f, -1350.0f, 1.0f}, {-450.0f, 0.0f, -900.0f, 1.0f},
            {-450.0f, 0.0f, -450.0f, 1.0f},  {-450.0f, 0.0f, 0.0f, 1.0f},     {-450.0f, 0.0f, 450.0f, 1.0f},
            {-450.0f, 0.0f, 900.0f, 1.0f},   {-450.0f, 0.0f, 1350.0f, 1.0f},  {-900.0f, 0.0f, -1350.0f, 1.0f},
            {-900.0f, 0.0f, -900.0f, 1.0f},  {-900.0f, 0.0f, -450.0f, 1.0f},  {-900.0f, 0.0f, 0.0f, 1.0f},
            {-900.0f, 0.0f, 450.0f, 1.0f},   {-900.0f, 0.0f, 900.0f, 1.0f},   {-900.0f, 0.0f, 1350.0f, 1.0f},
            {-1350.0f, 0.0f, -900.0f, 1.0f}, {-1350.0f, 0.0f, -450.0f, 1.0f}, {-1350.0f, 0.0f, 0.0f, 1.0f},
            {-1350.0f, 0.0f, 450.0f, 1.0f},  {-1350.0f, 0.0f, 900.0f, 1.0f}};
        Vector center;
        count = 47;
        if (D_00427D50 != 0)
            vu_copy(&center, g_render_data_base->focus);
        else
            vu_middle(g_render_data_base->first, 0.5f, &center, g_render_data_base->second);
        center.y = 0.0f;
        center.x = 450.0f * (s32)(center.x / 450.0f);
        center.z = 450.0f * (s32)(center.z / 450.0f);
        push_vu_register_state(0);
        vu_translate(&center);
        for (i = 0; i < count; i++) {
            push_vu_register_state(0);
            vu_translate(&points[i]);
            process_transform_matrix_descriptor(task->model->matrices);
            pop_vu_register_states(1);
        }
        pop_vu_register_states(1);
    }
}
