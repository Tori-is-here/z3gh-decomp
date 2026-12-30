#include "m2c_prelude.h"
typedef void (*OverlayCallback)(u8 *);
extern void func_002C83D0(u8 *);
extern void release_file_request(void *, s32);
extern void dispatch_registered_resource_format(s32);
typedef struct OverlayLoad { u8 *request; s32 resource; s16 phase; } OverlayLoad;
void func_002C8400(u8 *task)
{
    u8 *request;
    OverlayLoad *state = (OverlayLoad *)(task + 0x30);
    *(s16 *)(task + 0x38) = 1;
    request = state->request;
    if (*(s16 *)(request + 4) == 3) {
        state->resource = *(s32 *)(request + 0x54);
        *(s32 *)(state->request + 0x54) = 0;
        release_file_request(*(u8 **)state, 0);
        *(u8 **)state = 0;
        dispatch_registered_resource_format(state->resource);
        state->phase = 2;
        *(OverlayCallback *)(task + 0x1C) =
            func_002C83D0 == 0 ? (OverlayCallback)0 : func_002C83D0;
    }
}
