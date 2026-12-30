#include "m2c_prelude.h"

M2C_UNK func_002E8E80();
extern s8 D_00428074;
extern u8 *g_mode_reset_word_00428500;
typedef struct tcb_record tcb_record;
typedef void (*MenuTaskStep)(tcb_record *);
extern void func_002E9060(tcb_record *);

extern f32 D_0042803C;
void func_002E9070(u8 *arg0)
{
    u8 *temp_s0;
    temp_s0 = g_mode_reset_word_00428500;
    func_002E8E80();
    *((f32 *)(temp_s0 + 0x3b4)) += D_0042803C;
    if (!(*((f32 *)(temp_s0 + 0x3b4)) < 60.0f)) {
        *((f32 *)(temp_s0 + 0x3b4)) = 0.0f;
        *((MenuTaskStep *)(arg0 + 0x1C)) = (&func_002E9060 == 0) ? (0) : (&func_002E9060);
    }
}
