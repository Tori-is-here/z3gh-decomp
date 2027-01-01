#include "common.h"

typedef struct Device {
    u8 pad_00[0x40];
    s32 (*unknown_40)(const char *);
} Device;

void func_00163A70(char *, char *, const char *);
Device *func_00163828(char *, char *, const char *);
void func_001631A0(const char *, ...);

extern const char D_00419E18[];
extern const char D_00419E68[];
extern const char D_00419E90[];

s32 func_00164470(const char *arg0)
{
    char name[0x130];
    char path[0x130];
    Device *device;

    func_00163A70(name, path, arg0);
    if (path[0] == 0) {
        func_001631A0(D_00419E18);
        return 0;
    }
    device = func_00163828(name, path, arg0);
    if (device == NULL)
        func_001631A0(D_00419E68);
    if (device->unknown_40 != NULL)
        return device->unknown_40(path);
    func_001631A0(D_00419E90);
    return 0;
}
