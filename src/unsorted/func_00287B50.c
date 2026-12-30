#include "m2c_prelude.h"
#include "task_callback.h"

M2C_UNK func_002866E0();
s32 build_render_node_from_source(void *, f32);
M2C_UNK set_resource_translation_context();

extern s16 D_00427C48[2];
extern s32 D_00427EB8;
extern f32 D_0042803C;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern void *g_mode_reset_word_004283BC;
extern void func_00287360();

void func_00287B50(void *arg0)
{
    s16 sp5C[2];
    s32 resource;
    f32 temp_f1;
    s32 temp_s3;
    void *temp_s0;
    void *temp_s2;
    temp_s0 = *((void **)(((s8 *)arg0) + 0x30));
    func_002866E0(temp_s0);
    temp_f1 = *((f32 *)(((s8 *)temp_s0) + 0xC)) - D_0042803C;
    *((f32 *)(((s8 *)temp_s0) + 0xC)) = temp_f1;
    if (temp_f1 > 0.0f) {
        return;
    }
    *(((s8 *)temp_s0) + 2) = 2;
    *(((s8 *)temp_s0) + 8) = 2;
    temp_s2 = g_mode_reset_word_004283BC;
    sp5C[0] = D_00427C48[0];
    sp5C[1] = D_00427C48[1];
    temp_s3 = *(((s8 *)temp_s0) + 4);
    resource = *((s32 *)(((s8 *)temp_s2) + 0xC));
    D_004282F8 = resource;
    D_00428300 = 0x6000;
    D_004282FC = 0;
    set_resource_translation_context(resource, 0x6000);
    D_00427EB8 = 0;
    *((s32 *)(((s8 *)temp_s0) + 0x38)) = build_render_node_from_source(
        (*((void ***)(((s8 *)(*((void **)(((s8 *)temp_s2) + 8)))) + 0x14)))[sp5C[(s16)temp_s3]], 0.0f);
    *((TaskCallback *)(((s8 *)arg0) + 0x1C)) = checked_callback(func_00287360);
}
