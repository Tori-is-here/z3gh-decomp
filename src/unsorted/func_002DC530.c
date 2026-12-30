#include "m2c_prelude.h"

typedef struct { u8 unknown_00[0x41]; s8 language; } Setup;
extern u8 D_00496098[];
extern const char D_00426A90[], D_00426AB0[], D_00426AD0[], D_00426AF0[];
extern s32 query_file_category_path_state(s32, const char *);
static inline s32 files_ready(void)
{
    Setup *setup = (Setup *)D_00496098;
    const char *first[2] = {D_00426A90, D_00426AB0};
    const char *second[2] = {D_00426AD0, D_00426AF0};

    if (query_file_category_path_state(2, first[setup->language]) != 0)
        return 0;
    if (query_file_category_path_state(3, second[setup->language]) != 0)
        return 0;
    return 1;
}
extern u8 *g_mode_reset_word_00428500;
extern void release_file_request(void *, s32);
extern void *queue_file_read_by_id(s32, void *, s32);
extern void func_002DC370();
void func_002DC530(void)
{
    u8 *scene = g_mode_reset_word_00428500;

    if (files_ready() != 1)
        return;
    {
        if (*(void **)(scene + 8)) {
            release_file_request(*(void **)(scene + 8), 0);
            *(void **)(scene + 8) = 0;
        }
        *(void **)(scene + 8) = queue_file_read_by_id(0x30067, 0, 0);
        *(void **)(scene + 0x370) = func_002DC370;
    }
}
