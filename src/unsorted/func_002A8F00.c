#include "am_cdfs.h"
extern FileRequest *D_0055FF7C[], *D_0055FF80[];
extern void thunk_FUN_002B1680(s32, s32, void *, void *);
extern void func_002B1600(s32, s32, void *, void *);
extern s32 func_002A8E40();
extern FileRequest *queue_file_read_by_id();

static inline s32 finish_loading(s32 **object)
{
    FileRequest *first;
    FileRequest *second;

    first = D_0055FF7C[0];
    second = D_0055FF80[0];
    if (first->status != 3)
        return 3;
    if (second->status != 3)
        return 3;
    thunk_FUN_002B1680(**object, 0, first->work, first->work->buffer);
    func_002B1600(**object, 0, second->work, second->work->buffer);
    first->work = 0;
    second->work = 0;
    release_file_request(first, 0);
    release_file_request(second, 0);
    object[4] = 0;
    return 1;
}
s32 func_002A8F00(s32 **object)
{
    if (D_0055FF7C[0])
        return 1;
    D_0055FF7C[0] = queue_file_read_by_id(0x61B, 0, 1);
    D_0055FF80[0] = queue_file_read_by_id(0x61C, 0, 1);
    object[4] = (s32 *)func_002A8E40;
    return finish_loading(object);
}
