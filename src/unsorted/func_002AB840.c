#include "m2c_prelude.h"

typedef struct { u8 pad[0x10]; void *p; } S;
typedef struct { u16 f; u8 pad[0xB6]; } E;
extern u8 func_002AB7F0[];
extern E D_0058664E[];
extern s8 D_0046A5D6[];

s32 func_002AB840(S *arg0)
{
    s32 result;
    arg0->p = func_002AB7F0;
    if (D_0058664E[D_0046A5D6[0]].f & 8) {
        arg0->p = 0;
        result = 1;
    } else {
        result = 3;
    }
    return result;
}
