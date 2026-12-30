#include "m2c_prelude.h"

extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300, D_00427EB8, D_00428380;
extern u128 D_0046A630[];
extern f32 D_004960CC[];
extern u8 *register_tcb(void *, void *, u32, u32, u32, const char *);
extern void *allocate_pool_block(s32, u32, const char *, s32);
extern void set_resource_translation_context(u8 *, s32);
extern void *acquire_render_record_node(void *, f32);
extern void set_audio_route_gain(s32, f32);
extern s32 request_audio_resource_on_route(s32, u32, s32);
extern void set_audio_route_state(s32, s32);
extern void *func_002C8670(s32, s32, s32);
extern void func_002BD930(void);
extern void func_00269660();
typedef struct Loader { u8 *scene; u8 *resource; void *node; s32 unknown_0C[8]; s32 unknown_2C; s32 owner; s32 unknown_34; s32 unknown_38, unknown_3C, unknown_40; s8 unknown_44; s8 state; u8 kind; s8 unknown_47; s16 unknown_48; f32 delay; f32 x, y, z, w; s32 unknown_60; void *unknown_64; u8 unknown_68[8]; } Loader;
typedef struct Work { s32 *params; Loader *loader; } Work;
static inline void use_resource(u8 *resource, s32 flags)
{
    D_004282F8 = resource;
    D_004282FC = 0;
    D_00428300 = flags;
    set_resource_translation_context(resource, flags);
    D_00427EB8 = 0;
}
void func_002696E0(s32 flags, s32 *params)
{
    Work *work = (Work *)(register_tcb(func_00269660, 0, 0x2000, 8, 2, "# DATA LOAD #") + 0x30);
    Loader *loader;
    s32 i;

    work->params = params;
    work->loader = loader = allocate_pool_block(0x70, 0, "mn_dataload.c", 0x8D);
    loader->scene = (u8 *)params[0];
    loader->resource = (u8 *)params[1];
    loader->owner = params[6];
    loader->kind = *D_0046A630 ? 3 : 2;
    loader->state = 0;
    loader->unknown_48 = 0;
    loader->delay = flags & 1 ? 0.0f : 30.0f;
    loader->x = 180.0f;
    loader->y = 0.0f;
    loader->z = 1.0f;
    loader->w = 0.0f;
    loader->unknown_38 = 0;
    loader->unknown_3C = 0;
    loader->unknown_40 = 0;
    loader->unknown_44 = 0;
    if (loader->kind == 3)
        loader->state = 2;
    use_resource(loader->resource, 0x1000);
    loader->node = acquire_render_record_node((*(void ***)(loader->scene + 0x1C))[67], loader->delay > 0.0f ? 0.0f : 60.0f);
    loader->unknown_0C[0] = 0;
    loader->unknown_0C[1] = 0;
    loader->unknown_0C[2] = 0;
    loader->unknown_0C[3] = 0;
    loader->unknown_0C[4] = 0;
    loader->unknown_0C[5] = 0;
    loader->unknown_0C[6] = 0;
    loader->unknown_0C[7] = 0;
    loader->unknown_34 = 0;
    set_audio_route_gain(0, *D_004960CC);
    request_audio_resource_on_route(0, 0x210AC, 0);
    set_audio_route_state(0, 0);
    loader->unknown_64 = func_002C8670(0x107DD, 0x3000, 0);
    func_002BD930();
    D_00428380 = 0;
}
