#include "common.h"

typedef struct Packet {
    s32 size;
    s32 result;
    char name[0xFC];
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
char *strncpy_00128990(char *, const char *, u32);
s32 sceSifCallRpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);

s32 func_00113238(const char *arg0, s32 arg1, const void *arg2, s32 *arg3, s32 arg4)
{
    if (func_00112A60() < 0)
        return 0xFFFF0000;
    if (func_00112B60() != 0)
        return 0xFFFEFFFC;
    strncpy_00128990(D_0042CA80.name, arg0, 0xFC);
    D_0042CA80.name[0xFB] = 0;
    if (arg2 != NULL) {
        if (arg1 > 0xFC) {
            *(Block *)D_0042CA80.data = *(const Block *)arg2;
            D_0042CA80.size = 0xFC;
        } else {
            memcpy(D_0042CA80.data, arg2, arg1);
            D_0042CA80.size = arg1;
        }
    } else {
        D_0042CA80.data[0] = 0;
        D_0042CA80.size = 0;
    }
    if (sceSifCallRpc(D_0042CC80, arg4, 0, &D_0042CA80, 0x200, &D_0042CA80, 8, NULL, NULL) < 0)
        return 0xFFFEFFFF;
    {
        s32 result = D_0042CA80.result;
        s32 size = D_0042CA80.size;
        *arg3 = result;
        return size;
    }
}
