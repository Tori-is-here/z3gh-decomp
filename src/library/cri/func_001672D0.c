#include "common.h"

typedef struct Client {
    u8 pad_00[0x24];
    s32 server;
} Client;

extern s32 D_003C863C;
extern s32 D_003C8624;
extern Client D_003C8EC0;
extern const char D_0041AA20[];

s32 sceSifBindRpc(Client *, s32, s32);
void format_deci2_debug_output(const char *, ...);

void func_001672D0(void)
{
    if (D_003C863C == 0) {
        for (;;) {
            s32 i;
            if (sceSifBindRpc(&D_003C8EC0, D_003C8624, 0) < 0) {
                format_deci2_debug_output(D_0041AA20);
                for (;;) {
                }
            }
            if (D_003C8EC0.server != 0)
                break;
            i = 0x10000;
            while (i--) {
            }
        }
    }
    D_003C863C++;
}
