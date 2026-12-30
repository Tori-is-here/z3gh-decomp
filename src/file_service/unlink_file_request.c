#include "am_cdfs.h"

void unlink_file_request(FileRequest *request)
{
    if (request->next != 0)
        request->next->previous = request->previous;
    else
        g_file_queue_last = request->previous;
    if (request->previous != 0)
        request->previous->next = request->next;
    else
        g_file_queue_first = request->next;
    request->previous = 0;
    request->next = 0;
}
