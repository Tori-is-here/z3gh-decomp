#include "m2c_prelude.h"

typedef struct Light {
    u8 unknown_00[0x24];
    struct Light *child;
    u8 unknown_28[0x2C];
    f32 unknown_54;
    f32 unknown_58;
    f32 unknown_5C;
    f32 unknown_60;
} Light;

typedef struct Effect {
    u8 unknown_00[0x20];
    f32 *position;
    f32 height;
    f32 strength;
    u32 flags;
    u8 unknown_30[0xA];
    s8 kind;
    u8 unknown_3B[0x45];
} Effect;

typedef struct Table {
    f32 values[14];
} Table;

typedef struct Render {
    u8 unknown_000[0x264];
    f32 *camera;
} Render;

extern Effect *D_00427A54;
extern Render *g_render_data_base;
extern Light *func_00244F20(s32, s32);
extern Table *func_00244ED0(s32);
extern void func_002459F0(s32);
extern f32 distance_between_xyz_points(f32 *, f32 *);

void func_00247780(s32 index)
{
    Effect *effect = &D_00427A54[index];
    Light *first = func_00244F20(index, 0);
    Light *second = func_00244F20(index, 1);
    Light *first_child = first->child;
    Light *second_child = second->child;
    Table *table = func_00244ED0(effect->kind);
    f32 distance;

    func_002459F0(index);
    if (effect->height > 0.0f) {
        first->unknown_60 = table->values[0] + table->values[1] * effect->height;
        second->unknown_60 = table->values[7] + table->values[8] * effect->height;
    } else {
        first->unknown_60 = 0.0f;
        second->unknown_60 = 0.0f;
    }
    if (effect->flags & 2) {
        first->unknown_54 = 4.0f;
        first->unknown_5C = table->values[3];
        first->unknown_60 = table->values[4];
        first_child->unknown_60 = table->values[5];
        second->unknown_54 = 4.0f;
        second->unknown_5C = table->values[10];
        second->unknown_60 = table->values[11];
        second_child->unknown_60 = table->values[12];
    } else {
        first->unknown_54 = -3.0f;
        first->unknown_5C = table->values[2];
        first_child->unknown_60 = table->values[6];
        second->unknown_54 = -3.0f;
        second->unknown_5C = table->values[9];
        second_child->unknown_60 = table->values[13];
    }
    distance = distance_between_xyz_points(g_render_data_base->camera, effect->position);
    if (distance < 30.0f) {
        f32 scale = 1.0f - (30.0f - distance) / 30.0f;

        scale *= scale;
        first->unknown_60 *= scale;
        second->unknown_60 *= scale;
        effect->strength *= scale;
    }
}
