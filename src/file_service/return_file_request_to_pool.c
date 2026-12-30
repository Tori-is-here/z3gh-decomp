#include "am_cdfs.h"

void return_file_request_to_pool(FileRequest *request)
{
    if (request->owns_buffer != 0 && request->buffer != 0)
        release_pool_block(request->buffer);
    request->owns_buffer = 1;
    request->path[0] = 0;
    request->work = 0;
    request->sectors = 0;
    request->buffer = 0;
    request->status = FILE_STATUS_QUEUED;
    request->previous = 0;
    request->next = 0;
    g_file_request_stack[--g_file_requests_used] = request;
}
