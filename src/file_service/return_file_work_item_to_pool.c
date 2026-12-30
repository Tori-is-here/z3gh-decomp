#include "am_cdfs.h"

void return_file_work_item_to_pool(FileWork *work)
{
    if (work->owns_buffer != 0 && work->buffer != 0)
        release_pool_block(work->buffer);
    work->path[0] = 0;
    work->references = -1;
    work->buffer = 0;
    work->status = FILE_STATUS_QUEUED;
    g_file_work_stack[--g_file_works_used] = work;
}
