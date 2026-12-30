#include "am_cdfs.h"

FileWork *take_free_file_work_item(void)
{
    if (g_file_works_used >= g_file_work_count)
        return 0;
    return g_file_work_stack[g_file_works_used++];
}
