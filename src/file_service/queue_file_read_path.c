#include "am_cdfs.h"

/* Queues a file read by path. A null buffer is allocated when the read starts. */
FileRequest *queue_file_read_path(const char *path, u8 *buffer, s32 shared)
{
    FileRequest *request = take_free_file_request();

    if (request == 0)
        return (FileRequest *)-1;
    request->type = FILE_REQUEST_READ;
    request->owns_buffer = buffer == 0;
    request->pool = g_file_buffer_pool;
    request->status = FILE_STATUS_QUEUED;
    strncpy_00128990(request->path, path, FILE_PATH_SIZE - 1);
    request->work = shared ? (FileWork *)-1 : 0;
    request->id = -1;
    request->offset = 0;
    request->sectors = 0;
    request->buffer = buffer;
    request->next = 0;
    if (g_file_queue_last != 0) {
        request->previous = g_file_queue_last;
        g_file_queue_last->next = request;
    } else {
        request->previous = 0;
        g_file_queue_first = request;
    }
    g_file_queue_last = request;
    process_next_file_request();
    return request;
}
