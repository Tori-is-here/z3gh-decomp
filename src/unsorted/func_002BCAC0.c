#include "m2c_prelude.h"

extern void *D_004284D0;
extern s16 D_0040E480[];
extern void *queue_file_read_by_id(s32, s32, s32);
void func_002BCAC0(s32 index)
{
    if (D_004284D0 == 0)
        D_004284D0 = queue_file_read_by_id((index < 0 ? 0xA67 : D_0040E480[index]) | 0x10000, 0, 1);
}
