#include "m2c_prelude.h"

M2C_UNK func_001F3610();
M2C_UNK func_001F3620();
f32 func_002B7BA0();
extern void func_00310A70(const f32 *center, f32 *tint, u8 *resource, s32 index, s32 translation);
M2C_UNK begin_fade_decrement();
M2C_UNK call_sif_rpc_operation_0x14();
M2C_UNK cleanup_audio_routes();
M2C_UNK retire_tcb_record();
M2C_UNK retire_tcb_records_for_callback_slot();
typedef struct { s32 f0; s32 f4; f32 t; u8 pad[0xE4]; s32 f0F0; } Obj;
extern Obj *g_mode_reset_word_0042855C;
extern u8 D_0058664E[];
extern s8 D_0046A5D6[];

extern void begin_fade_increment_with_callbacks();
void func_00311B30(void)
{
    f32 p[4];
    f32 c[4];
    Obj *o;
    f32 t;
    o = g_mode_reset_word_0042855C;
    o->t += func_002B7BA0();
    p[0] = 320.0f;
    p[1] = 400.0f;
    p[3] = 1.0f;
    c[0] = 1.0f;
    c[1] = 1.0f;
    c[2] = 1.0f;
    c[3] = 1.0f;
    p[2] = 0.0f;
    t = g_mode_reset_word_0042855C->t;
    if (90.0f < t && t < 220.0f) {
        func_00310A70(p, c, (u8 *)((u32)g_mode_reset_word_0042855C->f0F0), 3, 0x800000);
    }
    o = g_mode_reset_word_0042855C;
    if (*((u16 *)(D_0058664E + *D_0046A5D6 * 0xB8)) & 8 || !(o->t < 960.0f)) {
        cleanup_audio_routes(1, *D_0046A5D6);
        call_sif_rpc_operation_0x14(0);
        retire_tcb_records_for_callback_slot(o->f4);
        begin_fade_decrement(0xB, 0);
        begin_fade_increment_with_callbacks(0xa, 0, 0);
        func_001F3620(0xC, 0);
        func_001F3610();
        if (o->f0 != 0) {
            retire_tcb_record(o->f0);
            o->f0 = 0;
        }
    }
}
