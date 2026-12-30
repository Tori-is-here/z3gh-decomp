#include "m2c_prelude.h"

void func_002A4B30(s32);
void func_002BD700(void);
void func_00300290(void);
void collect_render_node_graph(s32, s32);
void release_character_resource_context(s32);
void release_file_request(s32, s32);
void release_file_work_reference(s32);
void release_pool_block(void *);
void retire_tcb_record(s32);
extern u8 *g_mode_reset_word_004284DC;

extern s8 D_0046A5B1[];
void func_002C5530(void)
{
    s32 i;
    s32 a;
    if (g_mode_reset_word_004284DC == 0) {
        return;
    }
    for (i = 0; i < 0x45; i++) {
        a = *((s32 *)(g_mode_reset_word_004284DC + i * 4 + 0x38));
        if (((void *)a) != 0) {
            retire_tcb_record(a);
        }
    }

    for (i = 0; i < 7; i++) {
        a = ((s32 *)g_mode_reset_word_004284DC)[i];
        if (((void *)a) != 0)
            release_file_request(a, 0);
        a = *((s32 *)(g_mode_reset_word_004284DC + i * 4 + 0x1C));
        if (((void *)a) != 0)
            release_file_work_reference(a);
    }

    for (i = 0; i < 0x3C; i++) {
        a = *((s32 *)(g_mode_reset_word_004284DC + i * 4 + 0x168));
        if (((void *)a) != 0)
            collect_render_node_graph(a, 1);
    }

    a = *((s32 *)(g_mode_reset_word_004284DC + 0x258));
    if (((void *)a) != 0)
        release_character_resource_context(a);
    a = *((s32 *)(g_mode_reset_word_004284DC + 0x25C));
    if (a != 0)
        func_002A4B30(a);
    func_002BD700();
    if (*D_0046A5B1 != 6 || *((s32 *)(g_mode_reset_word_004284DC + 0x280)) != 0) {
        func_00300290();
    }
    release_pool_block(g_mode_reset_word_004284DC);
    g_mode_reset_word_004284DC = 0;
}
