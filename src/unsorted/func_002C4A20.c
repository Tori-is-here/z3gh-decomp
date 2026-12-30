#include "m2c_prelude.h"

typedef struct { s32 a[6]; } S24;
typedef struct { s32 a[4]; s32 b; s32 c; s32 d[6]; } Req;

s32 func_00230260(s32);
void func_002952A0(void *, void *, void *, void *, void *, s32, s32, s32);
void func_002C7BD0(Req *);
void collect_render_node_graph(s32, s32);
void retire_tcb_record(s32);
extern S24 D_old_00455DA0;
extern u8 *g_mode_reset_word_004284DC;
extern void func_002C4960();

void func_002C4A20(void *arg0)
{
    s16 c[12] = {28, 22, -32748, -1, 32, 25, -32750, -1, 255, 0, 0, 0};
    Req req;
    void *f;
    if (func_00230260(*((s32 *)(g_mode_reset_word_004284DC + 0x1D4))) != 0xFF) {
        return;
    }
    retire_tcb_record(*((s32 *)(g_mode_reset_word_004284DC + 0xB0)));
    *((s32 *)(g_mode_reset_word_004284DC + 0xB0)) = 0;
    if (((void *)(*((s32 *)(g_mode_reset_word_004284DC + 0x1D4)))) != 0) {
        collect_render_node_graph(*((s32 *)(g_mode_reset_word_004284DC + 0x1D4)), 1);
        *((s32 *)(g_mode_reset_word_004284DC + 0x1D4)) = 0;
    }
    if (*((s32 *)(g_mode_reset_word_004284DC + 0xC0)) != 0) {
        retire_tcb_record(*((s32 *)(g_mode_reset_word_004284DC + 0xC0)));
        *((s32 *)(g_mode_reset_word_004284DC + 0xC0)) = 0;
    }
    req.c = 1;
    req.b = 3;
    func_002C7BD0(&req);
    func_002952A0(g_mode_reset_word_004284DC + 0x38, g_mode_reset_word_004284DC + 0x14C, g_mode_reset_word_004284DC + 0x158, g_mode_reset_word_004284DC + 0x168, c,
                 *((s32 *)(g_mode_reset_word_004284DC + 0x274)), *((s32 *)(g_mode_reset_word_004284DC + 0x278)), 0x600000);
    if (func_002C4960 == 0) {
        f = 0;
    } else {
        f = func_002C4960;
    }
    *((void **)(((u8 *)arg0) + 0x1C)) = f;
}
