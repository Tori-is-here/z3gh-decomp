#include "m2c_prelude.h"

M2C_UNK memcpy_001256A0();
s32 sceSifCallRpc(void *, s32, s32, void *, s32, void *, s16, void *, void *);
s32 sceSifCheckStatRpc();
extern void *D_00427FA0;
extern s32 D_00427FA8;
extern s32 D_00427FAC;
extern s32 D_00427FB0;
extern s32 D_00427FB4;
extern s32 D_00427FB8;
extern s32 D_00427FC8;
extern s32 D_00427FCC;
typedef struct { s32 x, y, z, w; } Reply;
extern volatile Reply D_004362C0[];
extern M2C_UNK D_004363C0[];
extern s32 D_00436410[];
extern s32 D_00436414[];
extern s32 D_00436418[];
extern s32 D_0043641C[];
extern s32 D_00436420[];
extern s32 D_00436424[];
typedef struct { f32 x, y; } Pair;
extern Pair D_00436428[];

s32 func_00144CA0(u8 *arg0)
{
    volatile s32 *reply;
    if (D_00427FA8 != 0)
        return -2;
    do {} while (sceSifCheckStatRpc(D_004363C0) != 0);
    memcpy_001256A0(D_00427FA0, arg0, 0x10);
    if (sceSifCallRpc(D_004363C0, 0x17, 0, D_00427FA0, 0x10, (void *)D_004362C0, 0x10, 0, 0) < 0)
        return -1;
    if (D_004362C0[0].x == -1)
        return -2;
    reply = (volatile s32 *)D_004362C0;
    *(s32 *)(arg0 + 0x14) = reply[0];
    D_00427FC8 = reply[1];
    D_00427FCC = reply[2];
    *D_00436410 = *(s32 *)(arg0 + 0);
    *D_00436414 = *(s32 *)(arg0 + 4);
    *D_00436418 = *(s32 *)(arg0 + 8);
    *D_0043641C = *(s32 *)(arg0 + 0xC);
    *D_00436420 = *(s32 *)(arg0 + 0x10);
    *D_00436424 = *(s32 *)(arg0 + 0x14);
    *D_00436428 = *(Pair *)(arg0 + 0x18);
    D_00427FA8 = 3;
    D_00427FAC = 0;
    D_00427FB4 = *(s32 *)(arg0 + 0xC);
    D_00427FB8 = *(s32 *)(arg0 + 0x14);
    D_00427FB0 = *(s32 *)(arg0 + 4);
    return 0;
}
