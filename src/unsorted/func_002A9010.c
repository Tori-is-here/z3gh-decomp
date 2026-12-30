#include "m2c_prelude.h"

typedef struct File { u8 unknown_00[0x50]; s32 address; } File;
typedef struct Request { u8 unknown_00[4]; s16 state; u8 unknown_06[0x3A]; File *file; } Request;
typedef struct Work { s32 *group; u8 unknown_04[0xC]; void *callback; } Work;
extern Request *D_0055FF70[];
extern Request *D_0055FF74[];
extern Request *D_0055FF78[];
extern void thunk_FUN_002B1980(s32, s32, File *, s32);
extern void func_002B18F0(s32, s32, File *, s32);
extern void func_002B1760(s32, s32, File *, s32);
extern void release_file_request(Request *, s32);
s32 func_002A9010(Work *work)
{
    Request *first = D_0055FF70[0];
    Request *second = D_0055FF74[0];
    Request *third = D_0055FF78[0];
    if (first->state != 3)
        return 3;
    if (second->state != 3)
        return 3;
    if (third->state != 3)
        return 3;
    thunk_FUN_002B1980(*work->group, 0, first->file, first->file->address);
    func_002B18F0(*work->group, 0, second->file, second->file->address);
    func_002B1760(*work->group, 0, third->file, third->file->address);
    first->file = 0;
    second->file = 0;
    third->file = 0;
    release_file_request(first, 0);
    release_file_request(second, 0);
    release_file_request(third, 0);
    work->callback = 0;
    return 1;
}
