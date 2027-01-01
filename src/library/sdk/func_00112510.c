#include "common.h"

typedef struct Client {
    u8 pad_00[0x24];
    void *server;
} Client;

extern Client D_0042C8C0;
extern s32 D_003A30D8;

s32 sceSifBindRpc(Client *, u32, s32);

s32 func_00112510(void)
{
    s32 i;

    for (;;) {
        if (sceSifBindRpc(&D_0042C8C0, 0x80000003, 0) < 0)
            return -1;
        if (D_0042C8C0.server != 0) {
            D_003A30D8 = 0;
            break;
        }
        i = 0x100000;
        do {
            i--;
        } while (i != -1);
    }
    return 0;
}
