#include "bit_reader.h"

extern const s16 D_003DCC40[];

s32 func_0017F520(const u8 *arg0, s32 arg1, s32 arg2)
{
    const u8 *data;
    u32 window;
    u32 word;
    s32 bit;
    u32 code;
    const u8 *end;
    s32 entry;
    s32 length;

    START_BITS(arg0);
    GET_WORD(code);
    if (code != 0x101)
        return 0;
    GET_BITS(code, 5);
    GET_BIT(code);
    if (code != 0)
        return 0;
    GET_BIT(code);
    if (code == 0)
        return 0;
    PEEK_BITS(code, 6);
    switch (code) {
    case 22:
    case 23:
        SKIP_BITS(5);
        break;
    case 11:
        SKIP_BITS(6);
        break;
    default:
        return 0;
    }
    arg2--;
    while (1) {
        PEEK_BITS(code, 11);
        if (code == 8) {
            SKIP_BITS(11);
            arg2 -= 33;
            if (arg2 > 33)
                continue;
        }
        break;
    }
    if (arg2 < 1 || arg2 > 33)
        return 0;
    entry = D_003DCC40[arg2];
    length = entry & 0xFF;
    GET_BITS(code, length);
    if (code != entry >> 8)
        return 0;
    PEEK_BITS(code, 6);
    switch (code) {
    case 22:
    case 23:
        SKIP_BITS(5);
        break;
    case 11:
        SKIP_BITS(6);
        break;
    default:
        return 0;
    }
    end = data + ((bit + 7) >> 3) - 8;
    if (arg1 < end - arg0)
        return 0;
    return 1;
}
