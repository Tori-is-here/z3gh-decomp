#include "m2c_prelude.h"

M2C_UNK collect_render_node_graph();
M2C_UNK memset_00125858();
M2C_UNK retire_tcb_record();
extern s32 D_0057E800[];
extern s32 D_0057E858[];
extern s32 D_0057E85C[];

void func_002F3A90(void)
{
    if (((void *)(*D_0057E800)) != 0) {
        retire_tcb_record(*D_0057E800);
    }
    if (((void *)(*D_0057E858)) != 0) {
        collect_render_node_graph(*D_0057E858, 1);
    }
    if (*D_0057E85C != 0) {
        collect_render_node_graph(*D_0057E85C, 1);
    }
    memset_00125858(D_0057E800, 0, 0x6C);
}
