#include "am_cdfs.h"

extern s32 D_00428590;

/* Marks every request and work item as free. */
void initialize_file_request_pools(s32 reset_categories)
{
    s32 i;
    FileRequest *request = g_file_requests;
    FileRequest **request_stack = g_file_request_stack;
    FileWork *work;
    FileWork **work_stack;

    for (i = 0; i < g_file_request_count; i++) {
        request->type = FILE_REQUEST_READ;
        request->owns_buffer = 1;
        request->path[0] = 0;
        request->work = 0;
        request->buffer = 0;
        request->status = FILE_STATUS_QUEUED;
        request->next = 0;
        request->previous = 0;
        *request_stack = request;
        request++;
        request_stack++;
    }
    work = g_file_works;
    work_stack = g_file_work_stack;
    for (i = 0; i < g_file_work_count; i++) {
        work->type = FILE_REQUEST_READ;
        work->owns_buffer = 1;
        work->path[0] = 0;
        work->references = -1;
        work->buffer = 0;
        work->status = FILE_STATUS_QUEUED;
        *work_stack = work;
        work++;
        work_stack++;
    }
    D_00428590 = 0;
    g_file_requests_used = 0;
    g_file_queue_at_front = 0;
    g_file_drive_state = 0;
    g_file_queue_first = 0;
    g_file_queue_last = 0;
    g_file_works_used = 0;
    g_file_buffer_pool = 0;
    if (reset_categories != 0) {
        for (i = 0; i < g_file_category_count; i++) {
            g_file_categories[i].flags = 0;
            g_file_categories[i].path[0] = 0;
            g_file_categories[i].wanted_path[0] = 0;
        }
    }
}
