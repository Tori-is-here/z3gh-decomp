#include "m2c_prelude.h"
#include "task_callback.h"

s32 func_001EA810();
M2C_UNK initialize_mode_render_state();
M2C_UNK initialize_render_graph_pool_contents();
extern void func_001B20F0();

void func_001B2300(u8 *arg0)
{
    if (func_001EA810() == 0) {
        return;
    }
    initialize_render_graph_pool_contents();
    initialize_mode_render_state();
    M2C_FIELD(arg0, TaskCallback *, 0x1C) = checked_callback(func_001B20F0);
}
