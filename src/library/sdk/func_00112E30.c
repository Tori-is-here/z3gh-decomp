#include "common.h"

typedef struct Packet {
    s32 handle;
    s32 size;
    u8 unknown_008[0xFC];
    u8 data[0xFC];
} Packet;

typedef struct Block {
    u8 bytes[252];
} Block;

extern Packet D_0042CA80;
extern u8 D_0042CC80[];

s32 func_00112A60(void);
s32 func_00112B60(void);
void *memcpy(void *, const void *, u32);
char *strncpy(char *, const char *, u32);
s32 sceSifCallRpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);

s32 func_00112E30(s32 arg0, s32 arg1, const void *arg2, s32 *arg3)
{
    if (func_00112A60() < 0)
        return 0xFFFF0000;
    if (func_00112B60() != 0)
        return 0xFFFEFFFC;
    D_0042CA80.handle = arg0;
    if (arg2 != NULL) {
        if (arg1 > 0xFC) {
            *(Block *)D_0042CA80.data = *(const Block *)arg2;
            D_0042CA80.size = 0xFC;
        } else {
            memcpy(D_0042CA80.data, arg2, arg1);
            D_0042CA80.size = arg1;
        }
    } else {
        D_0042CA80.size = 0;
    }
    if (sceSifCallRpc(D_0042CC80, 7, 0, &D_0042CA80, 0x200, &D_0042CA80, 8, NULL, NULL) < 0)
        return 0xFFFEFFFF;
    {
        s32 size = D_0042CA80.size;
        s32 result = D_0042CA80.handle;
        *arg3 = size;
        return result;
    }
}
