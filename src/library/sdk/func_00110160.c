#include "common.h"

typedef struct IoctlData {
    s32 values[256];
} IoctlData;

typedef struct Packet {
    s32 sema;
    s32 *result;
    s32 size;
    s32 handle;
    s32 request;
    IoctlData data;
    s32 unknown_414;
    s32 unknown_418;
    s32 length;
} Packet;

typedef struct SemaParam {
    s32 count;
    s32 max;
    s32 initial;
    s32 wait;
    s32 attribute;
    const char *option;
} SemaParam;

typedef struct Iob {
    s32 handle;
    s32 used;
} Iob;

typedef struct Status {
    s32 unknown_00;
    u8 rest[0x43C];
} Status;

extern Packet D_0042B0C0;
extern volatile s32 D_003A3038[32];
extern s32 D_003A30B8;
extern s32 D_003A30BC;
extern s32 D_003A30CC;
extern const char D_00414D78[];
extern s32 *D_0042B088;
extern s32 D_0042BD00;
extern Status D_0042BD50[];
extern u8 D_0042C7C0[];

s32 _sceFsWaitS(s32);
void func_0010F0E8(void);
s32 CreateSema(SemaParam *);
s32 func_0010EA50(void *, s32, s32, void *, s32, void *, s32, void *, void *, s32);
s32 DeleteSema(s32);
void func_0010EFF0(void);
s32 WaitSema(s32);
s32 SignalSema(s32);
Iob *get_iob(s32);
void sceSifWriteBackDCache(void *, s32);

s32 func_00110160(s32 arg0, s32 arg1, s32 *arg2)
{
    SemaParam sema;
    s32 result;
    s32 id;
    s32 status;
    s32 i;
    s32 one = 1;
    Packet *packet = &D_0042B0C0;
    Iob *iob = get_iob(arg0);

    _sceFsWaitS(5);
    D_0042B088 = arg2;
    if (D_003A30BC == 0)
        func_0010F0E8();
    if (iob == 0 || iob->used == 0) {
        func_0010EFF0();
        return -9;
    }
    packet->unknown_414 = 0;
    packet->unknown_418 = 0;
    switch (arg1) {
    case 1:
        WaitSema(D_003A30CC);
        for (i = 0; i < 32; i++) {
            if (D_003A3038[i] != -1)
                break;
        }
        if (i == 32)
            *D_0042B088 = 0;
        else
            *D_0042B088 = 1;
        SignalSema(D_003A30CC);
        func_0010EFF0();
        return one - 1;
    case 2:
        *arg2 = *(s32 *)((u32)&D_0042BD50[D_003A30B8] | 0x20000000);
        func_0010EFF0();
        return 0;
    case 3:
        *(s64 *)arg2 = *(s64 *)((u32)&D_0042BD50[D_003A30B8] | 0x20000000);
        func_0010EFF0();
        return 0;
    }
    packet->handle = iob->handle;
    packet->request = arg1;
    if (arg2 == 0) {
        packet->length = 0;
    } else {
        packet->length = 0x400;
        packet->data = *(IoctlData *)arg2;
    }
    sema.max = 1;
    sema.initial = 0;
    sema.option = D_00414D78;
    id = CreateSema(&sema);
    packet->sema = id;
    packet->result = &result;
    packet->size = 4;
    sceSifWriteBackDCache(&D_0042B0C0, 0x420);
    if (func_0010EA50(D_0042C7C0, 5, 0, &D_0042B0C0, 0x420, &D_0042BD00, 4, 0, 0, 0) < 0) {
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
