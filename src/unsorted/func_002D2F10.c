#include "m2c_prelude.h"

s32 get_character_status_property_value();
extern s32 *D_004284E8;

s32 func_002D2F10(void) {
    return get_character_status_property_value(*D_004284E8, 8) >= 4;
}
