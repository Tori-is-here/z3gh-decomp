#include "m2c_prelude.h"

extern u8 *D_004284C8;
void func_002BC090(s32 value)
{
    if (D_004284C8 != 0)
        *(s32 *)(D_004284C8 + 0x3DC) = value;
}
