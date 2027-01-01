#include "common.h"

extern const char D_00415310[];
extern const char D_00415330[];
extern s32 D_003A47DC;
extern s32 D_003A47D8;
extern volatile s32 D_003A47A4;
extern s32 D_003A47BC;
extern volatile s32 D_003A47C8;
extern s32 D_003A47D0;
extern s32 D_003A47D4;
extern s32 D_003A47CC;
extern s32 D_003A47B8;
extern s32 D_003A4790;
extern s32 D_00430C00;
extern volatile s32 D_003A47AC;
extern volatile s32 D_003A47A8;
extern volatile s32 D_003A47A0;
extern s32 D_003A47C4;

typedef struct Client {
    u8 pad_00[0x24];
    s32 server;
} Client;

typedef struct Reply {
    s32 result;
    s32 first;
    s32 second;
    s32 kind;
} Reply;

extern Client D_00430BA8;
extern Reply D_003A5980;

s32 func_00118C00(s32);
void sceSifInitRpc(s32);
s32 sceSifBindRpc(void *, s32, s32);
void format_deci2_debug_output(const char *, ...);
void sceSifWriteBackDCache(void *, s32);
s32 sceSifCallRpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);
void func_00118460(void);
void func_00118378(void);
void func_001185D8(void);

#define UNCACHED(field) (*(s32 *)((u32) & reply->field | 0x20000000))

s32 func_00118E78(s32 arg0)
{
    s32 result;
    s32 status;
    Reply *reply;
    s32 i;
    s32 kind;
    s32 first;
    s32 second;

    if (func_00118C00(1) != 0)
        return 0;
    sceSifInitRpc(0);
    D_003A47CC = -1;
    D_003A47BC = -1;
    D_003A47A4 = 1;
    D_003A47D4 = -1;
    D_003A47D0 = -1;
    D_003A47D8 = -1;
    D_003A47C8 = -1;
    D_003A47B8 = 0;
    D_003A47DC++;
    while (1) {
        status = sceSifBindRpc(&D_00430BA8, 0x80000592, 0);
        if (status < 0) {
            if (D_003A4790 > 0)
                format_deci2_debug_output(D_00415310, status, D_003A47DC);
            i = 0x100000;
            do {
                i--;
            } while (i != -1);
            continue;
        }
        if (D_00430BA8.server != 0) {
            D_003A47D8 = 0;
            D_00430C00 = arg0;
            sceSifWriteBackDCache(&D_00430C00, 4);
            reply = &D_003A5980;
            if (sceSifCallRpc(&D_00430BA8, 0, 0, &D_00430C00, 4, reply, 16, 0, 0) < 0) {
                D_003A47A4 = 0;
                return 0;
            }
            break;
        }
        i = 0x100000;
        do {
            i--;
        } while (i != -1);
    }
    first = UNCACHED(first);
    second = UNCACHED(second);
    kind = UNCACHED(kind);
    result = 1;
    if (kind != 0xFF) {
        if (kind == 0xFE)
            D_003A4790 = result;
        else if (first / 256 < 2 || second / 256 < 2)
            result = 2;
    }
    D_003A47A4 = 0;
    switch (arg0) {
    case 5:
        if (D_003A4790 > 0)
            format_deci2_debug_output(D_00415330);
        func_00118460();
        D_003A47A8 = -1;
        D_003A47AC = -1;
        D_003A47A0 = -1;
        D_003A47C4 = 0;
        break;
    case 0:
    case 1:
    default:
        func_00118378();
        func_001185D8();
        D_003A47C4 = 1;
        break;
    }
    return result;
}
