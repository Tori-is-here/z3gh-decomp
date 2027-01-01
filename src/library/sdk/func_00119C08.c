#include "common.h"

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
s32 SignalSema(s32);
s32 WaitSema(s32);

typedef struct Client {
    u8 pad_00[0x24];
    void *volatile server;
    u8 pad_28[4];
} Client;

void format_deci2_debug_output(const char *, ...);
void func_0011A658(s32, s32, s32);
s32 sceSifBindRpc(void *, u32, s32);
s32 sceSifCallRpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);
void sceSifInitRpc(s32);

extern s32 D_003A634C;
extern s32 D_003A6350;
extern const char D_00415408[];
extern const char D_00415418[];
extern const char D_00415430[];
extern const char D_00415448[];
extern const char D_00415470[];
extern Client D_00430C40;
extern s32 D_00430CC0[];
extern s32 D_00432200[];

s32 func_00119C08(void)
{
    SemaParam sema;
    s32 i = 0;
    s32 result;
    s32 delay;
    Client *client;
    s32 *reply;

    if (D_003A634C < 0) {
        sema.option = D_00415408;
        sema.initial = 1;
        sema.max = 1;
        D_003A634C = CreateSema(&sema);
        if (D_003A634C == -1)
            return -101;
        sema.option = D_00415418;
        sema.initial = 0;
        sema.max = 1;
        D_003A6350 = CreateSema(&sema);
        if (D_003A6350 == -1) {
            DeleteSema(D_003A634C);
            D_003A634C = -1;
            return -101;
        }
    }
    func_0011A658(0, 0, 0);
    WaitSema(D_003A634C);
    sceSifInitRpc(0);
    while (1) {
        if (sceSifBindRpc(&D_00430C40, 0x80000400, 0) < 0) {
            format_deci2_debug_output(D_00415430);
            while (1)
                ;
        }
        if (D_00430C40.server != 0)
            break;
        delay = 0x100000;
        do {
            delay--;
        } while (delay != 0);
        if (++i >= 512) {
            format_deci2_debug_output(D_00415430);
            return -91;
        }
    }
    client = &D_00430C40;
    reply = D_00432200;
    result = sceSifCallRpc(client, 254, 0, D_00430CC0, 48, reply, 12, 0, 0);
    SignalSema(D_003A634C);
    if (result < 0) {
        client->server = 0;
        return -91;
    }
    if (reply[1] < 0x20A) {
        format_deci2_debug_output(D_00415448);
        client->server = 0;
        return -120;
    }
    if (reply[2] < 0x20E) {
        format_deci2_debug_output(D_00415470);
        D_00430C40.server = 0;
        return -121;
    }
    return D_00432200[0];
}
