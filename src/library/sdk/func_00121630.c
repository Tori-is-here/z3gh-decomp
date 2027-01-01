#include "common.h"

typedef struct Number {
    u32 kind;
    s32 is_negative;
    s32 exponent;
    u64 fraction;
} Number;

extern const Number D_00416090;

static inline s32 is_nan(const Number *number) { return number->kind == 0 || number->kind == 1; }
static inline s32 is_infinite(const Number *number) { return number->kind == 4; }
static inline s32 is_zero(const Number *number) { return number->kind == 2; }

Number *func_00121630(Number *arg0, Number *arg1, Number *arg2)
{
    s32 first_exponent;
    s32 second_exponent;
    u64 first;
    u64 second;
    s64 difference;
    s32 distance;

    if (is_nan(arg0))
        return arg0;
    if (is_nan(arg1))
        return arg1;
    if (is_infinite(arg0)) {
        if (is_infinite(arg1) && arg0->is_negative != arg1->is_negative)
            return (Number *)&D_00416090;
        return arg0;
    }
    if (is_infinite(arg1))
        return arg1;
    if (is_zero(arg1)) {
        if (is_zero(arg0)) {
            *arg2 = *arg0;
            arg2->is_negative = arg0->is_negative & arg1->is_negative;
            return arg2;
        }
        return arg0;
    }
    if (is_zero(arg0))
        return arg1;
    first_exponent = arg0->exponent;
    second_exponent = arg1->exponent;
    first = arg0->fraction;
    second = arg1->fraction;
    distance = first_exponent - second_exponent;
    if (distance < 0)
        distance = -distance;
    if (distance < 64) {
        while (first_exponent > second_exponent) {
            second_exponent++;
            second = (second & 1) | (second >> 1);
        }
        while (second_exponent > first_exponent) {
            first_exponent++;
            first = (first & 1) | (first >> 1);
        }
    } else if (first_exponent > second_exponent) {
        second_exponent = first_exponent;
        second = 0;
    } else {
        first_exponent = second_exponent;
        first = 0;
    }
    if (arg0->is_negative != arg1->is_negative) {
        if (arg0->is_negative)
            difference = second - first;
        else
            difference = first - second;
        if (difference >= 0) {
            arg2->is_negative = 0;
            arg2->exponent = first_exponent;
            arg2->fraction = difference;
        } else {
            arg2->is_negative = 1;
            arg2->exponent = first_exponent;
            arg2->fraction = -difference;
        }
        while (arg2->fraction - 1 < (1ULL << 60) - 1) {
            arg2->fraction <<= 1;
            arg2->exponent--;
        }
    } else {
        arg2->is_negative = arg0->is_negative;
        arg2->exponent = first_exponent;
        arg2->fraction = first + second;
    }
    arg2->kind = 3;
    if (arg2->fraction >= 1ULL << 61) {
        arg2->fraction = (arg2->fraction & 1) | (arg2->fraction >> 1);
        arg2->exponent++;
    }
    return arg2;
}
