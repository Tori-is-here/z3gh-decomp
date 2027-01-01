#include "common.h"

extern const char D_00414D00[];

typedef struct Iob {
    s32 handle;
    s32 flags;
    s32 unknown_08;
    s32 unknown_0C;
} Iob;

typedef struct SemaParam {
    s32 count;
    s32 max;
    s32 initial;
    s32 wait;
    s32 attribute;
    const char *option;
} SemaParam;

extern s32 D_003A30BC;
extern s32 D_0042BD00;
extern u8 D_0042C7C0[];

Iob *get_iob(s32);
s32 _sceFsWaitS(s32);
void func_0010F0E8(void);
s32 CreateSema(SemaParam *);
void sceSifWriteBackDCache(void *, s32);
s32 func_0010EA50(void *, s32, s32, void *, s32, void *, s32, void *, void *, s32);
s32 DeleteSema(s32);
void func_0010EFF0(void);
s32 WaitSema(s32);
s32 SignalSema(s32);

typedef struct Packet {
    s32 sema;
    s32 *result;
    s32 size;
    s32 flags;
    s32 mode;
    char name[1024];
    s32 index;
} Packet;

extern Packet D_0042B0C0;
extern Iob D_0042C5C0[];
extern s32 D_003A30C8;

s32 func_0010F2F0(void);
Iob *func_0010E9C8(void);

s32 func_0010F5E8(const char *arg0, s32 arg1, ...)
{
    SemaParam sema;
    s32 result;
    s32 id;
    s32 status;
    s32 i;
    s32 index;
    s32 mode;
    char *arguments;
    Iob *iob;
    Packet *packet = &D_0042B0C0;

    _sceFsWaitS(0);
    if (D_003A30BC == 0)
        func_0010F0E8();
    if (func_0010F2F0() != 0) {
        func_0010EFF0();
        return 0xFFFEFFFC;
    }
    iob = func_0010E9C8();
    if (iob == NULL) {
        func_0010EFF0();
        return -19;
    }
    arguments = (char *)__builtin_next_arg(arg1) - 0x30;
    mode = *(s32 *)arguments;
    for (i = 0; i < 1024; i++) {
        if ((packet->name[i] = arg0[i]) == 0)
            break;
    }
    if (i == 1024)
        packet->name[1023] = 0;
    index = iob - D_0042C5C0;
    packet->flags = arg1 & 0x7FFFFFFF;
    packet->mode = mode;
    packet->index = index;
    sema.max = 1;
    sema.initial = 0;
    sema.option = D_00414D00;
    id = CreateSema(&sema);
    packet->result = &result;
    packet->size = 4;
    packet->sema = id;
    if (func_0010EA50(D_0042C7C0, 0, 0, &D_0042B0C0, 0x418, &D_0042BD00, 4, NULL, NULL, 0) < 0) {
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
    if (result < 0) {
        WaitSema(D_003A30C8);
        iob->flags = 0;
        SignalSema(D_003A30C8);
        return result;
    }
    status = index;
    WaitSema(D_003A30C8);
    iob->handle = result;
    iob->flags |= arg1;
    SignalSema(D_003A30C8);
    return status;
}
