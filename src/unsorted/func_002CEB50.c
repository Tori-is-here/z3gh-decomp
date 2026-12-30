#include "m2c_prelude.h"
#include "vector4.h"
typedef union Color { struct { f32 r; f32 g; f32 b; f32 a; } color; u128 quad; } Color;
typedef struct Point { u8 unknown_00[0x38]; struct Point *next; } Point;
typedef struct Settings { u8 unknown_00[0x10]; Color color; u8 unknown_20[0x24]; f32 size; u8 unknown_48[8]; f32 alpha; u8 unknown_54[0x34]; s16 kind; s16 texture; } Settings;
typedef struct Trail { Settings *settings; u8 unknown_04[0x1C]; f32 time; f32 unknown_24; f32 life; f32 ratio; u64 blend; u8 unknown_38[6]; s16 index; u8 unknown_40[0xC]; s32 texture; } Trail;
typedef struct Slot { Point end; u8 unknown_3C[0x3C]; Point *first; u8 unknown_7C[0xE04]; u8 unknown_E80[0x100]; } Slot;
typedef struct Context { u8 unknown_000[0xF00]; Point end; u8 unknown_F3C[0x3C]; Point *first; } Context;
typedef struct Scene { u8 unknown_0000[0x8930]; f32 speed; } Scene;
extern u8 *g_shared_state_mask_context;
extern Scene *g_render_data_base;
extern s8 D_00428074;
extern u8 *func_0020D630(s32, s32, s32);
extern s32 func_0020D360(s32, s32, s32);
extern void set_resource_translation_context(u8 *, s32);
extern void queue_zbuf_register_update(u32, u32);
extern void func_00135CA0(s32, u32, s32, Vector4 *, s32, u64, u64);
extern void func_00136BE0(Point *, Color *, Color *);
extern void func_002CE810(Point *, Trail *, Color *, Color *);
extern void flush_render_packet_batch(void);
static inline f32 get_scene_speed(void)
{
    if (g_render_data_base != 0)
        return g_render_data_base->speed;
    return D_00428074 != 3 ? 1.0f : 1.2f;
}
void func_002CEB50(Trail *trail)
{
    Context *context = (Context *)(g_shared_state_mask_context + trail->index * 0xF80);
    Settings *settings = trail->settings;
    Point *point = context->first;
    Point *end = &context->end;
    if (point->next != end && trail->time > 0.0f) {
        Vector4 white = {0.0f, 0.0f, 1.0f, 1.0f};
        Color color = settings->color;
        Color size;
        f32 ratio = 1.0f;
        u8 *textures;
        if (trail->time < trail->life * get_scene_speed()) {
            ratio = trail->time / (trail->life * get_scene_speed());
            ratio = ratio * ratio;
        }
        trail->ratio = ratio;
        color.color.a = settings->alpha * ratio;
        textures = func_0020D630(0, settings->kind, settings->texture);
        set_resource_translation_context(textures, func_0020D360(0, settings->kind, settings->texture));
        queue_zbuf_register_update(0, 1);
        size.color.r = size.color.g = settings->size * ratio;
        size.color.b = 0.0f;
        size.color.a = 0.0f;
        func_00135CA0(1, 0xC23, 0, &white, trail->texture, trail->blend, 0);
        func_00136BE0(point, &size, &color);
        for (point = point->next; point != end; point = point->next)
            func_002CE810(point, trail, &color, &size);
        flush_render_packet_batch();
        queue_zbuf_register_update(0, 0);
    }
}
