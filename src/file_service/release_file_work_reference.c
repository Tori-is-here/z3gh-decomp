#include "am_cdfs.h"

/* Drops one reference to a shared file, and frees it after the last. */
void release_file_work_reference(FileWork *work)
{
    work->references--;
    if (work->references <= 0)
        return_file_work_item_to_pool(work);
}
