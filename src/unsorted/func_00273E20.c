#include "m2c_prelude.h"

typedef struct MenuTask MenuTask;
typedef struct FileRequest FileRequest;
typedef void (*MenuCallback)(void *);
struct MenuTask { u8 prefix[0x1C]; MenuCallback next; };
extern u8 *D_00428398;
void release_file_request(FileRequest *, s32);
s32 dispatch_registered_resource_format(u8 *);
void func_00273DA0(void *);

void func_00273E20(void *opaque)
{
    MenuTask *task = opaque;
    s32 i, offset;
    if (*(s16 *)(*(u8 **)(D_00428398 + 4) + 4) != 3)
        return;

    for (i = 0, offset = 0; i < 2; ++i, offset += 4) {
        *(s32 *)(D_00428398 + offset + 8) = *(s32 *)(*(u8 **)(D_00428398 + offset) + 0x40);
        *(s32 *)(*(u8 **)(D_00428398 + offset) + 0x40) = 0;
        release_file_request((FileRequest *)*(u8 **)(D_00428398 + offset), 0);
        *(s32 *)(D_00428398 + offset) = 0;
        dispatch_registered_resource_format(*(u8 **)(*(u8 **)(D_00428398 + offset + 8) + 0x50));
    }
    *(s32 *)(D_00428398 + 0x14) = *(s32 *)(*(u8 **)(D_00428398 + 8) + 0x50);
    *(s32 *)(D_00428398 + 0x18) = *(s32 *)(*(u8 **)(D_00428398 + 0xC) + 0x50);
    { MenuCallback next = func_00273DA0;
      if (&func_00273DA0 == 0) next = 0;
      else next = func_00273DA0;
      task->next = next; }
}
