#include "m2c_prelude.h"

M2C_UNK func_0025E810();
s32 find_character_animation_scale_key_index();

void func_00229F40(s32 *arg0)
{
    s32 temp_a0;
    temp_a0 = *arg0;
    if (temp_a0 == -1) {
        func_0025E810(0, 1);
        func_0025E810(1, 1);
    } else {
        func_0025E810(find_character_animation_scale_key_index(temp_a0), 1);
    }
}
