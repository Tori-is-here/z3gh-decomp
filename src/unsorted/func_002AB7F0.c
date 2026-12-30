#include "m2c_prelude.h"

extern s8 D_0046A5D6[];
typedef struct { u16 flags; u8 rest[0xB6]; } Pad;
extern Pad D_0058664E[];
s32 func_002AB7F0(u8 *state)
{
    if ((D_0058664E[D_0046A5D6[0]].flags & 8) == 0)
        return 3;
    *(s32 *)(state + 0x10) = 0;
    return 1;
}
