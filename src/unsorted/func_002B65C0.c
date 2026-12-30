#include "m2c_prelude.h"

M2C_UNK push_render_state_record();
M2C_UNK set_render_runtime_word_00231E00();
extern s32 D_004284C4;
extern void func_002B6550();

s32 func_002B65C0(void *arg0, void *arg1) {
    M2C_FIELD(arg0, f32 *, 0x30) = (f32) (1.0f + *M2C_FIELD(arg1, f32 **, 0x2C));
    set_render_runtime_word_00231E00(D_004284C4);
    push_render_state_record(0);
    M2C_FIELD(arg0, void **, 0x10) = (void *) func_002B6550;
    return 3;
}
