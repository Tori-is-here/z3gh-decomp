#ifndef BIT_READER_H
#define BIT_READER_H

#include "common.h"

/*
 * Reads a big-endian bit stream, as CRI's video code does. The macros work on
 * these variables of the function that uses them:
 *     u8 *data     the next byte to load
 *     u32 window   the 32 bits that come next, already shifted into place
 *     u32 word     the 32 bits behind them
 *     s32 bit      how many bits of `window` are used up
 */
#define LOAD_WORD(to) \
    to = *(s8 *)data; \
    data++; \
    to <<= 8; \
    to |= *data; \
    data++; \
    to <<= 8; \
    to |= *data; \
    data++; \
    to <<= 8; \
    to |= *data; \
    data++;

/* Start at the address `start`, which needs no alignment. */
#define START_BITS(start) \
    data = (u8 *)((s32)(start) & ~3); \
    bit = ((start)-data) << 3; \
    LOAD_WORD(window) \
    window <<= bit; \
    LOAD_WORD(word)

/* Start behind the 32-bit start code at `start`. */
#define START_BITS_AFTER_CODE(start) \
    data = (u8 *)((s32)(start) & ~3); \
    bit = ((start)-data) * 8; \
    data += 4; \
    LOAD_WORD(word) \
    if (bit != 0) { \
        window = word; \
        window <<= bit; \
    } else { \
        window = word; \
    } \
    LOAD_WORD(word)

/* The next `count` bits, from 1 to 31. */
#define GET_BITS(out, count) \
    if (bit >= 32 - (count)) { \
        bit -= 32 - (count); \
        if (bit != 0) { \
            window |= word >> ((count)-bit); \
            out = window >> (32 - (count)); \
            window = word << bit; \
        } else { \
            out = window >> (32 - (count)); \
            window = word; \
        } \
        LOAD_WORD(word) \
    } else { \
        out = window >> (32 - (count)); \
        bit += (count); \
        window <<= (count); \
    }
/* All 32 bits at once. */
#define GET_WORD(out) \
    if (bit != 0) { \
        out = window | (word >> (32 - bit)); \
        window = word << bit; \
    } else { \
        out = window; \
        window = word; \
    } \
    LOAD_WORD(word)

#define GET_BIT(out) \
    out = window >> 31; \
    if (bit == 31) { \
        bit = 0; \
        window = word; \
        LOAD_WORD(word) \
    } else { \
        bit++; \
        window <<= 1; \
    }

#define GET_2_BITS(out) \
    if (bit >= 30) { \
        bit -= 30; \
        if (bit != 0) { \
            window |= word >> 1; \
            out = window >> 30; \
            window = word << 1; \
        } else { \
            out = window >> 30; \
            window = word; \
        } \
        LOAD_WORD(word) \
    } else { \
        out = window >> 30; \
        window <<= 2; \
        bit += 2; \
    }

#define SKIP_BITS(count) \
    bit += (count); \
    if (bit >= 32) { \
        bit -= 32; \
        window = word << bit; \
        LOAD_WORD(word) \
    } else { \
        window <<= (count); \
    }

/* Look at the next bits and leave them in place. */
#define PEEK_BITS(out, count) \
    out = window >> (32 - (count)); \
    if (bit > 32 - (count)) \
        out |= word >> (64 - (count)-bit)

#endif
