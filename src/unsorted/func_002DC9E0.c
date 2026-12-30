#include "m2c_prelude.h"

typedef struct { u8 pad[0x41]; s8 set; } Setup;
extern u8 D_00496098[];
extern const char D_00426A90[], D_00426AB0[], D_00426AD0[], D_00426AF0[];
extern s32 query_file_category_path_state(s32, const char *);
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
s32 func_002DC9E0(void)
{
    return ready();
}
