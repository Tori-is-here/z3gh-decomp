#include "am_cdfs.h"

/* -2: the category has another path, -1: it is loading, 0: it is ready.
 * A null path stands for the path asked for last. */
s32 query_file_category_path_state(s32 index, const char *path)
{
    FileCategory *category = &g_file_categories[index];

    if (path == 0)
        path = category->wanted_path;
    if (strncmp_001287D8(category->path, path, FILE_PATH_SIZE - 1) != 0)
        return -2;
    return -((category->flags & CATEGORY_LOADING) != 0);
}
