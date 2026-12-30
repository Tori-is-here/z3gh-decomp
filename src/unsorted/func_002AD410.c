#include "m2c_prelude.h"

M2C_UNK release_file_work_reference();
extern u8 D_0055FCE0[];

void func_002AD410(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
    s32 *entry;
    u8 *old;
    entry = (s32 *)(D_0055FCE0 + ((arg0 << 4) - arg0 << 4) + (arg1 * 3 << 3));
    old = (u8 *)entry[2];
    if (old != 0) {
        release_file_work_reference(old);
        entry[2] = 0;
    }
    entry[2] = arg2;
    entry[4] = arg3;
}
