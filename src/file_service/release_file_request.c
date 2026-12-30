#include "am_cdfs.h"

extern const char D_004277E0[]; /* "CDFS: Close buffer over.\n" */
extern void func_00156820(s32 handle);
extern void func_00156DA0(s32 handle);
extern s32 func_00157478(s32 handle);

/* Ends a request. A read still running is closed later, by poll_file_service, unless mode is set. */
void release_file_request(FileRequest *request, s32 mode)
{
    s32 i;

    if (g_file_queue_first == request && g_file_drive_state == 1)
        g_file_drive_state = 0;
    switch (request->status) {
    case 1:
    case FILE_STATUS_BUSY:
        if (request->type == FILE_REQUEST_READ) {
            func_00156DA0(g_file_handle);
            if (mode == 0 && func_00157478(g_file_handle) != 0) {
                if (g_closing_file_count >= CLOSING_FILE_COUNT) {
                    printf_00126A60(D_004277E0);
                    while (1) {
                        asm {
                            nop
                            nop
                            nop
                            nop
                            nop
                        }
                    }
                }
                g_closing_file_count++;
                for (i = 0;; i++) {
                    if (g_closing_file_handles[i] == 0) {
                        g_closing_file_handles[i] = g_file_handle;
                        if (request->owns_buffer != 0) {
                            g_closing_file_buffers[i] = request->buffer;
                            request->buffer = 0;
                        }
                        break;
                    }
                }
            } else {
                func_00156820(g_file_handle);
            }
        }
        /* fallthrough */
    case FILE_STATUS_QUEUED:
    case FILE_STATUS_ERROR:
    case 5:
    case 6:
        unlink_file_request(request);
        break;
    case FILE_STATUS_DONE:
        break;
    }
    if ((s32)request->work > 0)
        release_file_work_reference(request->work);
    return_file_request_to_pool(request);
}
