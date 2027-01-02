#include "common.h"

typedef struct Handler {
    s32 function;
    void *argument;
    s32 unknown_08;
} Handler;

typedef struct State {
    void *x0;
    void *x4;
    void *x8;
    Handler *xC;
    s32 x10;
    s32 x14;
    s32 x18;
    s32 *x1C;
} State;

typedef struct Packet {
    volatile s32 unknown_00[3];
    s32 xC;
    void *x10;
} Packet;

s32 func_00114320(void);
s32 func_00114370(void);
void func_0010A4E0(s32);
void func_0010A640(void);
s32 func_00109F70(s32, void *, s32);
void func_0010AE78(s32);
s32 func_0010A670(u32);
s32 func_0010A660(s32, s32);
s32 func_0010D5A8(s32, void *, s32, s32, s32, s32);
void func_0010D068(void);
void func_0010D048(void);
void func_0010D628(void);

extern s32 D_003A3028;
extern State D_00429618;
extern u8 D_00429540[];
extern u8 D_004295C0[];
extern Handler D_00429640[32];
extern void *D_004297C0[32];
extern Packet D_00429600;
extern s32 D_00429614;

void func_0010D0C0(void)
{
    s32 i;

    func_00114320();
    if (D_003A3028 != 0) {
        func_00114370();
        return;
    }
    D_003A3028 = 1;
    D_00429618.x0 = (void *)(((u32)D_00429540) | 0x20000000);
    D_00429618.x8 = 0;
    D_00429618.xC = D_00429640;
    D_00429618.x4 = (void *)(((u32)D_004295C0) | 0x20000000);
    D_00429618.x14 = 0;
    D_00429618.x18 = 0;
    D_00429618.x10 = 32;
    D_00429618.x1C = D_004297C0;
    for (i = 0; i < 32; i++) {
        D_00429640[i].function = 0;
        D_00429640[i].argument = 0;
    }
    for (i = 0; i < 32; i++)
        D_004297C0[i] = 0;
    D_00429640[0].function = func_0010D068;
    D_00429640[0].argument = &D_00429618;
    D_00429640[1].function = func_0010D048;
    D_00429640[1].argument = &D_00429618;
    func_00114370();
    func_0010A4E0(0);
    if ((*((volatile u32 *)0x1000E010)) & 0x20)
        *((volatile u32 *)0x1000E010) = 0x20;
    if (!((*((volatile u32 *)0x1000C000)) & 0x100))
        func_0010A640();
    D_00429614 = func_00109F70(5, func_0010D628, 0);
    func_0010AE78(5);
    D_00429618.x8 = func_0010A670(0x80000000);
    if (D_00429618.x8 != 0) {
        D_00429600.x10 = D_00429540;
        func_0010D5A8(0x80000000, &D_00429600, 20, 0, 0, 0);
        return;
    }
    while (!(func_0010A670(4) & 0x20000))
        ;
    D_00429618.x8 = func_0010A670(2);
    func_0010A660(0x80000000, D_00429618.x8);
    func_0010A660(0x80000001, (s32)(&D_00429618));
    D_00429600.x10 = D_00429540;
    D_00429600.xC = 0;
    func_0010D5A8(0x80000002, &D_00429600, 20, 0, 0, 0);
}
