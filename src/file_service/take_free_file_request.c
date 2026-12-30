#include "am_cdfs.h"

FileRequest *take_free_file_request(void)
{
    if (g_file_requests_used >= g_file_request_count)
        return 0;
    return g_file_request_stack[g_file_requests_used++];
}
