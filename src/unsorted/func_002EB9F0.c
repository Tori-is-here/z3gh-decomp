#include "m2c_prelude.h"

typedef struct State { s32 unknown_00; s32 unknown_04; s32 unknown_08; s32 unknown_0C; s32 unknown_10; s32 unknown_14; } State;
extern State *g_mode_reset_word_00428518;
extern s16 D_0042851C;
extern const char D_00426CD8[];
extern void release_pool_block(void *);
extern void *allocate_pool_block(s32, u32, const char *, s32);
extern s32 func_002B0120(s32);
void func_002EB9F0(void)
{
    s32 i;
    if (g_mode_reset_word_00428518 != 0)
        release_pool_block(g_mode_reset_word_00428518);
    g_mode_reset_word_00428518 = allocate_pool_block(sizeof(State), 0, D_00426CD8, 0x47);
    memset(g_mode_reset_word_00428518, 0, sizeof(State));
    g_mode_reset_word_00428518->unknown_08 = 0;
    g_mode_reset_word_00428518->unknown_0C = -1;
    g_mode_reset_word_00428518->unknown_10 = 0;
    for (i = 0; i < 37; i++) {
        if (func_002B0120(i) != 0) {
            D_0042851C ^= 1;
            break;
        }
    }
}
