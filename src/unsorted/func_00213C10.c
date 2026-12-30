#include "m2c_prelude.h"
#include "vu_inline.h"

M2C_UNK func_0020C300();
M2C_UNK func_0020C3C0();
void func_0020F600(void *, void *, s32, float);
extern void func_0020F8C0(void *output, const void *source, const void *position, s32 mode);
M2C_UNK dispatch_descriptor_record_phase_callbacks();
M2C_UNK initialize_identity_matrix();
M2C_UNK pop_vu_register_states();
M2C_UNK push_vu_register_state();
M2C_UNK set_descriptor_context_pointer();
M2C_UNK set_resource_translation_context();
M2C_UNK transform_vectors_with_vu_matrix();
extern s32 D_00427EB8;
extern s32 D_00428160;

typedef struct { u8 pad[0x10]; s32 x10; u8 pad2[8]; s16 x1c; } S;
void func_00213C10(S *arg0)
{
    float sp80[4] __attribute__((aligned(16)));
    float sp40[4][4] __attribute__((aligned(16)));
    s16 temp_a2;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_v1;
    u8 *temp_s1;
    u8 *temp_s0;
    temp_s1 = ((u8 *)arg0) + 0x20;
    temp_a2 = arg0->x1c;
    temp_s0 = (unsigned char *)(D_00428160 + temp_a2 * 0x2030 + 0x830);
    if (arg0->x10 != 0) {
        D_00427EB8 = 0;
        temp_a0 = *((s32 *)(temp_s1 + 0x20));
        if (temp_a0 != 0) {
            set_resource_translation_context(temp_a0, *((s32 *)(temp_s1 + 0x28)), temp_a2);
        }
        temp_a0_2 = *((s32 *)(temp_s1 + 0x24));
        if (temp_a0_2 != 0) {
            set_descriptor_context_pointer(temp_a0_2);
        }
        {
            u8 *vu_ptr0 = (u8 *)(&sp80);
            vu_copy(vu_ptr0, temp_s1);
        }
        temp_v1 = *((s32 *)(temp_s1 + 0x2C));
        if (temp_v1 & 1) {
            if (temp_v1 & 0x40) {
                func_0020F600(&sp80, *((u8 **)(temp_s0 + 0x1354)), *((s32 *)(temp_s1 + 0x3C)),
                             *((f32 *)(temp_s1 + 8)));
            } else {
                func_0020F600(&sp80, temp_s0, *((s32 *)(temp_s1 + 0x3C)), *((f32 *)(temp_s1 + 8)));
            }
        }
        initialize_identity_matrix(&sp40);
        func_0020F8C0(&sp40, 0, &sp80, 7);
        push_vu_register_state(D_00428160 + 0x60);
        transform_vectors_with_vu_matrix(&sp40);
        func_0020C3C0(0);
        {
            u8 *vu_ptr0 = (u8 *)(&sp40);
            vu_load_transform(vu_ptr0);
        }
        dispatch_descriptor_record_phase_callbacks(arg0->x10);
        pop_vu_register_states(1);
        func_0020C300();
    }
}
