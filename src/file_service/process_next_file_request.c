#include "am_cdfs.h"

extern const char D_00427820[]; /* "amCdFs.c" */
extern s32 func_00118B60(s32 mode);
extern s32 func_00119378(s32 mode);
extern void func_00155B90(s32 category, const char *path, s32 mode, void *entries);
extern s32 func_00156598(const char *path, s32 mode);
extern s32 func_00156710(s32 category, s32 entry);
extern void func_00156820(s32 handle);
extern void func_00156C70(s32 handle, s32 sectors, void *buffer);
extern s32 func_001570D8(s32 handle);

/* Starts the first request of the queue if nothing else is running. */
void process_next_file_request(void)
{
    FileRequest *request = g_file_queue_first;
    FileCategory *category;
    FileWork *work;
    s32 sectors;

    if (g_file_drive_state != 0)
        return;
    if (request == 0)
        return;
    if (request->status != FILE_STATUS_QUEUED)
        return;
    if (g_file_service_flags & (FILE_SERVICE_CD | FILE_SERVICE_DVD)) {
        if (func_00118B60(1) == 1)
            return;
        if (func_00119378(1) == 6)
            return;
    }

    switch (request->type) {
    case FILE_REQUEST_CATEGORY_PATH:
        category = &g_file_categories[request->id];
        if (!(category->flags & CATEGORY_LOADED)
            || strncmp_001287D8(category->path, request->path, FILE_PATH_SIZE - 1) != 0) {
            func_00155B90(request->id, request->path, 0, category->entries);
            strncpy_00128990(category->path, request->path, FILE_PATH_SIZE - 1);
            category->flags &= ~CATEGORY_LOADED;
            category->flags |= CATEGORY_LOADING;
            request->status = FILE_STATUS_BUSY;
        } else {
            request->status = FILE_STATUS_DONE;
            unlink_file_request(request);
            if (request->offset != 0)
                release_file_request(request, 0);
            process_next_file_request();
        }
        break;

    case FILE_REQUEST_READ:
        if (request->work != 0) {
            work = find_matching_file_work_item(request);
            if (work != 0) {
                work->references++;
                request->work = work;
                request->owns_buffer = 0;
                request->size = work->size;
                request->sectors = work->sectors;
                request->offset = work->offset;
                request->buffer = work->buffer;
                request->status = work->status;
                unlink_file_request(request);
                process_next_file_request();
                break;
            }
            work = take_free_file_work_item();
            request->work = work;
            work->type = request->type;
            work->owns_buffer = 0;
            strncpy_00128990(work->path, request->path, FILE_PATH_SIZE - 1);
            work->references = 1;
            work->entry = (u16)request->id;
            work->buffer = request->buffer;
            work->status = request->status;
        }
        if (request->id == -1)
            g_file_handle = func_00156598(request->path, 0);
        else
            g_file_handle = func_00156710(request->id >> 16, (u16)request->id);
        if (g_file_handle == 0) {
            if (request->work != 0) {
                release_file_work_reference(request->work);
                request->work = (FileWork *)-1;
            }
            g_file_drive_state = 1;
            break;
        }
        request->sectors = func_001570D8(g_file_handle);
        request->size = request->sectors * 0x800;
        if (request->buffer == 0) {
            request->buffer = allocate_pool_block(request->sectors * 0x800, request->pool, D_00427820, 856);
            if (request->buffer == 0) {
                func_00156820(g_file_handle);
                if (request->work != 0) {
                    release_file_work_reference(request->work);
                    request->work = (FileWork *)-1;
                }
                return;
            }
        }
        sectors = request->sectors;
        if (sectors > 0x100)
            sectors = 0x100;
        func_00156C70(g_file_handle, sectors, request->buffer);
        request->status = FILE_STATUS_BUSY;
        work = request->work;
        if (request->work != 0) {
            work->buffer = request->buffer;
            work->status = request->status;
        }
        break;
    }
}
