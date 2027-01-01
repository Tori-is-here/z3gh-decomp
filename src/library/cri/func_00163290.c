#include "common.h"

typedef struct Device {
    u8 pad_00[0x14];
    void (*unknown_14)(s32);
} Device;

typedef struct Slot {
    Device *device;
    s32 handle;
} Slot;

typedef struct Entry {
    s32 key;
    char name[12];
} Entry;

extern s32 D_003C7D94;
extern Slot D_00436990[40];
extern Entry D_00436AD0[32];
extern char D_00436CD0[];

void *memset(void *, s32, u32);

void func_00163290(void)
{
    s32 i;

    if (--D_003C7D94 != 0)
        return;
    for (i = 0; i < 40; i++) {
        if (D_00436990[i].device != NULL)
            D_00436990[i].device->unknown_14(D_00436990[i].handle);
        D_00436990[i].device = NULL;
        D_00436990[i].handle = 0;
    }
    for (i = 0; i < 32; i++)
        D_00436AD0[i].name[0] = 0;
    memset(D_00436CD0, 0, 9);
    D_00436CD0[0] = 0;
}
