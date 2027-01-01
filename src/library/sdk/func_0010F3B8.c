#include "common.h"

typedef struct Packet {
    u32 address;
    u32 size;
} Packet;

extern Packet D_0042B0C0;
extern s32 D_003A30BC;
extern s32 D_0042BD00;
extern u8 D_0042C7C0[];

s32 _sceFsWaitS(s32);
void func_0010F0E8(void);
s32 func_0010F2F0(void);
s32 func_0010E948(void);
s32 func_0010EA50(void *, s32, s32, void *, s32, void *, s32, void *, void *, s32);
void func_0010EFF0(void);

s32 func_0010F3B8(u32 arg0, u32 arg1)
{
    s32 result;

    _sceFsWaitS(0xFE);
    if (D_003A30BC == 0)
        func_0010F0E8();
    if (func_0010F2F0() != 0) {
        func_0010EFF0();
        return 0xFFFEFFFC;
    }
    if (func_0010E948() != 0) {
        func_0010EFF0();
        return -16;
    }
    if ((arg0 & 0x3FFF) || arg0 == 0 || arg0 > 0xFFFFF || arg1 == 0 || arg1 > 32) {
        func_0010EFF0();
        return -22;
    }
    D_0042B0C0.address = arg0;
    D_0042B0C0.size = arg1;
    if (func_0010EA50(D_0042C7C0, 0xFE, 0, &D_0042B0C0, 8, &D_0042BD00, 4, NULL, NULL, 0) < 0) {
        func_0010EFF0();
        return -11;
    }
    result = *(s32 *)((u32)&D_0042BD00 | 0x20000000);
    func_0010EFF0();
    return result;
}
