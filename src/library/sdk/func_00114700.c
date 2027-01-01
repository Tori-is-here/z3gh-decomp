#include "common.h"

typedef struct Call {
    s32 number;
    s32 address;
} Call;

extern Call D_003A3F00[];
extern u8 D_003A3758[];

s32 func_00114698(void);
void func_00114630(s32, s32);
void func_00114640(u32, void *, s32);
s32 func_00114688(s32);
void FlushCache_0010A4E0(s32);

void func_00114700(void)
{
    u32 i;

    if (func_00114698() == 0)
        return;
    func_00114630(D_003A3F00[0].number, D_003A3F00[0].address);
    func_00114640(0x80074000, D_003A3758, 0x7A8);
    FlushCache_0010A4E0(0);
    FlushCache_0010A4E0(2);
    func_00114630(D_003A3F00[1].number, D_003A3F00[1].address);
    for (i = 2; i < 3; i++)
        func_00114630(D_003A3F00[i].number, func_00114688(D_003A3F00[i].number));
}
