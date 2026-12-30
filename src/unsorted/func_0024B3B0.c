#include "m2c_prelude.h"

M2C_UNK func_0024CF70();
M2C_UNK configure_character_animation_event();

void func_0024B3B0(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0xB9C) == 0x20) {
        func_0024CF70(0xE, arg0);
        configure_character_animation_event(arg0, M2C_FIELD(arg0, s32 *, 0x1350) + 2, 0x32);
    }
}
