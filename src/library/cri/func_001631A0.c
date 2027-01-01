#include "common.h"

void func_00163170(s32 *, const char *, s32);

typedef struct Driver {
    u8 pad_00[0xC];
    s32 (*unknown_0C)(void);
} Driver;
typedef struct Device {
    Driver *driver;
    char name[12];
} Device;
extern Device D_00436AD0[32];
extern const char D_00419C78[];
extern const char D_00419CA0[];
s32 strncmp_001287D8(const char *, const char *, u32);

extern char D_00436CD0[];

extern s32 D_003C7D90;

s32 strlen_001284F0(const char *);
void *memcpy(void *, const void *, u32);

void func_001631A0(const char *arg0) { func_00163170(&D_003C7D90, arg0, 0); }

void func_00163598(char *arg0)
{
    s32 length = strlen_001284F0(arg0);
    s32 i;

    for (i = 0; (u32)i < length + 1; i++)
        if (arg0[i] > 96 && arg0[i] <= 122)
            arg0[i] -= 0x20;
}

void func_00163A70(char *device, char *name, const char *path)
{
    s32 i;
    s32 j;

    if (path == 0) {
        return;
    }
    for (i = 0; i < 297 && path[i] != ':' && path[i] != 0; i++) {
        device[i] = path[i];
    }
    if (path[i] == 0) {
        device[i] = 0;
        memcpy(name, device, strlen_001284F0(device) + 1);
        device[0] = 0;
        return;
    }
    device[i] = 0;
    i++;
    if (i == 2) {
        device[0] = 0;
        i = 0;
    }
    for (j = i; j < 297 && path[j] != 0; j++) {
        name[j - i] = path[j];
    }
    name[j - i] = 0;
    func_00163598(device);
}

void func_00163BB8(char *arg0)
{
    s32 temp = strlen_001284F0(D_00436CD0);

    if (!D_00436CD0[0]) {
        arg0[0] = 0;
    } else {
        memcpy(arg0, D_00436CD0, temp + 1);
    }
}

s32 func_00164148(const char *arg0)
{
    char name[297];
    s32 length;
    s32 i;
    s32 result = 0;

    if (arg0 == 0 || arg0[0] == 0) {
        func_00163BB8(name);
        if (name[0] == 0) {
            func_001631A0(D_00419C78);
            return 0;
        }
    } else {
        memcpy(name, arg0, strlen_001284F0(arg0) + 1);
    }
    length = strlen_001284F0(name);
    if (length <= 0) {
        func_001631A0(D_00419C78);
        return 0;
    }
    for (i = 0; i < 32; i++) {
        if (strncmp_001287D8(name, D_00436AD0[i].name, length) == 0) {
            if (D_00436AD0[i].driver != 0) {
                if (D_00436AD0[i].driver->unknown_0C != 0) {
                    result = D_00436AD0[i].driver->unknown_0C();
                }
            } else {
                func_001631A0(D_00419CA0);
                return 0;
            }
        }
    }
    return result;
}
