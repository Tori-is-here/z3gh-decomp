#include "m2c_prelude.h"

M2C_UNK collect_render_node_graph();
M2C_UNK mark_render_active_entries_by_state_mask();
M2C_UNK retire_tcb_record();
extern u8 *D_00428338;
extern void *D_0042833C;
extern u8 *D_00543260[4];
extern u8 *D_00543270[6];

void func_0025EA50(void)
{
    s32 i;
    u8 *p;
    u8 **new_var;
    for (i = 0; i < 6; i++) {
        if (D_00543270[i] != 0) {
            retire_tcb_record(D_00543270[i]);
            D_00543270[i] = 0;
        }
    }

    for (i = 0; i < 4; i++) {
        p = D_00543260[i];
        if (p != 0) {
            if (*((u8 **)(p + 0x30)) != 0) {
                retire_tcb_record(*(new_var = (u8 **)(p + 0x30)));
                *new_var = 0;
            }
            retire_tcb_record(D_00543260[i]);
            D_00543260[i] = 0;
        }
    }

    mark_render_active_entries_by_state_mask(0x1000, 0x02000008, 0, 1);
    if (D_0042833C != 0) {
        collect_render_node_graph(D_0042833C, 1);
        D_0042833C = 0;
    }
    if (D_00428338 != 0) {
        retire_tcb_record(D_00428338);
        D_0042833C = 0;
    }
}
