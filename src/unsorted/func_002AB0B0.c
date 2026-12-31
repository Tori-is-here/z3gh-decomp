#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Arguments {
    f32 z;
    f32 y;
    f32 x;
    f32 w;
    s32 third;
    s32 second;
    s32 first;
} Arguments;
typedef struct Command {
    u8 unknown_00[0x2C];
    Arguments *arguments;
} Command;
extern void func_002A72A0(s32, s32, s32, f32 *);

s32 func_002AB0B0(void *script, Command *command)
{
    Arguments *arguments = command->arguments;
    s32 first = arguments->first;
    s32 second = arguments->second;
    s32 third = arguments->third;
    f32 w = arguments->w;
    f32 x = arguments->x;
    f32 y = arguments->y;
    f32 z = arguments->z;
    f32 position[4];
    f32 zero = 0.0f;

    position[0] = x;
    position[1] = y;
    position[2] = z;
    position[3] = 1.0f;
    vu_offset(position, zero, zero, zero, w - 1.0f);
    func_002A72A0(first, second, third, position);
    return 1;
}
