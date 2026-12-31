#include "m2c_prelude.h"

extern u8 D_00427CC0[4];
extern u8 D_00427CC4[4];
extern u8 D_0049C020[];
extern s8 D_004C6F10[];

void func_002AF670(u32 value)
{
    s32 index = D_004C6F10[0];
    s32 type = (value & 0xFFFF0000) >> 16;
    s32 key = value & 0xFFFF;
    s32 *player = (s32 *)(D_0049C020 + index * 0x1210 + 0x80);

    switch (type) {
    case 100:
    case 102:
    case 104:
    case 106:
        switch (key) {
        case 0:
        case 2:
        case 3:
        case 4:
        case 10:
        case 11:
        case 12:
        case 13:
            player[0x477] = D_00427CC0[(type - 100) / 2];
            break;
        case 7:
            player[0x477] = D_00427CC4[(type - 100) / 2];
            break;
        case 17:
            player[0x477] = 4;
            break;
        case 34:
            player[0x477] = 5;
            break;
        default:
            player[0x477] = 0;
            break;
        }
        break;
    default:
        return;
    }
}
