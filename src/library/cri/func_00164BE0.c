#include "common.h"

typedef union Param {
    s32 value;
    const void *pointer;
} Param;

typedef struct Request {
    Param words[5];
} Request;

typedef struct Device {
    u8 pad_00[0x60];
    s32 (*unknown_60)(Request *, s32, s32, s32);
} Device;

void func_001631A0(const char *, ...);
Device *func_00163500(const char *);
void *memset(void *, s32, u32);

extern const char D_0041A1E0[];
extern const char D_0041A208[];
extern const char D_0041A230[];
extern const char D_0041A258[];

s32 func_00164BE0(const char *arg0, s32 arg1, s32 arg2, s32 arg3)
{
    Request request;
    Device *device;

    if (arg0 == NULL) {
        func_001631A0(D_0041A1E0);
        return -1;
    }
    if (arg1 == 0) {
        func_001631A0(D_0041A208);
        return -1;
    }
    if (arg2 == 0) {
        func_001631A0(D_0041A230);
        return -1;
    }
    device = func_00163500(arg0);
    if (device == NULL) {
        func_001631A0(D_0041A258);
        return -1;
    }
    memset(&request, 0, sizeof(Request));
    request.words[0].value = arg2;
    request.words[1].value = arg1;
    request.words[2].value = arg3;
    if (device->unknown_60 != NULL)
        return device->unknown_60(&request, 2, 0, 0);
    return -1;
}
