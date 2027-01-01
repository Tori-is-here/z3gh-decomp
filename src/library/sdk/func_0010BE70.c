/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libkernl_0010BE70.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef int (*PutFn_BE70)(void *, int *, int);
int func_00121058(double);
int ftoi(long);
int func_0010CE08(PutFn_BE70, void *, int *, const char *, ...);
extern char D_00414A60[];
extern char D_00414A68[];
extern char D_00414A70[];
int func_0010BE70(PutFn_BE70 put, void *arg, int *w, double value)
{
    int exponent = 0;
    int total = 0;
    int digits;

    if (*w == 0)
        return 0;
    if (value < 0.0) {
        value = 0.0 - value;
        total = 1;
        put(arg, w, '-');
        (*w)--;
    }
    if (value < 0.1) {
        while (value < 0.1) {
            value *= 10.0;
            exponent--;
        }
    } else if (value >= 1.0) {
        while (value >= 1.0) {
            value /= 10.0;
            exponent++;
        }
    }
    digits = ftoi(func_00121058(value * 1000000.0));
    total += func_0010CE08(put, arg, w, D_00414A60, digits);
    if (exponent >= 0) {
        total += func_0010CE08(put, arg, w, D_00414A68, exponent);
    } else {
        total += func_0010CE08(put, arg, w, D_00414A70, exponent);
    }
    return total;
}
