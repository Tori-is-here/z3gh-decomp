#include "m2c_prelude.h"

extern s32 D_00469C60[];
void set_character_resource_pool_mode_flags(s32 index, s32 flags)
{
    s32 end;
    if (index == -1) {
        index = 0;
        end = 7;
    } else {
        end = index + 1;
    }
    for (; index < end; index++)
        D_00469C60[index] = flags;
}
