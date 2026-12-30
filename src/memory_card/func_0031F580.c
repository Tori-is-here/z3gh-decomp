#include "am_mc.h"

/* Checks the card, then lists the files that match a path. */
s32 func_0031F580(s32 port, s32 slot, const char *path, void *table, s32 count)
{
    s32 result = func_0031F3C0(port, slot, 1);

    if (result != 0)
        return result;
    strcpy_001283D8(g_card_path, path);
    g_card_list = table;
    g_card_list_count = count;
    g_card_next = func_00320220;
    return result;
}
