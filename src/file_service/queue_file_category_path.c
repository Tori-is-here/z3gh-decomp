#include "am_cdfs.h"

/* Asks for a category's directory to be read again from another path. */
FileRequest *queue_file_category_path(s32 category, const char *path, s32 release_when_done)
{
    FileRequest *request = take_free_file_request();

    if (request == 0)
        return (FileRequest *)-1;
    request->type = FILE_REQUEST_CATEGORY_PATH;
    request->owns_buffer = 0;
    strncpy_00128990(request->path, path, FILE_PATH_SIZE - 1);
    strncpy_00128990(g_file_categories[category].wanted_path, path, FILE_PATH_SIZE - 1);
    request->work = 0;
    request->id = category;
    request->offset = release_when_done;
    request->sectors = 0;
    request->buffer = 0;
    request->status = FILE_STATUS_QUEUED;
    if (g_file_queue_at_front == 0) {
        request->next = 0;
        if (g_file_queue_last != 0) {
            request->previous = g_file_queue_last;
            g_file_queue_last->next = request;
        } else {
            request->previous = 0;
            g_file_queue_first = request;
        }
        g_file_queue_last = request;
    } else {
        request->previous = 0;
        request->next = g_file_queue_first;
        if (g_file_queue_first != 0)
            g_file_queue_first->previous = request;
        else
            g_file_queue_last = request;
        g_file_queue_first = request;
    }
    process_next_file_request();
    return request;
}
