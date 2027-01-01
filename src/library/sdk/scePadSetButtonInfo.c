#include "common.h"

typedef struct Packet {
    s32 words[32];
} Packet;

extern Packet D_00430800;
extern u8 D_004305C0[];

s32 sceSifCallRpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);
s32 scePadSetReqState(s32, s32, s32);

s32 scePadSetButtonInfo(s32 arg0, s32 arg1, s32 arg2)
{
    D_00430800.words[0] = 10;
    D_00430800.words[1] = arg0;
    D_00430800.words[2] = arg1;
    D_00430800.words[3] = arg2;

    if (sceSifCallRpc(D_004305C0, 1, 0, &D_00430800, 128, &D_00430800, 128, NULL, NULL) < 0)
        return 0;
    if (D_00430800.words[4] == 1)
        scePadSetReqState(arg0, arg1, 2);
    return D_00430800.words[4];
}
