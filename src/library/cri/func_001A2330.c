#include "common.h"

typedef struct Info {
    s32 words[16];
} Info;

typedef struct Header {
    u8 pad_00[0xE0];
    Info info;
} Header;

typedef struct Object {
    s32 unknown_00;
    Header *header;
} Object;

s32 func_001A1E88(Object *);
void *memset(void *, s32, u32);

s32 func_001A2330(Object *arg0, Info *arg1)
{
    Header *header = arg0->header;
    Info *info = &header->info;

    if (func_001A1E88(arg0) == 0)
        return 0;
    memset(arg1, 0, 65);
    *arg1 = *info;
    return 1;
}
