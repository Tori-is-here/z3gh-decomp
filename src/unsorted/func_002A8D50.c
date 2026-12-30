#include "m2c_prelude.h"

M2C_UNK func_0029EB90();
M2C_UNK set_global_flag_001F35C0();
extern M2C_UNK D_0049D284[];
extern s8 D_004C6F10[];

extern void begin_fade_increment_with_callbacks();
s32 func_002A8D50(void)
{
    if (!(!(!(!((((char)(*(D_0049D284 + *D_004C6F10 * 0x484))) & 0x7F) == 0x7F))))) {
        func_0029EB90(1, 0);
        begin_fade_increment_with_callbacks(0xb, 0, 0);
    } else {
        func_0029EB90(2, 0);
    }
    set_global_flag_001F35C0();
    *((s8 *)(D_0049D284 + *D_004C6F10 * 0x484)) = 0;
    return 1;
}
