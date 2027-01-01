#include "common.h"

typedef struct Device {
    u8 pad_00[0x48];
    s32 (*unknown_48)(const char *, s32, s32);
} Device;

void func_00163A70(char *, char *, const char *);
void func_00163BB8(char *);
void func_001631A0(const char *, ...);
void func_00164F88(char *, char *);
Device *func_00163500(const char *);

extern const char D_00419E40[];

s32 func_00164628(const char *arg0, s32 arg1, s32 arg2)
{
    char name[0x130];
    char path[0x130];
    Device *device;
    s32 result = 0;

    func_00163A70(name, path, arg0);
    if (name[0] == 0) {
        func_00163BB8(name);
        if (name[0] == 0) {
            func_001631A0(D_00419E40);
            return 0;
        }
    }
    func_00164F88(name, path);
    device = func_00163500(name);
    if (device != NULL && device->unknown_48 != NULL)
        result = device->unknown_48(arg0, arg1, arg2);
    return result;
}
