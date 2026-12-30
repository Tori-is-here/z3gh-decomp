#include "m2c_prelude.h"

s32 func_0021E7B0();
M2C_UNK render_record_if_active();
M2C_UNK set_render_dispatch_mode();
M2C_UNK set_resource_translation_context();
extern void *D_00427A04;
extern s32 D_00427EB8;
extern void *D_00428160;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;

void func_0023D990(void *arg0)
{
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 new_var2[2];
    void *temp_s1;
    void **new_var;
    temp_s1 = D_00427A04;
    new_var = (void **)(((s8 *)arg0) + 0x30);
    if (*(((s8 *)D_00428160) + 0x89b5) == 1) {
        return;
    }
    if (func_0021E7B0(8) == 0) {
        return;
    }
    set_render_dispatch_mode(1);
    temp_a0 = *((s32 *)(((s8 *)temp_s1) + 0x1110));
    D_004282F8 = temp_a0;
    D_00428300 = 0x04010000;
    D_004282FC = (D_004282FC = 0);
    set_resource_translation_context(temp_a0, 0x04010000);
    D_00427EB8 = 0;
    D_00427EB8 = 0;
    temp_a0_2 = *((s32 *)(((s8 *)(*((void **)(((s8 *)arg0) + 0x30)))) + 0x1C));
    if (((void *)temp_a0_2) != 0) {
        render_record_if_active(temp_a0_2);
    }
    new_var2[0] = 0;
    new_var2[1] = 0;
    do {
        temp_a0_3 = *((s32 *)(((s8 *)(((s8 *)(*new_var)) + new_var2[1])) + 0xC));
        if (((void *)temp_a0_3) != 0) {
            render_record_if_active(temp_a0_3);
        }
        new_var2[1] += 4;
        new_var2[0] += 1;
    } while (new_var2[0] < 4);
    set_render_dispatch_mode(0);
}
