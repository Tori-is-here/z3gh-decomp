#include "common.h"

extern const char D_00414D90[];

typedef struct Iob {
    s32 handle;
    s32 flags;
    s32 unknown_08;
    s32 unknown_0C;
} Iob;

typedef struct Packet {
    s32 sema;
    s32 *result;
    s32 size;
    s32 handle;
    s32 command;
    u8 argument[1024];
    void *buffer;
    s32 buffer_size;
    s32 argument_size;
} Packet;

typedef struct SemaParam {
    s32 count;
    s32 max;
    s32 initial;
    s32 wait;
    s32 attribute;
    const char *option;
} SemaParam;

extern Packet D_0042B0C0;
extern s32 D_003A30BC;
extern s32 D_0042BD00;
extern u8 D_0042C7C0[];

Iob *get_iob(s32);
s32 _sceFsWaitS(s32);
void func_0010F0E8(void);
void *memcpy(void *, const void *, u32);
s32 CreateSema(SemaParam *);
void sceSifWriteBackDCache(void *, s32);
s32 func_0010EA50(void *, s32, s32, void *, s32, void *, s32, void *, void *, s32);
s32 DeleteSema(s32);
void func_0010EFF0(void);
s32 WaitSema(s32);

s32 func_001104E8(s32 arg0, s32 arg1, const void *arg2, u32 arg3, void *arg4, u32 arg5)
{
    SemaParam sema;
    s32 result;
    s32 id;
    s32 status;
    Iob *iob;
    Packet *packet = &D_0042B0C0;

    iob = get_iob(arg0);
    _sceFsWaitS(26);
    if (D_003A30BC == 0)
        func_0010F0E8();
    if (iob == NULL || iob->flags == 0) {
        func_0010EFF0();
        return -9;
    }
    if (arg3 > 1024 || arg5 > 1024) {
        func_0010EFF0();
        return -22;
    }
    if (arg2 == NULL)
        packet->argument_size = 0;
    else
        memcpy(packet->argument, arg2, arg3);
    packet->handle = iob->handle;
    packet->command = arg1;
    packet->argument_size = arg3;
    sema.max = 1;
    sema.initial = 0;
    sema.option = D_00414D90;
    id = CreateSema(&sema);
    packet->buffer_size = arg5;
    packet->result = &result;
    packet->size = 4;
    packet->buffer = arg4;
    packet->sema = id;
    sceSifWriteBackDCache(&D_0042B0C0, 0x420);
    if (func_0010EA50(D_0042C7C0, 26, 0, &D_0042B0C0, 0x420, &D_0042BD00, 4, NULL, NULL, 0) < 0) {
        DeleteSema(id);
        func_0010EFF0();
        return -11;
    }
    status = *(s32 *)((u32)&D_0042BD00 | 0x20000000);
    func_0010EFF0();
    if (status == 0) {
        DeleteSema(id);
        return -11;
    }
    WaitSema(id);
    DeleteSema(id);
    return result;
}
