#include "m2c_prelude.h"

M2C_UNK collect_render_node_graph();
M2C_UNK release_file_request();
M2C_UNK release_file_work_reference();
M2C_UNK release_pool_block();
M2C_UNK retire_tcb_record();
extern s32 g_mode_reset_word_004284DC;

void func_002C1850(void)
{
    s32 cnt;
    s32 i;
    u8 *val;
    i = 0;
    cnt = 0;
    do {
        val = (u8 *)(*((s32 *)(g_mode_reset_word_004284DC + i + 0x38)));
        if (val) {
            retire_tcb_record(val);
            *((s32 *)(g_mode_reset_word_004284DC + i + 0x38)) = 0;
        }
        cnt++;
        i += 4;
    } while (cnt < 0x45);
    cnt = 0;
    i = 0;
    do {
        val = (u8 *)(*((s32 *)(g_mode_reset_word_004284DC + i)));
        if (val) {
            release_file_request(val, 0);
            *((s32 *)(g_mode_reset_word_004284DC + i)) = 0;
        }
        val = (u8 *)(*((s32 *)(g_mode_reset_word_004284DC + i + 0x1c)));
        if (val) {
            release_file_work_reference(val);
            *((s32 *)(g_mode_reset_word_004284DC + i + 0x1c)) = 0;
        }
        cnt++;
        i += 4;
    } while (cnt < 7);
    cnt = 0;
    i = 0;
    do {
        val = (u8 *)(*((s32 *)(g_mode_reset_word_004284DC + i + 0x168)));
        if (val) {
            collect_render_node_graph(val, 1);
            *((s32 *)(g_mode_reset_word_004284DC + i + 0x168)) = 0;
        }
        cnt++;
        i += 4;
    } while (cnt < 0x3c);
    *((s32 *)(g_mode_reset_word_004284DC + 0x27c)) = 3;
}
