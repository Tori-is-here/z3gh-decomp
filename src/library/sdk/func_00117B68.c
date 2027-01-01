#include "common.h"

typedef struct Object {
    u8 pad_00[0x24];
    s32 unknown_24;
} Object;

extern Object D_00430940;
extern s32 D_003A4738;
extern s32 D_003A473C;
extern const char D_00415150[];

void sceSifInitRpc(s32);
s32 sceSifBindRpc(Object *, u32, s32);
void format_deci2_debug_output(const char *, ...);
void FlushCache_0010A4E0(s32);

s32 func_00117B68(void)
{
    s32 i;

    sceSifInitRpc(0);
    do {
        if (sceSifBindRpc(&D_00430940, 0x80000701, 0) < 0) {
            format_deci2_debug_output(D_00415150);
            return -1;
        }
        i = 10000;
        while (--i != -1)
            ;
    } while (D_00430940.unknown_24 == 0);
    D_003A4738 = 0;
    D_003A473C = 0;
    FlushCache_0010A4E0(0);
    return 0;
}
