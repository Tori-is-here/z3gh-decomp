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

extern const char D_0041A2F8[];
extern const char D_0041A328[];
extern const char D_0041A358[];

s32 func_00164DA8(const char *arg0, s32 arg1, s32 arg2)
{
    Param params[5];
    Device *device;

    if (arg0 == NULL) {
        func_001631A0(D_0041A2F8);
        return -1;
    }
    if (arg1 == 0) {
        func_001631A0(D_0041A328);
        return -1;
    }
    device = func_00163500(arg0);
    if (device == NULL) {
        func_001631A0(D_0041A358);
        return -1;
    }
    memset(params, 0, sizeof(params));
    params[1].value = arg1;
    params[2].value = arg2;
    if (device->unknown_60 != NULL)
        return device->unknown_60(params, 5, 0, 0);
    return -1;
}
