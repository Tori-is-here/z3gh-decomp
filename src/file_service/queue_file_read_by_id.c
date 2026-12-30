#include "am_cdfs.h"

/* Queues a file read by category and entry number. */
FileRequest *queue_file_read_by_id(s32 id, u8 *buffer, s32 shared)
{
    FileRequest *request = take_free_file_request();

    if (request == 0)
        return (FileRequest *)-1;
    request->type = FILE_REQUEST_READ;
    request->owns_buffer = buffer == 0;
    request->pool = g_file_buffer_pool;
    request->status = FILE_STATUS_QUEUED;
    strncpy_00128990(request->path, g_file_categories[id >> 16].wanted_path, FILE_PATH_SIZE - 1);
    request->work = shared ? (FileWork *)-1 : 0;
    request->id = id;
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
