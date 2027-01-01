#include "m2c_prelude.h"

typedef struct Light {
    u8 unknown_00[0x24];
    struct Light *child;
    u8 unknown_28[0x2C];
    f32 unknown_54;
    f32 unknown_58;
    f32 unknown_5C;
    f32 unknown_60;
    f32 unknown_64;
    struct Effect *owner;
} Light;

typedef struct Effect {
    u8 unknown_00[0x20];
    f32 *position;
    f32 height;
    f32 strength;
    u32 flags;
    u8 unknown_30[0xA];
    s8 kind;
    u8 unknown_3B[0xC5];
    s16 mode;
} Effect;

typedef struct Table {
    f32 values[14];
} Table;

extern Effect *D_00427A54;
extern Light *func_00244F20(s32, s32);
extern Table *func_00244ED0(s32);

/* Updates the two lights of the first effect from the row of settings for its kind: how
 * bright they are follows its height, and its flags choose between near, off and far. */
void func_002C7380(void)
{
    Effect *effect = D_00427A54;
    Light *lights[2];
    Light *first_child;
    Light *second_child;
    Table *table;
    u32 flags;

    if (effect->mode != 1)
        return;

    lights[0] = func_00244F20(0, 0);
    lights[1] = func_00244F20(0, 1);
    /* The casts change nothing but the registers. */
    first_child = (Light *)(s32)lights[0]->child;
    second_child = (Light *)(s32)lights[1]->child;
    table = func_00244ED0(effect->kind);
    lights[1]->owner = effect;
    lights[0]->owner = effect;
    if (effect->height > 0.0f) {
        lights[0]->unknown_60 = table->values[0] + table->values[1] * effect->height;
        lights[1]->unknown_60 = table->values[7] + table->values[8] * effect->height;
    } else {
        lights[0]->unknown_60 = 0.0f;
        lights[1]->unknown_60 = 0.0f;
    }

    flags = effect->flags;
    if (flags & 2) {
        lights[0]->unknown_54 = 4.0f;
        lights[0]->unknown_5C = table->values[3];
        lights[0]->unknown_60 = table->values[4];
        first_child->unknown_60 = table->values[5];
        lights[1]->unknown_54 = 4.0f;
        lights[1]->unknown_5C = table->values[10];
        lights[1]->unknown_60 = table->values[11];
        second_child->unknown_60 = table->values[12];
    } else if (flags & 0x20) {
        lights[0]->unknown_60 = 0.0f;
        lights[1]->unknown_60 = 0.0f;
    } else {
        lights[0]->unknown_54 = -3.0f;
        lights[0]->unknown_5C = table->values[2];
        first_child->unknown_60 = table->values[6];
        lights[1]->unknown_54 = -3.0f;
        lights[1]->unknown_5C = table->values[9];
        second_child->unknown_60 = table->values[13];
    }
}
