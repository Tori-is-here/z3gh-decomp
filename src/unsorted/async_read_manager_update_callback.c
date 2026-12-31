#include "m2c_prelude.h"

typedef struct Task {
    u8 unknown_00[0x20];
    u8 data[0x52];
    s16 kind;
} Task;

typedef struct Config {
    u8 unknown_00[0x68];
    u32 flags;
} Config;

extern s32 (*D_004279F0[2])(u8 *);
extern Config *g_async_read_runtime_config_pointer_00427A00;
extern u8 *g_render_data_base;
extern void func_002176E0(Task *);

static inline s32 is_running(void)
{
    u8 *render = g_render_data_base;

    return !((render ? *(s32 *)(render + 0x892C) : 0) |
             (render ? *(s8 *)(render + 0x8AF2) && *(f32 *)(render + 0x895C) > 0.0f : 0));
}

void async_read_manager_update_callback(Task *task)
{
    u32 flags = g_async_read_runtime_config_pointer_00427A00->flags;
    u8 *data = task->data;
    s32 (*update)(u8 *) = D_004279F0[task->kind];

    if (flags & 4) {
        func_002176E0(task);
        return;
    }
    if (!is_running())
        return;
    if (!update(data))
        return;
    func_002176E0(task);
}
