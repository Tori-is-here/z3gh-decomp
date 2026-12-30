#include "m2c_prelude.h"

void func_002BD700(void);
void func_00311100(void);
void release_pool_block(void *);
void retire_tcb_record(s32);
extern s32 *g_mode_reset_word_0042855C;
extern u8 D_0049612D[];
extern u8 D_0049C020[];
extern u8 D_004C6F39[];

void func_003129E0(void)
{
    s32 *s0;
    u8 *base;
    s32 idx;
    s0 = g_mode_reset_word_0042855C;
    base = D_0049C020;
    idx = (s0 + 6)[s0[9]];
    if (D_004C6F39[idx] < D_0049612D[idx * 40]) {
        (base + 0x2AF19)[idx]++;
    }
    func_00311100();
    if (((void *)s0[0]) != 0) {
        retire_tcb_record(s0[0]);
        s0[0] = 0;
    }
    if (g_mode_reset_word_0042855C != 0) {
        release_pool_block(g_mode_reset_word_0042855C);
        g_mode_reset_word_0042855C = 0;
    }
    func_002BD700();
}
