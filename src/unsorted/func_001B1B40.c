#include "m2c_prelude.h"
#include "vector4.h"
typedef struct Scene { u8 unknown_0000[0x8930]; f32 speed; u8 unknown_8934[0x2C]; f32 fade; f32 fade_speed; u8 unknown_8968[0x4D]; s8 is_hidden; } Scene;
extern Scene *g_render_data_base;
extern void func_00132140(Vector4 *, s32);
static inline f32 clamp(f32 value, f32 low, f32 high)
{
    return value > high ? high : value < low ? low : value;
}
void func_001B1B40(void)
{
    Scene *scene = g_render_data_base;
    if (scene->is_hidden == 1)
        return;
    if (scene->fade > 0.0f && scene->fade <= 1.0f) {
        Vector4 color = {1.0f, 1.0f, 1.0f, 0.0f};
        color.color.a = scene->fade;
        func_00132140(&color, -1);
        scene->fade -= scene->fade_speed * scene->speed;
        scene->fade = clamp(scene->fade, 0.0f, 1.0f);
    }
}
