#include "m2c_prelude.h"

s32 find_motion_factory_entry();
extern s32 D_00428160;

typedef struct {
    s32 unk_0;
    s8 pad_4[0x1C];
    s32 unk_20;
    s8 pad_24[0x8];
    void *unk_2C;
} S_arg1;
typedef struct {
    s32 unk_0;
    s32 unk_4;
    s32 unk_8;
} S_temp_v0;
typedef struct {
    s8 pad_0[0x8974];
    s32 unk_8974;
} S_temp_a3;

s32 func_001CE5B0(void *arg0, S_arg1 *arg1)
{
    S_temp_v0 *temp_v0;
    temp_v0 = arg1->unk_2C;
    arg1->unk_0 = find_motion_factory_entry(
        *((s32 *)(((s8 *)(*((void **)(((S_temp_a3 *)(((u8 *)(temp_v0->unk_8 * 4)) + D_00428160))->unk_8974 +
                                      ((S_temp_v0 *)arg1->unk_2C)->unk_4 * 0x680 + 0xB88)))) +
                  4)),
        arg1->unk_20 + temp_v0->unk_0);
    return 1;
}
