#include "common.h"

typedef struct Packet {
    s32 sema;
    s32 *result;
    s32 size;
    s32 mode;
    u8 name[1024];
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
extern const char D_00414E38[];
extern s32 D_0042BD00;
extern u8 D_0042C7C0[];

s32 _sceFsWaitS(s32);
void func_0010F0E8(void);
s32 CreateSema(SemaParam *);
s32 func_0010EA50(void *, s32, s32, void *, s32, void *, s32, void *, void *, s32);
s32 DeleteSema(s32);
void func_0010EFF0(void);
s32 WaitSema(s32);

s32 func_001111D0(const u8 *arg0, s32 arg1)
{
    SemaParam sema;
    s32 id;
    s32 result;
    s32 i;
    Packet *packet = &D_0042B0C0;

    _sceFsWaitS(12);
    if (!D_003A30BC)
        func_0010F0E8();
    for (i = 0; i < 1024; i++) {
        if (!(packet->name[i] = arg0[i]))
            break;
    }

    if (i == 1024) {
        packet->name[1023] = 0;
        i = 1023;
    }
    packet->mode = arg1;
    sema.initial = 0;
    sema.max = 1;
    sema.option = D_00414E38;
    id = CreateSema(&sema);
    packet->result = &result;
    packet->sema = id;
    packet->size = 4;
    if (func_0010EA50(D_0042C7C0, 12, 0, &D_0042B0C0, i + 17, &D_0042BD00, 4, 0, 0, 0) < 0) {
        DeleteSema(id);
        func_0010EFF0();
        return -11;
    } else {
        s32 status = *(s32 *)((u32)&D_0042BD00 | 0x20000000);
        func_0010EFF0();
        if (!status) {
            DeleteSema(id);
            return -11;
        }
        WaitSema(id);
        DeleteSema(id);
        return result;
    }
}
