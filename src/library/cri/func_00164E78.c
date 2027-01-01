#include "common.h"

typedef union Param {
    s32 value;
    const void *pointer;
} Param;

typedef struct Device {
    u8 pad_00[0x60];
    s32 (*unknown_60)(Param *, s32, s32, s32);
} Device;

Device *func_00163500(const char *);
void *memset(void *, s32, u32);
void func_001631A0(const char *, ...);

extern const char D_0041A380[];
extern const char D_0041A3A8[];
extern const char D_0041A3D0[];

void func_00164E78(const char *arg0, s32 arg1)
{
    Param params[5];
    Device *device;

    if (arg0 == NULL) {
        func_001631A0(D_0041A380);
        return;
    }
    if (arg1 == 0) {
        func_001631A0(D_0041A3A8);
        return;
    }
    device = func_00163500(arg0);
    if (device == NULL) {
        func_001631A0(D_0041A3D0);
        return;
    }
    memset(params, 0, sizeof(params));
    params[1].value = arg1;
    if (device->unknown_60 != NULL)
        device->unknown_60(params, 6, 0, 0);
}
