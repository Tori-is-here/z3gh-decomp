#include "m2c_prelude.h"

typedef struct ShotRequest {
    u8 unknown_00[4];
    f32 *direction;
    u8 unknown_08[0x18];
    s16 type;
    s16 unknown_22;
    s16 unknown_24;
} ShotRequest;

extern void (*D_004212F4[])(ShotRequest *);
extern void func_0020FA70(f32 *);

/* Starts a shot of type 7 in the direction that func_0020FA70 gives. */
void func_00219C90(ShotRequest *request)
{
    f32 direction[4];

    func_0020FA70(direction);
    request->direction = direction;
    request->type = 7;
    request->unknown_22 = 0;
    request->unknown_24 = 0;
    D_004212F4[0](request);
}
