#include "m2c_prelude.h"

M2C_UNK func_002458E0();
M2C_UNK func_00245F20();
extern u8 *D_00427A54;
extern u8 *D_00428160;

void update_character_runtime_record_mode_0x80(u8 *arg0)
{
    s32 t1;
    s32 mode;
    u8 *rec;
    u8 *blk;
    u8 *a2;
    u8 *a1;
    t1 = *((s32 *)(arg0 + 0x20));
    mode = *((s32 *)(arg0 + 0x24));
    rec = D_00427A54 + (t1 << 7);
    blk = D_00428160 + t1 * 0x2030;
    a2 = blk + 0x830;
    a1 = *((u8 **)(blk + 0x1B84));
    switch (mode) {
    case 0:
        *((s16 *)(rec + 0x34)) = (s16)(*((s32 *)(a2 + 0xBA4)));
        *((s32 *)(rec + 0x2C)) = (s32)(*((s32 *)(rec + 0x2C)) & ~0x80);
        *((s16 *)(rec + 0x36)) = (s16)(*((s32 *)(a2 + 0x1CFC)));
        func_002458E0(*((s32 *)(arg0 + 0x20)), a1, a2, rec);
        break;

    case 1: {
        s32 v;
        v = *((s16 *)(arg0 + 0x28));
        if (v < 8) {
            *((s16 *)(rec + 0x34)) = v;
        }
        *((s16 *)(rec + 0x36)) = (s16)(*((s32 *)(a1 + 0x1CFC)));
        *((s32 *)(rec + 0x2C)) = (s32)(*((s32 *)(rec + 0x2C)) | 0x80);
        func_002458E0(*((s32 *)(arg0 + 0x20)), a1, a2, rec);
        func_00245F20(*((s32 *)(arg0 + 0x20)));
    } break;
    }
}
