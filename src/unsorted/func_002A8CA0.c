#include "m2c_prelude.h"

typedef struct Pad { u16 pressed; u8 unknown_02[0xB6]; } Pad;
typedef struct Step { s32 result; u8 unknown_04[0x28]; s32 *arguments; } Step;
extern s8 D_0046A5D6[];
extern Pad D_0058664E[];
s32 func_002A8CA0(void *task, Step *step)
{
    s32 masks[2] = {8, 1};
    if (D_0058664E[D_0046A5D6[0]].pressed & masks[step->arguments[0]])
        step->result = 1;
    else
        step->result = 0;
    return 1;
}
