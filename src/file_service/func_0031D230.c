#include "am_cdfs.h"

/* Releases every request that has a path. */
void func_0031D230(s32 mode)
{
    FileRequest *request = g_file_requests;
    s32 i;

    for (i = 0; i < g_file_request_count; i++, request++) {
        if (request->path[0] != 0)
            release_file_request(request, mode);
    }
}
