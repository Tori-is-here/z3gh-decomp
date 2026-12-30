#include "m2c_prelude.h"

typedef struct Task { u8 unknown_00[0x10]; void (*callback)(struct Task *, s32); } Task;
extern void *D_0055FF70[];
extern void *D_0055FF74[];
extern void *D_0055FF78[];
extern void *queue_file_read_by_id(s32, u8 *, s32);
extern void func_002A9010(Task *, s32);
void func_002A9110(Task *task, s32 argument)
{
    D_0055FF70[0] = queue_file_read_by_id(0x61E, 0, 1);
    D_0055FF74[0] = queue_file_read_by_id(0x61F, 0, 1);
    D_0055FF78[0] = queue_file_read_by_id(0x61D, 0, 1);
    task->callback = func_002A9010;
    func_002A9010(task, argument);
}
