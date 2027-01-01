#include "common.h"

typedef struct Iob {
    s32 fd;
    s32 used;
    s32 unknown_08;
    s32 unknown_0C;
} Iob;

extern Iob D_0042C5C0[];

typedef struct SemaParam {
    s32 count;
    s32 max;
    s32 initial;
    s32 waiting;
    s32 attribute;
    const void *option;
} SemaParam;

s32 CreateSema(SemaParam *);
s32 DeleteSema(s32);
s32 WaitSema(s32);
s32 _sceFsWaitS(s32);
s32 func_0010EA50(void *, s32, s32, void *, s32, void *, s32, void *, void *, void *);
void func_0010EFF0(void);
Iob *get_iob(s32);

extern s32 D_003A30BC;
extern s32 D_0042BD00[];
extern s32 D_0042C7C0[];

void func_0010F0E8(void);

typedef struct Packet {
    s32 sema;
    s32 *result;
    s32 size;
    char name[1024];
} Packet;

extern const char D_00414DA8[];
extern Packet D_0042B0C0;

s32 func_001106D0(const char *arg0, s32 arg1)
{
    Packet *packet = &D_0042B0C0;
    SemaParam sema;
    s32 result;
    s32 id;
    s32 accepted;
    s32 i;

    _sceFsWaitS(arg1);
    if (D_003A30BC == 0)
        func_0010F0E8();
    for (i = 0; i < 1024; i++) {
        if ((packet->name[i] = arg0[i]) == 0)
            break;
    }
    if (i == 1024) {
        packet->name[1023] = 0;
        i = 1023;
    }
    sema.max = 1;
    sema.initial = 0;
    sema.option = D_00414DA8;
    id = CreateSema(&sema);
    packet->sema = id;
    packet->result = &result;
    packet->size = 4;
    if (func_0010EA50(D_0042C7C0, arg1, 0, &D_0042B0C0, i + 13, D_0042BD00, 4, 0, 0, 0) < 0) {
        DeleteSema(id);
        func_0010EFF0();
        return -11;
    }
    accepted = *(s32 *)((u32)D_0042BD00 | 0x20000000);
    func_0010EFF0();
    if (accepted == 0) {
        DeleteSema(id);
        return -11;
    }
    WaitSema(id);
    DeleteSema(id);
    return result;
}
