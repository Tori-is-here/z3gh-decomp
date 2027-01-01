#include "m2c_prelude.h"

typedef struct ShotRequest {
    u8 unknown_00[0x20];
    s16 type;
    s16 unknown_22;
    s16 unknown_24;
} ShotRequest;

extern void (*D_004212F4[])(ShotRequest *);

/* Starts a shot of type 8 without changing where it comes from. */
void func_00219C70(ShotRequest *request)
{
    request->type = 8;
    request->unknown_22 = 0;
    request->unknown_24 = 0;
    D_004212F4[0](request);
}
