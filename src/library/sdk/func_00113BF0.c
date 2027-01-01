#include "common.h"

typedef struct Entry {
    s32 number;
    s32 value;
} Entry;

extern Entry D_003A3468[];
extern u8 D_003A30E8[];
extern s32 D_003A3460;

void func_00113BE0(s32, s32);
void func_00113B88(u32, void *, s32);
void FlushCache_0010A4E0(s32);
s32 func_00113BD0(s32);

void func_00113BF0(void)
{
    u32 i;

    func_00113BE0(D_003A3468[0].number, D_003A3468[0].value);
    func_00113B88(0x80075000, D_003A30E8, 0x330);
    FlushCache_0010A4E0(0);
    FlushCache_0010A4E0(2);
    func_00113BE0(D_003A3468[1].number, D_003A3468[1].value);
    func_00113BE0(D_003A3468[2].number, D_003A3468[2].value);
    for (i = 3; i < 8; i++)
        func_00113BE0(D_003A3468[i].number, func_00113BD0(D_003A3468[i].number));
    D_003A3460 = func_00113BD0(3);
}
