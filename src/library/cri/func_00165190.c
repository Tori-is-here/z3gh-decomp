#include "common.h"

typedef struct Device {
    u8 pad_00[0x60];
    s32 (*unknown_60)(const char *, s32, const char *, s32);
} Device;

void func_00163A70(char *, char *, const char *);
Device *func_00163500(const char *);

s64 func_00165190(const char *arg0, s32 arg1)
{
    char name[0x130];
    char path[0x130];
    Device *device;
    s64 result;
    s32 high;
    s32 low;

    device = func_00163500(name);
    if (device == NULL)
        return 0;
    func_00163A70(name, path, arg0);
    result = 0;
    if (device->unknown_60 != NULL) {
        high = device->unknown_60(arg0, 204, path, arg1);
        low = device->unknown_60(arg0, 205, path, arg1);
        result = ((s64)high << 32) + (u32)low;
    }
    return result;
}
