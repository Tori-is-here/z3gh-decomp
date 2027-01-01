#include "common.h"

typedef struct Part {
    u8 pad_00[0x1C];
    s32 state;
} Part;

typedef struct Object {
    u8 pad_00[0x48];
    s32 kind;
    u8 pad_4C[4];
    s32 mode;
    u8 pad_54[0x8F8];
    Part part;
} Object;

s32 func_0019EAD0(Object *);

s32 func_0019BCA0(Object *arg0)
{
    Part *part = &arg0->part;

    if (arg0->kind != 4 || arg0->mode == 1 || part->state == 1)
        return 0;
    return func_0019EAD0(arg0) != 0;
}
