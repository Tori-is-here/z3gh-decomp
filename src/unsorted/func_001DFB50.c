#include "m2c_prelude.h"

void func_001D6E50(u8 *);
M2C_UNK func_001E3830();
M2C_UNK func_001E2BE0();
M2C_UNK advance_character_animation_transition_timer();
extern void *g_render_data_base;

void func_001DFB50(u8 *arg0)
{
    void *temp_s0;
    temp_s0 = g_render_data_base;
    func_001E2BE0();
    if ((0 != M2C_FIELD(temp_s0, s8 *, 0x8AED)) || (M2C_FIELD(temp_s0, s32 *, 0x8938) != 4))
    {
        if (arg0 != NULL)
        {
        }
        return;
    }
    func_001D6E50((u8 *) ((u32) arg0));
    advance_character_animation_transition_timer(arg0);
    func_001E3830(arg0);
}
