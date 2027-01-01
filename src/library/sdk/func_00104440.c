#include "common.h"

typedef struct Object {
    u8 pad_00[0x82C];
    s32 unknown_82C;
    u8 pad_830[0x38];
    s32 unknown_868;
    u8 pad_86C[0xC];
    s32 unknown_878;
} Object;

s32 func_00107E58(s32);
void func_001095D0(void);

#define CTRL (*(volatile u32 *)0x10002010)
#define BP (*(volatile u32 *)0x10002020)
#define QWC (*(volatile s32 *)0x1000B420)

void func_00104440(Object *arg0)
{
    s32 tries = 0;

    while ((CTRL & 0x80004000) == 0x80000000) {
        u32 bp = BP;
        s32 command = arg0->unknown_82C;
        u32 room = ((bp & 0xFF00) >> 1) + ((bp & 0x30000) >> 9) - (bp & 0x7F);
        if ((command == 0x20000000 || command == 0x30000000 || command == 0x40000000) && room < 32 &&
            QWC == 0) {
            func_00107E58(arg0->unknown_868);
            tries = 0;
            if (arg0->unknown_878 != 0) {
                func_001095D0();
                break;
            }
        }
        if (tries++ > 5000) {
            func_00107E58(arg0->unknown_868);
            tries = 0;
            if (arg0->unknown_878 != 0) {
                func_001095D0();
                break;
            }
        }
    }
    arg0->unknown_82C = 0;
}
