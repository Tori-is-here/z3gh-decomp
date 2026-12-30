#include "m2c_prelude.h"

typedef struct { u8 pad[0x41]; s8 set; } Setup;
extern u8 D_00496098[];
extern const char D_00426A90[], D_00426AB0[], D_00426AD0[], D_00426AF0[];
extern s32 query_file_category_path_state(s32, const char *);
extern void func_002DB9C0(void);
extern void func_002E8830();
extern void begin_fade_increment_with_callbacks(s32, void *, void *);
extern void retire_tcb_record(void *);
static inline s32 ready(void)
{
    Setup *setup = (Setup *)D_00496098;
    const char *first[2] = {D_00426A90, D_00426AB0};
    const char *second[2] = {D_00426AD0, D_00426AF0};
    if (query_file_category_path_state(2, first[setup->set]) != 0)
        return 0;
    if (query_file_category_path_state(3, second[setup->set]) != 0)
        return 0;
    return 1;
}
void func_002E8750(void *task)
{
    if (ready() != 1)
        return;
    {
        func_002DB9C0();
        begin_fade_increment_with_callbacks(-1, func_002E8830, 0);
        retire_tcb_record(task);
    }
}
