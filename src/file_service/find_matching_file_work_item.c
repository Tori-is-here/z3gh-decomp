#include "am_cdfs.h"

/* Finds the shared file with the same entry number and path. */
FileWork *find_matching_file_work_item(FileRequest *request)
{
    s32 i;
    s32 entry = (u16)request->id;
    FileWork *work;

    for (i = 0, work = g_file_works; i < g_file_work_count; i++, work++) {
        if (work->entry == entry && strncmp_001287D8(work->path, request->path, FILE_PATH_SIZE - 1) == 0)
            return work;
    }
    return 0;
}
