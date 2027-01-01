#include "common.h"

extern const char D_00414DD8[];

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
    char from[1024];
    char to[1024];
    u8 data[1024];
    s32 data_size;
} Packet;

extern Packet D_0042B0C0;

s32 func_00110A78(const char *arg0, const char *arg1, const u8 *arg2, s32 arg3)
{
    SemaParam sema;
    s32 result;
    s32 id;
    s32 status;
    s32 i;
    Packet *packet = &D_0042B0C0;

    _sceFsWaitS(14);
    if (D_003A30BC == 0)
        func_0010F0E8();
    for (i = 0; i < 1024; i++) {
        if ((packet->from[i] = arg0[i]) == 0)
            break;
    }
    if (i == 1024)
        packet->from[1023] = 0;
    if (arg1 == NULL) {
        packet->to[0] = 0;
    } else {
        for (i = 0; i < 1024; i++) {
            if ((packet->to[i] = arg1[i]) == 0)
                break;
        }
        if (i == 1024)
            packet->to[1023] = 0;
    }
    if (arg3 > 1024) {
        func_0010EFF0();
        return -7;
    }
    for (i = 0; i < arg3; i++)
        packet->data[i] = arg2[i];
    packet->data_size = arg3;
    sema.max = 1;
    sema.initial = 0;
    sema.option = D_00414DD8;
    id = CreateSema(&sema);
    packet->size = 4;
    packet->result = &result;
    packet->sema = id;
    sceSifWriteBackDCache(&D_0042B0C0, 0xC10);
    if (func_0010EA50(D_0042C7C0, 14, 0, &D_0042B0C0, 0xC10, &D_0042BD00, 4, NULL, NULL, 0) < 0) {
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
