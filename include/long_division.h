#ifndef LONG_DIVISION_H
#define LONG_DIVISION_H

/* Division of 64-bit integers with 32-bit instructions, shared by __divdi3, __moddi3, __udivdi3 and
 * __umoddi3. Every file has its own copy of the table, so it defines LEADING_ZERO_TABLE first. */
#include "common.h"

typedef union Long {
    s64 whole;
    struct {
        s32 low;
        s32 high;
    } part;
} Long;

/* One 16-bit digit of the quotient: divides by the upper half and corrects the estimate. */
#define DIVIDE_DIGIT(quotient, rest, value, next, divisor)                                         \
    {                                                                                              \
        rest = (value) % half_high;                                                                \
        quotient = (value) / half_high;                                                            \
        product = quotient * half_low;                                                             \
        rest = (rest << 16) | (next);                                                              \
        if (rest < product) {                                                                      \
            quotient--;                                                                            \
            rest += (divisor);                                                                     \
            if (rest >= (divisor)) {                                                               \
                if (rest < product) {                                                              \
                    quotient--;                                                                    \
                    rest += (divisor);                                                             \
                }                                                                                  \
            }                                                                                      \
        }                                                                                          \
        rest -= product;                                                                           \
    }

/* Divides the 64 bits high:low by a divisor whose top bit is set. */
#define DIVIDE(quotient, remainder, high, low, divisor)                                            \
    do {                                                                                           \
        u32 top;                                                                                   \
        u32 bottom;                                                                                \
        u32 middle;                                                                                \
        u32 rest;                                                                                  \
        u32 product;                                                                               \
        u32 half_high = (divisor) >> 16;                                                           \
        u32 half_low = (divisor) & 0xFFFF;                                                         \
        DIVIDE_DIGIT(top, middle, high, (low) >> 16, divisor)                                      \
        DIVIDE_DIGIT(bottom, rest, middle, (low) & 0xFFFF, divisor)                                \
        quotient = (top << 16) | bottom;                                                           \
        remainder = rest;                                                                          \
    } while (0)

#define COUNT_LEADING_ZEROS(count, value)                                                          \
    {                                                                                              \
        u32 number = value;                                                                        \
        u32 bits = number <= 0xFFFF ? (number <= 0xFF ? 0 : 8) : (number <= 0xFFFFFF ? 16 : 24);   \
        count = 32 - (LEADING_ZERO_TABLE[number >> bits] + bits);                                  \
    }

#define SUBTRACT(high, low, other_high, other_low)                                                 \
    do {                                                                                           \
        u32 difference = (low) - (other_low);                                                      \
        high = (high) - (other_high) - (difference > (low));                                       \
        low = difference;                                                                          \
    } while (0)

#define MULTIPLY(high, low, left, right)                                                           \
    __asm__("multu %2, %3" : "=l"(low), "=h"(high) : "r"(left), "r"(right))

static inline s64 negate_long(s64 value)
{
    Long old;
    Long negated;

    old.whole = value;
    negated.part.low = -old.part.low;
    negated.part.high = -old.part.high - ((u32)negated.part.low > 0);
    return negated.whole;
}

static inline u64 divide_long(u64 numerator, u64 denominator, u64 *remainder)
{
    Long n;
    Long d;
    Long r;
    Long q;
    u32 d0, d1, n0, n1, n2, q0, q1, shift, back;

    n.whole = numerator;
    d.whole = denominator;
    d0 = d.part.low;
    d1 = d.part.high;
    n0 = n.part.low;
    n1 = n.part.high;
    if (d1 == 0) {
        if (d0 > n1) {
            COUNT_LEADING_ZEROS(shift, d0);
            if (shift != 0) {
                d0 = d0 << shift;
                n1 = (n1 << shift) | (n0 >> (32 - shift));
                n0 = n0 << shift;
            }
            DIVIDE(q0, n0, n1, n0, d0);
            q1 = 0;
        } else {
            if (d0 == 0) {
                d0 = 1 / d0; /* division by zero on purpose */
            }
            COUNT_LEADING_ZEROS(shift, d0);
            if (shift == 0) {
                n1 -= d0;
                q1 = 1;
            } else {
                back = 32 - shift;
                d0 = d0 << shift;
                n2 = n1 >> back;
                n1 = (n1 << shift) | (n0 >> back);
                n0 = n0 << shift;
                DIVIDE(q1, n1, n2, n1, d0);
            }
            DIVIDE(q0, n0, n1, n0, d0);
        }
        if (remainder != 0) {
            r.part.low = n0 >> shift;
            r.part.high = 0;
            *remainder = r.whole;
        }
    } else if (d1 > n1) {
        q0 = 0;
        q1 = 0;
        if (remainder != 0) {
            r.part.low = n0;
            r.part.high = n1;
            *remainder = r.whole;
        }
    } else {
        COUNT_LEADING_ZEROS(shift, d1);
        if (shift == 0) {
            if (n1 > d1 || n0 >= d0) {
                q0 = 1;
                SUBTRACT(n1, n0, d1, d0);
            } else {
                q0 = 0;
            }
            q1 = 0;
            if (remainder != 0) {
                r.part.low = n0;
                r.part.high = n1;
                *remainder = r.whole;
            }
        } else {
            u32 m0, m1;

            back = 32 - shift;
            d1 = (d1 << shift) | (d0 >> back);
            d0 = d0 << shift;
            n2 = n1 >> back;
            n1 = (n1 << shift) | (n0 >> back);
            n0 = n0 << shift;
            DIVIDE(q0, n1, n2, n1, d1);
            MULTIPLY(m1, m0, q0, d0);
            if (m1 > n1 || (m1 == n1 && m0 > n0)) {
                q0--;
                SUBTRACT(m1, m0, d1, d0);
            }
            q1 = 0;
            if (remainder != 0) {
                SUBTRACT(n1, n0, m1, m0);
                r.part.low = (n1 << back) | (n0 >> shift);
                r.part.high = n1 >> shift;
                *remainder = r.whole;
            }
        }
    }
    q.part.low = q0;
    q.part.high = q1;
    return q.whole;
}

#endif
