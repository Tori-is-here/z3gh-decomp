#include "common.h"

void func_00163170(s32 *, const char *, s32);

typedef struct Driver {
    u8 pad_00[8];
    s32 (*unknown_08)(const char *);
    s32 (*unknown_0C)(void);
    u8 pad_10[0x2C];
    s32 (*unknown_3C)(const char *);
    u8 pad_40[0x10];
    s32 (*unknown_50)(const char *);
    s32 (*unknown_54)(const char *);
    s32 (*unknown_58)(const char *);
    s32 (*unknown_5C)(const char *, s32);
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

void func_00163BB8(char *);
void func_00164F88(char *, char *);
Driver *func_00163500(char *);
char *strcpy_001283D8(char *, const char *);
extern const char D_00419B08[];
extern const char D_00419B10[];
extern const char D_00419B60[];
extern const char D_00419B88[];
extern const char D_00419BA0[];
extern const char D_00419BA8[];
extern const char D_00419C00[];
extern const char D_00419C28[];
extern const char D_00419D78[];
extern const char D_00419D80[];
extern const char D_00419DD0[];
extern const char D_00419DF8[];
extern const char D_00419EF8[];
extern const char D_00419F00[];
extern const char D_00419F50[];
extern const char D_00419F70[];
extern const char D_00419F88[];
extern const char D_00419F90[];
extern const char D_00419FE0[];
extern const char D_0041A008[];
extern const char D_0041A020[];
extern const char D_0041A028[];
extern const char D_0041A078[];
extern const char D_0041A0A0[];

void func_001631A0(const char *arg0) { func_00163170(&D_003C7D90, arg0, 0); }

void func_00163598(char *arg0)
{
    s32 length = strlen_001284F0(arg0);
    s32 i;

    for (i = 0; (u32)i < length + 1; i++)
        if (arg0[i] > 96 && arg0[i] <= 122)
            arg0[i] -= 0x20;
}

Driver *func_00163828(char *device, char *name, const char *path)
{
    Driver *driver;

    if (*device == 0) {
        func_00163BB8(device);
        if (*device == 0) {
            return 0;
        }
    }
    func_00164F88(device, name);
    driver = func_00163500(device);
    if (driver == 0) {
        func_00163BB8(device);
        driver = func_00163500(device);
        if (driver == 0) {
            return 0;
        }
        strcpy_001283D8(name, path);
    }
    return driver;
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

/* The first two messages of these functions are the same text. Writing its address in two ways,
 * and the separate way out after the second, keep gcc from merging the calls. */
s32 func_00163F58(const char *arg0)
{
    char device[304];
    char name[304];
    Driver *driver;

    if (arg0 == 0) {
        func_001631A0(D_00419B08 + 8);
        return 0;
    }
    func_00163A70(device, name, arg0);
    if (name[0] == 0) {
        func_001631A0(D_00419B10);
        goto end;
    }
    driver = func_00163828(device, name, arg0);
    if (driver == 0) {
        func_001631A0(D_00419B60);
    }
    if (driver->unknown_08 != 0) {
        return driver->unknown_08(name);
    }
    func_001631A0(D_00419B88);
    return 0;
end:
    return 0;
}

s32 func_00164018(const char *arg0, s32 arg1)
{
    char device[304];
    char name[304];
    Driver *driver;

    if (arg0 == 0) {
        func_001631A0(D_00419BA0 + 8);
        return 0;
    }
    func_00163A70(device, name, arg0);
    if (name[0] == 0) {
        func_001631A0(D_00419BA8);
        goto end;
    }
    driver = func_00163828(device, name, arg0);
    if (driver == 0) {
        func_001631A0(D_00419C00);
    }
    if (driver->unknown_5C != 0) {
        return driver->unknown_5C(name, arg1);
    }
    func_001631A0(D_00419C28);
    return 0;
end:
    return 0;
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

s32 func_001643B0(const char *arg0)
{
    char device[300];
    char name[300];
    Driver *driver;

    if (arg0 == 0) {
        func_001631A0(D_00419D78 + 8);
        return -1;
    }
    func_00163A70(device, name, arg0);
    if (name[0] == 0) {
        func_001631A0(D_00419D80);
        goto end;
    }
    driver = func_00163828(device, name, arg0);
    if (driver == 0) {
        func_001631A0(D_00419DD0);
    }
    if (driver->unknown_3C != 0) {
        return driver->unknown_3C(name);
    }
    func_001631A0(D_00419DF8);
    return -1;
end:
    return -1;
}

s32 func_00164758(const char *arg0)
{
    char device[48];
    char name[48];
    Driver *driver;

    if (arg0 == 0) {
        func_001631A0(D_00419EF8 + 8);
        return -1;
    }
    func_00163A70(device, name, arg0);
    if (name[0] == 0) {
        func_001631A0(D_00419F00);
        goto end;
    }
    driver = func_00163828(device, name, arg0);
    if (driver == 0) {
        func_001631A0(D_00419F50);
    }
    if (driver->unknown_50 != 0) {
        return driver->unknown_50(name);
    }
    func_001631A0(D_00419F70);
    return -1;
end:
    return -1;
}

s32 func_00164818(const char *arg0)
{
    char device[304];
    char name[304];
    Driver *driver;

    if (arg0 == 0) {
        func_001631A0(D_00419F88 + 8);
        return -1;
    }
    func_00163A70(device, name, arg0);
    if (name[0] == 0) {
        func_001631A0(D_00419F90);
        goto end;
    }
    driver = func_00163828(device, name, arg0);
    if (driver == 0) {
        func_001631A0(D_00419FE0);
    }
    if (driver->unknown_54 != 0) {
        return driver->unknown_54(name);
    }
    func_001631A0(D_0041A008);
    return -1;
end:
    return -1;
}

s32 func_001648D8(const char *arg0)
{
    char device[304];
    char name[304];
    Driver *driver;

    if (arg0 == 0) {
        func_001631A0(D_0041A020 + 8);
        return -1;
    }
    func_00163A70(device, name, arg0);
    if (name[0] == 0) {
        func_001631A0(D_0041A028);
        goto end;
    }
    driver = func_00163828(device, name, arg0);
    if (driver == 0) {
        func_001631A0(D_0041A078);
    }
    if (driver->unknown_58 != 0) {
        return driver->unknown_58(name);
    }
    func_001631A0(D_0041A0A0);
    return -1;
end:
    return -1;
}
