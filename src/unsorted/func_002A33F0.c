#include "m2c_prelude.h"

typedef struct Request { u8 unknown_00[4]; s16 state; } Request;
typedef struct State { s32 unknown_00; Request *request; } State;
extern State *g_mode_reset_word_0042846C;
extern u8 D_0049C020[];
extern u8 D_0046A680[];
extern void set_global_flag_001F35C0(void);
extern s32 call_sif_rpc_operation_0x21(s32);
extern s32 call_sif_rpc_operation_0x14(s32);
extern void cleanup_audio_routes(s32);
extern void func_00294F40(void *, s32, void *, s32);
extern void func_002A31E0();
void func_002A33F0(u8 *task)
{
    if (g_mode_reset_word_0042846C->request->state != 3)
        return;
    set_global_flag_001F35C0();
    call_sif_rpc_operation_0x21(-1);
    call_sif_rpc_operation_0x14(0);
    cleanup_audio_routes(-1);
    memcpy(D_0049C020, D_0046A680, 0x2B180);
    func_00294F40(task, 10, func_002A31E0, 0);
}
