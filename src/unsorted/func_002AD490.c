#include "m2c_prelude.h"

M2C_UNK release_file_work_reference();
extern u8 D_0055FCE0[];

void func_002AD490(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
    s32 *entry;
    u8 *old;
    entry = (s32 *)(D_0055FCE0 + ((arg0 << 4) - arg0 << 4) + (arg1 * 3 << 3));
    old = (u8 *)entry[3];
    if (old != 0) {
        release_file_work_reference(old);
        entry[3] = 0;
    }
    entry[3] = arg2;
    entry[5] = arg3;
}
