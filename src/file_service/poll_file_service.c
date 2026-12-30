#include "am_cdfs.h"

extern const char D_004277E0[]; /* "CDFS: Close buffer over.\n" */
extern s32 func_00119378(s32 mode);
extern s32 func_001198E0(void);
extern s32 func_00155FE8(s32 category);
extern void func_00156820(s32 handle);
extern void func_00156C70(s32 handle, s32 sectors, void *buffer);
extern void func_00156DA0(s32 handle);
extern s32 func_001571F0(s32 handle);
extern s32 func_00157478(s32 handle);

/* Closes finished files, watches for a changed disc, and moves the running request along. */
void poll_file_service(void)
{
    FileRequest *request = g_file_queue_first;
    s32 remaining = g_closing_file_count;
    s32 i;
    s32 slot;
    FileCategory *category;
    FileWork *work;
    s32 handle;
    s32 disc;
    s32 size;
    s32 sectors;

    for (i = 0; remaining > 0; i++) {
        handle = g_closing_file_handles[i];
        if (handle != 0) {
            remaining--;
            if (func_00157478(handle) == 0) {
                func_00156820(handle);
                g_closing_file_handles[i] = 0;
                if (g_closing_file_buffers[i] != 0) {
                    release_pool_block(g_closing_file_buffers[i]);
                    g_closing_file_buffers[i] = 0;
                }
                g_closing_file_count--;
            }
        }
    }

    switch (g_file_drive_state) {
    case 0:
        break;
    case 1:
        if (func_001198E0() == 1)
            g_file_drive_state = 2;
        return;
    case 2:
        disc = func_001198E0();
        if (disc != 1 && disc != -1 && disc != 0x20)
            g_file_drive_state = 3;
        return;
    case 3:
        if (func_001198E0() == 1) {
            g_file_drive_state = 2;
            return;
        }
        if (func_00119378(1) != 2)
            return;
        g_file_drive_state = 0;
        /* "category" never advances, so only the first category is looked at. */
        category = g_file_categories;
        for (i = 0; i < g_file_category_count; i++) {
            if (category->flags & CATEGORY_LOADING) {
                g_file_queue_at_front = 1;
                category->flags &= ~CATEGORY_LOADED;
                queue_file_category_path(i, category->path, 1);
                g_file_queue_at_front = 0;
            }
        }
        break;
    }

    if (request == 0)
        return;
    if (request->status == FILE_STATUS_QUEUED) {
        process_next_file_request();
        return;
    }
    if (request->status >= FILE_STATUS_ERROR)
        return;

    work = request->work;
    switch (request->type) {
    case FILE_REQUEST_READ:
        request->status = func_001571F0(g_file_handle);
        if (work != 0)
            work->status = request->status;
        break;
    case FILE_REQUEST_CATEGORY_PATH:
        request->status = func_00155FE8(request->id);
        break;
    }

    switch (request->status) {
    case FILE_STATUS_DONE:
        switch (request->type) {
        case FILE_REQUEST_READ:
            request->offset += 0x80000;
            if (request->offset >= request->size) {
                func_00156820(g_file_handle);
                unlink_file_request(request);
                if (work != 0) {
                    work->owns_buffer = request->owns_buffer;
                    request->owns_buffer = 0;
                    work->size = request->size;
                    work->sectors = request->sectors;
                    work->offset = request->offset;
                }
                process_next_file_request();
            } else {
                size = request->size - request->offset;
                if (size > 0x80000)
                    sectors = 0x100;
                else
                    sectors = (size + 0x7FF) >> 11;
                func_00156C70(g_file_handle, sectors, request->buffer + request->offset);
                request->status = FILE_STATUS_BUSY;
            }
            break;
        case FILE_REQUEST_CATEGORY_PATH:
            g_file_categories[request->id].flags &= ~CATEGORY_LOADING;
            g_file_categories[request->id].flags |= CATEGORY_LOADED;
            unlink_file_request(request);
            if (request->offset != 0)
                release_file_request(request, 0);
            process_next_file_request();
            break;
        }
        break;
    case 1:
        break;
    case FILE_STATUS_BUSY:
        break;
    case FILE_STATUS_ERROR:
    default:
        if (request->type == FILE_REQUEST_READ) {
            func_00156DA0(g_file_handle);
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
            for (slot = 0;; slot++) {
                if (g_closing_file_handles[slot] == 0) {
                    g_closing_file_handles[slot] = g_file_handle;
                    if (request->owns_buffer != 0) {
                        g_closing_file_buffers[slot] = request->buffer;
                        request->buffer = 0;
                    }
                    break;
                }
            }
        }
        if ((s32)work > 0) {
            release_file_work_reference(work);
            request->work = (FileWork *)-1;
        }
        if (request->owns_buffer != 0 && request->buffer != 0) {
            release_pool_block(request->buffer);
            request->buffer = 0;
        }
        request->status = FILE_STATUS_QUEUED;
        g_file_drive_state = 1;
        break;
    }
}
