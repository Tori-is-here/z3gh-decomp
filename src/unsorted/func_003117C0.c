#include "m2c_prelude.h"
M2C_UNK dispatch_registered_resource_format();
M2C_UNK release_file_request();
extern void *g_mode_reset_word_0042855C;
void func_003117C0(void)
{
    u8 *base;
    s32 i;
    u8 *q;
    s32 j;
    u8 *p;
    void *request;
    i = 0;
    base = g_mode_reset_word_0042855C;
    p = base;
    do {
        request = *(void **)(p + 0x28);
        *(void **)(p + 0x28) = *(void **)((u8 *)request + 0x40);
        *(void **)((u8 *)request + 0x40) = 0;
        release_file_request(request, 0);
        i++;
        p += 4;
    } while (i < 0x2C);
    j = 0;
    q = base;
    *(s32 *)(base + 0xD8) = *(s32 *)((u8 *)*(void **)(base + 0x28) + 0x50);
    *(s32 *)(base + 0xDC) = *(s32 *)((u8 *)*(void **)(base + 0x2C) + 0x50);
    *(s32 *)(base + 0xE0) = *(s32 *)((u8 *)*(void **)(base + 0x48) + 0x50);
    do {
        *(s32 *)(q + 0xE4) = *(s32 *)((u8 *)*(void **)(q + 0xAC) + 0x50);
        dispatch_registered_resource_format(*(s32 *)(q + 0xE4));
        j++;
        q += 4;
    } while (j < 2);
    *(s32 *)(base + 0xEC) = *(s32 *)((u8 *)*(void **)(base + 0xB4) + 0x50);
    dispatch_registered_resource_format(*(s32 *)(base + 0xEC));
    *(s32 *)(base + 0xF0) = *(s32 *)((u8 *)*(void **)(base + 0xB8) + 0x50);
    *(s32 *)(base + 0xF4) = *(s32 *)((u8 *)*(void **)(base + 0xBC) + 0x50);
}
