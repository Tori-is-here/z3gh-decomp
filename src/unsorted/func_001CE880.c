#include "m2c_prelude.h"

typedef struct Actor { u8 unknown_0000[0x17A4]; s32 angle; } Actor;
typedef struct Scene { u8 unknown_0000[0x8974]; Actor *actors[2]; } Scene;
typedef struct Step { u8 unknown_00[0x2C]; s32 *arguments; u8 unknown_30[0x10]; f32 result; } Step;
extern Scene *g_render_data_base;
s32 func_001CE880(void *task, Step *step)
{
    step->result = 360.0f * (g_render_data_base->actors[step->arguments[0]]->angle / 65536.0f);
    return 1;
}
