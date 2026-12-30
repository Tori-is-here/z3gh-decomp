#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct { u16 flags; u8 pad[0xB6]; } S;
typedef struct { u8 pad[0x1C]; void *cb; } T;
typedef struct { T *p0; s32 pad; f32 f8; } G;
f32 func_002B7BA0(void);
void func_00310E40(void);
s32 audio_routes_all_report_state_0_or_5(s32);
void call_sif_rpc_operation_0x14(s32);
void cleanup_audio_routes(s32);
void register_tcb(void *, s32, s32, s32, s32, void *);
extern G *g_mode_reset_word_0042855C;
extern S D_0058664E[];
extern s8 D_0046A5D6[];
extern u8 D_004274D8[];
extern void func_00311A20();
extern void func_003120F0();

extern void func_00310E40();
void func_00312320(void)
{
    G *g = g_mode_reset_word_0042855C;
    T *t;
    g->f8 += func_002B7BA0();
    func_00310E40();
    g = g_mode_reset_word_0042855C;
    if (D_0058664E[*D_0046A5D6].flags & 8 ||
        !(g->f8 < 1650.0f) && audio_routes_all_report_state_0_or_5(1) != 0) {
        D_0058664E[*D_0046A5D6].flags = 0;
        call_sif_rpc_operation_0x14(0);
        cleanup_audio_routes(1);
        t = g->p0;
        set_task_callback(t, func_003120F0);
        g->f8 = 1100.0f;
        register_tcb(func_00311A20, 0, 0x5000, 0x4000, 2, D_004274D8);
    }
}
