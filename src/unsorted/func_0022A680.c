#include "m2c_prelude.h"

s32 * func_0021EC40();
M2C_UNK func_0025E810();
s32 find_character_animation_scale_key_index();

void func_0022A680(s32 *arg0) {
    s32 *temp_v0;

    temp_v0 = func_0021EC40(*arg0);
    *temp_v0 &= ~0x2000;
    func_0025E810(find_character_animation_scale_key_index(*arg0), 2);
}
