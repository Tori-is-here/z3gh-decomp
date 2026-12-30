#include "m2c_prelude.h"
#include "character_script_runtime.h"
M2C_UNK func_00210B00();
M2C_UNK func_00210B90();
M2C_UNK retire_tcb_record();
extern s8 D_00428074;
extern u8 *D_00428160;

void func_00260E60(u8 *arg0)
{
    u8 *p = arg0 + 0x30;
    s32 busy;
    f32 step;
    f32 t;
    s32 temp_a1;
    s32 temp_a3;
    s32 offset;
    if (D_00428160 != 0) {
        busy = *((s32 *)(D_00428160 + 0x892C));
    } else {
        busy = 0;
    }
    if (busy == 0) {
        if (*((f32 *)(p + 8)) != -1.0f) {
            if (D_00428160 != 0) {
                step = *((f32 *)(D_00428160 + 0x8930));
            } else {
                step = (D_00428074 != 3) ? (1.0f) : (1.2f);
            }
            t = *((f32 *)(p + 4)) + step;
            *((f32 *)(p + 4)) = *((f32 *)(p + 4)) + step;
            if (!(t < *((f32 *)(p + 8)))) {
                retire_tcb_record(arg0);
            }
        }
        temp_a1 = *((s32 *)(((u8 *)(*((s32 *)(p + 0x10)) * 4)) + ((u32)D_00428160) + 0x8974));
        temp_a3 = *((s32 *)(p + 0x18));
        offset = temp_a1 + temp_a3 * 0x680 + 0x650;
        if (temp_a3 == 1) {
            func_00210B00(*((s32 *)p), offset, *((s32 *)(p + 0x14)));
        } else {
            func_00210B90(*((s32 *)p), temp_a1, *((s32 *)(p + 0x14)));
        }
    }
}
