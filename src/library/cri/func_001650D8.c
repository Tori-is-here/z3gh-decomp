#include "common.h"

typedef struct Device {
    u8 pad_00[0x60];
    s32 (*unknown_60)(const char *, s32, const char *, s32);
} Device;

void func_00163A70(char *, char *, const char *);
Device *func_00163828(char *, char *, const char *);

s64 func_001650D8(const char *arg0)
{
    char name[0x130];
    char path[0x130];
    Device *device;
    s64 result = 0;

    func_00163A70(name, path, arg0);
    device = func_00163828(name, path, arg0);
    if (device->unknown_60 != NULL) {
        result =
            ((s64)device->unknown_60(arg0, 202, path, 0) << 32) + (u32)device->unknown_60(arg0, 203, path, 0);
    }
    return result;
}
