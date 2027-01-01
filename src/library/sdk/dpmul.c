#include "common.h"

typedef struct Number {
    u32 kind;
    u32 sign;
    s32 exponent;
    u64 fraction;
} Number;

void func_00121570(u64 *, Number *);
u64 func_00121498(Number *);
u64 func_0011F640(u64, u64);

extern Number D_00416090;

static inline s32 is_nan(Number *number) { return number->kind < 2; }

static inline s32 is_infinite(Number *number) { return number->kind == 4; }

static inline s32 is_zero(Number *number) { return number->kind == 2; }

static inline Number *multiply(Number *left, Number *right, Number *result)
{
    u64 low;
    u64 high;
    u64 middle_low;

    if (is_nan(left)) {
        left->sign = left->sign != right->sign;
        return left;
    }
    if (is_nan(right)) {
        right->sign = left->sign != right->sign;
        return right;
    }
    if (is_infinite(left)) {
        if (is_zero(right)) {
            return &D_00416090;
        }
        left->sign = left->sign != right->sign;
        return left;
    }
    if (is_infinite(right)) {
        if (is_zero(left)) {
            return &D_00416090;
        }
        right->sign = left->sign != right->sign;
        return right;
    }
    if (is_zero(left)) {
        left->sign = left->sign != right->sign;
        return left;
    }
    if (is_zero(right)) {
        right->sign = left->sign != right->sign;
        return right;
    }
    {
        u64 left_low = left->fraction & 0xFFFFFFFF;
        u64 left_high = left->fraction >> 32;
        u64 right_low = right->fraction & 0xFFFFFFFF;

        u64 right_high = right->fraction >> 32;
        u64 low_low = right_low * left_low;
        u64 high_low = right_high * left_low;
        u64 low_high = right_low * left_high;
        u64 high_high = right_high * left_high;
        u64 middle = high_low + low_high;
        u64 carry = 0;

        if (middle < high_low) {
            carry = 0x100000000;
        }
        middle_low = low_low + (middle << 32);
        if (middle_low < low_low) {
            carry++;
        }
        high = carry + (((middle >> 32) & 0xFFFFFFFF) + high_high);
        low = middle_low;
    }
    result->exponent = left->exponent + right->exponent;
    result->sign = left->sign != right->sign;
    result->exponent += 4;
    while (high >= 0x2000000000000000) {
        result->exponent++;
        if (high & 1) {
            low >>= 1;
            low |= 0x8000000000000000;
        }
        high >>= 1;
    }
    while (high < 0x1000000000000000) {
        result->exponent--;
        high <<= 1;
        if (low & 0x8000000000000000) {
            high |= 1;
        }
        low <<= 1;
    }
    result->fraction = high;
    result->kind = 3;
    return result;
}

u64 dpmul(u64 arg0, u64 arg1)
{
    Number left;
    Number right;
    Number result;

    func_00121570(&arg0, &left);
    func_00121570(&arg1, &right);
    return func_00121498(multiply(&left, &right, &result));
}
