#include "common.h"

typedef struct Driver {
    u8 pad_00[0x10];
    s32 (*open)(const char *, s32, s32);
} Driver;

typedef struct Handle {
    Driver *driver;
    s32 file;
} Handle;

extern const char D_004198C0[];
extern const char D_004198E0[];
extern const char D_00419928[];
extern const char D_00419948[];
extern const char D_00419960[];

void func_00163A70(char *, char *, const char *);
Handle *func_001639F8(void);
Driver *func_00163828(char *, char *, const char *);
void func_00163A60(Handle *);
void func_001631A0(const char *);

Handle *func_001638D0(const char *arg0, s32 arg1, s32 arg2)
{
    char device[0x130];
    char name[0x130];
    Handle *handle;

    if (arg0 == NULL) {
        func_001631A0(D_004198C0);
        return NULL;
    }
    func_00163A70(device, name, arg0);
    if (name[0] == 0) {
        func_001631A0(D_004198C0);
        return NULL;
    }
    handle = func_001639F8();
    if (handle == NULL) {
        func_001631A0(D_004198E0);
        return NULL;
    }
    handle->driver = func_00163828(device, name, arg0);
    if (handle->driver == NULL) {
        func_00163A60(handle);
        func_001631A0(D_00419928);
        return NULL;
    }
    if (handle->driver->open != NULL) {
        handle->file = handle->driver->open(name, arg1, arg2);
    } else {
        func_00163A60(handle);
        func_001631A0(D_00419948);
        return NULL;
    }
    if (handle->file == 0) {
        func_00163A60(handle);
        func_001631A0(D_00419960);
        return NULL;
    }
    return handle;
}
