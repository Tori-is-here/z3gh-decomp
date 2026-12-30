#include "m2c_prelude.h"
typedef struct { s32 a; s16 b; s16 c; s32 d; s16 e; s16 f; s32 g; s32 h; } S24;
s32 func_00230260(s32);
void func_002952A0(void *, void *, void *, void *, S24 *, s32, s32, s32);
s32 acquire_render_record_node(s32, float);
void collect_render_node_graph(s32, s32);
s32 register_tcb(void *, s32, s32, s32, s32, void *);
void retire_tcb_record(s32);
extern S24 D_old_00456000;
extern u8 *g_mode_reset_word_004284DC;
extern u8 D_00426560[];
extern void func_002C2C80();
extern void func_002C4100();
void func_002C46C0(u8 *arg0)
{
    s32 n;
    u8 *work;
    void *f;
    if (func_00230260(*((s32 *)(g_mode_reset_word_004284DC + 0x1C0))) != 0xFF) {
        return;
    }
    if (((void *)(*((s32 *)(g_mode_reset_word_004284DC + 0x1C0)))) != 0) {
        collect_render_node_graph(*((s32 *)(g_mode_reset_word_004284DC + 0x1C0)), 1);
        *((s32 *)(g_mode_reset_word_004284DC + 0x1C0)) = 0;
    }
    if (*((s32 *)(g_mode_reset_word_004284DC + 0xA8))) {
        retire_tcb_record(*((s32 *)(g_mode_reset_word_004284DC + 0xA8)));
        *((s32 *)(g_mode_reset_word_004284DC + 0xA8)) = 0;
    }
    *((s32 *)(g_mode_reset_word_004284DC + 0x408)) = 0;
    work = g_mode_reset_word_004284DC;
    n = *((s32 *)(work + 0x408));
    {
        s16 c[12] = {22, 20, 0, -1, 23, 24, 0, -1, 255, 0, 0, 0};
        ((S24 *)c)->b = n + 0x25;
        ((S24 *)c)->e = n + 8 | 0x8000;
        func_002952A0(work + 0x38, work + 0x14C, work + 0x158, work + 0x168, (S24 *)c,
                     *((s32 *)(work + 0x274)), *((s32 *)(work + 0x278)), 0x600000);
        *((s32 *)(g_mode_reset_word_004284DC + 0x1BC)) = acquire_render_record_node(
            *((s32 *)(*((u8 **)(*((u8 **)(g_mode_reset_word_004284DC + 0x14C)) + 0x1C)) + 0x100)), 0.0f);
        *((s32 *)(g_mode_reset_word_004284DC + 0x9C)) = register_tcb(func_002C2C80, 0, *((s32 *)(g_mode_reset_word_004284DC + 0x274)) + 0x19,
                                                     2, *((s32 *)(g_mode_reset_word_004284DC + 0x278)), D_00426560);
        if (func_002C4100 == 0)
            f = 0;
        else
            f = func_002C4100;
        *((void **)(arg0 + 0x1C)) = f;
    }
}
