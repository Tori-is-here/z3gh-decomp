#include "m2c_prelude.h"

typedef struct Arguments {
    f32 direction_z;
    f32 direction_y;
    f32 direction_x;
    f32 z;
    f32 y;
    f32 x;
    s32 actor;
    s32 effect;
} Arguments;
typedef struct Command {
    u8 unknown_00[0x2C];
    Arguments *arguments;
} Command;
typedef struct Render {
    u8 unknown_0000[0x8974];
    u8 *actors[2];
} Render;
extern Render *g_render_data_base;
extern f32 normalize_vector3_in_place(void *);
extern void func_00257470(void *, void *);
extern s32 func_00257490(s32, u8 *, s32);

s32 func_00261F90(void *script, Command *command)
{
    Arguments *arguments = command->arguments;
    s32 effect = arguments->effect;
    s32 actor = arguments->actor;
    f32 x = arguments->x;
    f32 y = arguments->y;
    f32 z = arguments->z;
    f32 direction_x = arguments->direction_x;
    f32 direction_y = arguments->direction_y;
    f32 direction_z = arguments->direction_z;
    u8 *target = g_render_data_base->actors[actor];
    f32 position[4];
    f32 direction[4];

    position[0] = x;
    position[1] = y;
    position[2] = z;
    position[3] = 1.0f;
    direction[0] = direction_x;
    direction[1] = direction_y;
    direction[2] = direction_z;
    direction[3] = 1.0f;
    normalize_vector3_in_place(direction);
    func_00257470(position, direction);
    func_00257490(effect, target, 0);
    return 1;
}
