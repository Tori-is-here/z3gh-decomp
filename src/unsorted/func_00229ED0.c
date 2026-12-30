#include "m2c_prelude.h"

M2C_UNK func_0023E270();
M2C_UNK func_0023E300();
s32 find_character_animation_scale_key_index();

void func_00229ED0(s32 *arg0) {
    if (find_character_animation_scale_key_index(*arg0) & 1) {
        func_0023E300(0x1C);
        func_0023E270(0x1C, arg0);
        return;
    }
    func_0023E300(0x1A);
    func_0023E270(0x1A, arg0);
}
