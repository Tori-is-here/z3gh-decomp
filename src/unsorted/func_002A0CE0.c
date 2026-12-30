#include "m2c_prelude.h"

M2C_UNK collect_render_node_graph();
M2C_UNK release_file_request();
M2C_UNK release_file_work_reference();
M2C_UNK release_pool_block();
M2C_UNK retire_tcb_record();
extern s32 g_mode_reset_word_00428464;

void func_002A0CE0(void)
{
    s32 i;
    s32 off;
    u8 *val;
    i = 0;
    off = 0;
    do {
        val = (u8 *)(*((s32 *)(g_mode_reset_word_00428464 + off + 0x20)));
        if (val != 0) {
            retire_tcb_record(val);
        }
        i++;
        off += 4;
    } while (i < 0xE);
    off = 0;
    i = 0;
    do {
        val = (u8 *)(*((s32 *)(g_mode_reset_word_00428464 + i)));
        if (val != 0) {
            release_file_request(val, 0);
        }
        val = (u8 *)(*((s32 *)(g_mode_reset_word_00428464 + i + 0x10)));
        if (val != 0) {
            release_file_work_reference(val);
        }
        off++;
        i += 4;
    } while (off < 4);
    off = 0;
    i = 0;
    do {
        val = (u8 *)(*((s32 *)(g_mode_reset_word_00428464 + i + 0x68)));
        if (val != 0) {
            collect_render_node_graph(val, 1);
        }
        off++;
        i += 4;
    } while (off < 0x4D);
    release_pool_block(g_mode_reset_word_00428464);
    g_mode_reset_word_00428464 = 0;
}
