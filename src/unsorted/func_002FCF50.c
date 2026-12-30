#include "m2c_prelude.h"

M2C_UNK collect_render_node_graph();
M2C_UNK enqueue_render_graph_record();
M2C_UNK release_pool_block();
M2C_UNK retire_tcb_record();
extern void *D_0042854C;

void func_002FCF50(void *arg0)
{
    s8 *g = D_0042854C;
    s32 *s;
    s32 i;
    if (arg0 != 0) {
        s = *((s32 **)(((s8 *)arg0) + 0x30));
        if (((void *)s[0x94 / 4]) != 0)
            enqueue_render_graph_record(s[0x94 / 4], 1);
        if (((void *)s[0]) != 0) {
            collect_render_node_graph(s[0], 1);
            s[0] = 0;
        }
        if (((void *)s[0x98 / 4]) != 0) {
            collect_render_node_graph(s[0x98 / 4], 1);
            s[0x98 / 4] = 0;
        }
        if (((void *)s[0x9C / 4]) != 0) {
            collect_render_node_graph(s[0x9C / 4], 1);
            s[0x9C / 4] = 0;
        }
        for (i = 0; i < 0x24; i++)
            enqueue_render_graph_record(s[i + 1], 1);

        release_pool_block(s);
        retire_tcb_record(arg0);
        *((s32 *)(g + 0x18)) = 0;
    }
}
