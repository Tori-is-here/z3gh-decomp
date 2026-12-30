#include "m2c_prelude.h"

extern u8 *D_004284A4;
extern void release_file_request(void *, s32);
extern void retire_tcb_record(void *);
void func_002AC290(void)
{
    u8 *state = D_004284A4;
    u8 *request = *(u8 **)state;
    if (*(s16 *)(request + 4) != 3)
        return;
    *(s32 *)(state + 4) = *(s32 *)(request + 0x54);
    *(s32 *)(*(u8 **)state + 0x54) = 0;
    release_file_request(*(u8 **)state, 0);
    if (*(void **)(state + 8) != 0) {
        retire_tcb_record(*(void **)(state + 8));
        *(void **)(state + 8) = 0;
    }
    *(s8 *)(state + 0xC) = 2;
}
