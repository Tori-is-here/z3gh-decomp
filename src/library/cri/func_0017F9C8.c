#include "common.h"

#define LOAD_WORD(to)                                                                                        \
    to = *(s8 *)data;                                                                                        \
    data++;                                                                                                  \
    to <<= 8;                                                                                                \
    to |= *data;                                                                                             \
    data++;                                                                                                  \
    to <<= 8;                                                                                                \
    to |= *data;                                                                                             \
    data++;                                                                                                  \
    to <<= 8;                                                                                                \
    to |= *data;                                                                                             \
    data++;

#define NEXT_WORD() LOAD_WORD(word)

#define GET_WORD(out)                                                                                        \
    if (bit != 0) {                                                                                          \
        out = window | (word >> (32 - bit));                                                                 \
        window = word << bit;                                                                                \
    } else {                                                                                                 \
        out = window;                                                                                        \
        window = word;                                                                                       \
    }                                                                                                        \
    NEXT_WORD()

#define GET_BITS(out, n)                                                                                     \
    if (bit >= 32 - (n)) {                                                                                   \
        bit -= 32 - (n);                                                                                     \
        if (bit != 0) {                                                                                      \
            window |= word >> ((n) - bit);                                                                   \
            out = window >> (32 - (n));                                                                      \
            window = word << bit;                                                                            \
        } else {                                                                                             \
            out = window >> (32 - (n));                                                                      \
            window = word;                                                                                   \
        }                                                                                                    \
        NEXT_WORD()                                                                                          \
    } else {                                                                                                 \
        out = window >> (32 - (n));                                                                          \
        bit += (n);                                                                                          \
        window <<= (n);                                                                                      \
    }

#define GET_BIT(out)                                                                                         \
    out = window >> 31;                                                                                      \
    if (bit == 31) {                                                                                         \
        bit = 0;                                                                                             \
        window = word;                                                                                       \
        NEXT_WORD()                                                                                          \
    } else {                                                                                                 \
        bit++;                                                                                               \
        window <<= 1;                                                                                        \
    }

#define SKIP_BITS(n)                                                                                         \
    bit += (n);                                                                                              \
    if (bit >= 32) {                                                                                         \
        bit -= 32;                                                                                           \
        window = word << bit;                                                                                \
        NEXT_WORD()                                                                                          \
    } else {                                                                                                 \
        window <<= (n);                                                                                      \
    }

#define PEEK_BITS(out, n)                                                                                    \
    out = window >> (32 - (n));                                                                              \
    if (bit > 32 - (n))                                                                                      \
        out |= word >> (64 - (n) - bit);

extern const s16 D_003DCC40[];

const u8 *func_0017F308(const u8 *, s32, s32);
s32 func_0017F170(const u8 *);

s32 func_0017F9C8(const u8 *arg0, s32 arg1, s32 arg2)
{
    const u8 *data;
    const u8 *end;
    const u8 *found;
    u32 window;
    u32 word;
    s32 bit;
    u32 code;
    s32 entry;
    s32 length;
    s32 offset;
    s32 flags;

    data = (u8 *)((s32)arg0 & ~3);
    bit = (arg0 - data) * 8;
    LOAD_WORD(window);
    LOAD_WORD(word);
    window <<= bit;
    GET_WORD(code);
    if (code != 0x101) {
        return 0;
    }
    GET_BITS(code, 5);
    GET_BIT(code);
    if (code != 0) {
        return 0;
    }
    GET_BIT(code);
    if (code == 0) {
        return 0;
    }
    PEEK_BITS(code, 5);
    if (code != 7) {
        return 0;
    }
    SKIP_BITS(5);

    arg2--;
    while (1) {
        PEEK_BITS(code, 11);
        if (code == 8) {
            SKIP_BITS(11);
            arg2 -= 33;
            if (arg2 > 33) {
                continue;
            }
        }
        break;
    }
    if (arg2 < 1 || arg2 > 33) {
        return 0;
    }
    entry = D_003DCC40[arg2];
    length = entry & 0xFF;
    GET_BITS(code, length);
    if (code != entry >> 8) {
        return 0;
    }
    PEEK_BITS(code, 5);
    if (code != 7) {
        return 0;
    }
    SKIP_BITS(5);

    end = data + ((bit + 7) >> 3) - 8;
    offset = end - arg0;
    if (arg1 < offset) {
        return 0;
    }
    goto find;
other:
    if (!(flags & 8)) {
        goto no;
    }
    if (!(found[7] & 0x40)) {
        goto no;
    }
    offset = found - arg0 + 7;
    if (arg1 < offset) {
    no:
        return 0;
    }
    goto yes;
find:
    while (1) {
        found = func_0017F308(end, arg1 - offset, 0xCC);
        if (found == 0) {
            return 0;
        }
        flags = func_0017F170(found);
        if (flags & 4) {
            if ((((found[5] & 3) << 1) | ((u32)(s8)found[6] >> 31)) != 3) {
                return 0;
            }
            end = found + 1;
            offset = found - arg0 + 1;
            continue;
        }
        if (flags & 0x40) {
            end = found + 1;
            offset = found - arg0 + 1;
            continue;
        }
        break;
    }
    if (!(flags & 0x80)) {
        goto other;
    }
    end = (const u8 *)((s32)found - (s32)arg0);
    offset = (s32)end + 4;
    if (arg1 < offset) {
        goto no2;
    }
yes:
    do {
        return 1;
    } while (0);
no2:
    return 0;
}
