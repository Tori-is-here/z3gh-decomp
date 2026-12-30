#include "m2c_prelude.h"
#include "task_callback.h"

f32 func_002B7BA0(void);
void FUN_old_00305590(void);
s32 audio_routes_all_report_state_0_or_5(s32);
void call_sif_rpc_operation_0x14(s32);
void cleanup_audio_routes(s32);
void register_tcb(void *, s32, s32, s32, s32, void *);
void request_audio_resource_on_route(s32, s32, s32);
typedef struct { void *p0; s32 pad; f32 f8; } G;
extern G *g_mode_reset_word_0042855C;
typedef struct { u16 flags; u8 pad[0xB6]; } E;
extern E D_0058664E[];
extern s8 D_0046A5D6[];
extern u8 D_004274D8[];
extern void func_00311A20();
extern void func_003120F0();
extern void func_00312320();

extern void func_00310E40();
extern void func_0012E450(f32);
extern void set_audio_route_state();
void func_00312450(u8 *arg0)
{
    G *g;
    g = g_mode_reset_word_0042855C;
    g->f8 = g->f8 + func_002B7BA0();
    func_00310E40();
    if (!(g->f8 < 1400.0f)) {
        func_0012E450(1.0f);
        set_audio_route_state(1, 0);
        request_audio_resource_on_route(1, 0x21059, 0);
        set_task_callback(arg0, func_00312320);
    }
    g = g_mode_reset_word_0042855C;
    if (D_0058664E[*D_0046A5D6].flags & 8 ||
        !(g->f8 < 1650.0f) && audio_routes_all_report_state_0_or_5(1) != 0) {
        D_0058664E[*D_0046A5D6].flags = 0;
        call_sif_rpc_operation_0x14(0);
        cleanup_audio_routes(1);
        {
            u8 *p;
            p = g->p0;
            set_task_callback(p, func_003120F0);
            g->f8 = 1100.0f;
        }
        register_tcb(&func_00311A20, 0, 0x5000, 0x4000, 2, D_004274D8);
    }
}
