#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct File {
    u8 unknown_00[0x50];
    void *data;
} File;

typedef struct FileRequest {
    u8 unknown_00[4];
    s16 state;
    u8 unknown_06[0x3A];
    File *file;
} FileRequest;

typedef void (*Handler)(s32, s32, u32, void *);

typedef struct Loader {
    s32 owner;
    u8 unknown_04[8];
    s32 flags;
    u8 unknown_10[0x20];
    s32 count;
    u8 unknown_34[0x94];
    FileRequest *request;
    s32 kind;
    s32 argument;
    s32 index;
    s32 size;
} Loader;

typedef struct Task {
    u8 unknown_00[0x1C];
    void (*callback)(void);
} Task;

extern Loader *D_00428480;
extern s32 D_004284B0;
extern void thunk_FUN_002B1980(s32, s32, u32, void *), func_002B18F0(s32, s32, u32, void *),
    func_002B1760(s32, s32, u32, void *), func_002B16A0(s32, s32, u32, void *),
    func_002B1690(s32, s32, u32, void *), thunk_FUN_002B1680(s32, s32, u32, void *),
    func_002B1600(s32, s32, u32, void *), func_002AD390(s32, s32, u32, void *),
    func_002AD410(s32, s32, u32, void *), func_002AD490(s32, s32, u32, void *),
    func_002AA680(s32, s32, u32, void *);
extern void release_file_request(FileRequest *, s32);
extern void thunk_FUN_002B18E0(s32, s32, s32, File *, void *);
extern void func_002AD510(void), func_002AD080(void);

void func_002AD250(Task *task)
{
    Loader *loader = D_00428480;
    FileRequest *request = loader->request;

    D_004284B0++;
    if (request->state == 3) {
        Handler handlers[21] = {0,
                                thunk_FUN_002B1980,
                                func_002B18F0,
                                0,
                                func_002B1760,
                                func_002B16A0,
                                func_002B1690,
                                thunk_FUN_002B1680,
                                func_002B1600,
                                0,
                                func_002AD390,
                                func_002AD410,
                                func_002AD490,
                                0,
                                0,
                                0,
                                func_002AA680,
                                0,
                                0,
                                0,
                                0};
        if (handlers[loader->kind] != 0) {
            handlers[loader->kind](loader->owner, loader->argument, (u32)request->file, request->file->data);
            loader->request->file = 0;
            release_file_request(loader->request, 0);
        } else if (loader->kind == 3) {
            thunk_FUN_002B18E0(loader->owner, loader->argument, loader->size, request->file,
                               request->file->data);
        }
        if (loader->index < loader->count) {
            set_task_callback(task, func_002AD510);
        } else {
            loader->flags |= 2;
            set_task_callback(task, func_002AD080);
        }
    }
}
