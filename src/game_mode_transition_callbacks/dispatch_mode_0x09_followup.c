#include "m2c_prelude.h"
#include "mode_exit.h"

M2C_UNK func_0029F320();
M2C_UNK func_002A3580();
M2C_UNK func_002F6F90();
M2C_UNK begin_fade_decrement_with_callbacks();
M2C_UNK call_sif_rpc_operation_0x14();
M2C_UNK call_sif_rpc_operation_0x21();
M2C_UNK cleanup_audio_routes();
s32 register_tcb();
extern s32 global_flag_004281E8;
extern s8 D_00420CC8[];
extern s32 g_fade_ready_004281EC;
extern s32 D_004281F0;
extern s32 D_0042820C;
extern void func_001EAD10();
extern void advance_story_mode_handoff();

typedef struct Obj
{
  u8 pad[0x1C];
  s32 cb;
} Obj;

static inline void set_cb(Obj *obj, void (*cb)())
{
  obj->cb = (cb == 0) ? 0 : (s32) cb;
}

void dispatch_mode_0x09_followup(u8 *arg0)
{
    if (!leave_mode_if_requested() && g_fade_ready_004281EC != 0) {
        set_cb((Obj *)arg0, &advance_story_mode_handoff);
        switch (D_004281F0) {
        case 6:
            *D_0046A624 = 1;
            func_002A3580(D_004281F0);
            break;

        case 8:
            *D_0046A624 = 1;
            func_0029F320(D_004281F0);
            break;

        case 13:
            *D_0046A624 = 1;
            D_0042820C = register_tcb(&func_001EAD10, 0, 0x1000, 2, 2, D_00420CC8);
            global_flag_004281E8 = 1;
            call_sif_rpc_operation_0x21(-1);
            call_sif_rpc_operation_0x14(0);
            cleanup_audio_routes(-1);
            begin_fade_decrement_with_callbacks(-1, 0, 0);
            break;

        case 10:
            *D_0046A624 = 1;
            func_002F6F90(D_004281F0);
            break;
        }
    }
}
