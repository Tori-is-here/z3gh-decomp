#include "common.h"

typedef struct Object {
    u8 pad_000[0xC];
    s32 kind;
    u8 pad_010[0x70];
    u32 first;
    u32 second;
    u8 pad_088[0x23C];
    u32 unknown_2C4;
    u32 unknown_2C8;
    u8 pad_2CC[0xC];
    double unknown_2D8;
    double unknown_2E0;
} Object;

extern const double D_0041C7B0[];

void func_00177560(Object *arg0)
{
    if (arg0->kind == 1) {
        arg0->unknown_2D8 = (double)arg0->unknown_2C4 / (double)arg0->unknown_2C8;
        arg0->unknown_2E0 = 1.0;
    } else {
        double rate = D_0041C7B0[arg0->kind];
        arg0->unknown_2D8 = rate;
        if (arg0->first != 0 && arg0->second != 0) {
            arg0->unknown_2E0 = rate * (double)arg0->first / (double)arg0->second;
        } else {
            arg0->unknown_2E0 = arg0->unknown_2D8 * (double)arg0->unknown_2C4 / (double)arg0->unknown_2C8;
        }
    }
}
