#include "m2c_prelude.h"

extern u8 *D_00428010;
extern u8 *D_00428014;
extern s32 D_00428018;

void set_resource_translation_context(u8 *arg0, s32 arg1) {
    D_00428010 = arg0;
    D_00428018 = arg1;
    D_00428014 = arg0 + M2C_FIELD(arg0, s32 *, 0x14);
}
