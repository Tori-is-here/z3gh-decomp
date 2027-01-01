#include "common.h"

typedef struct Object {
    u8 pad_00[4];
    void *decoder;
    u8 pad_08[4];
    void *output;
    u8 pad_10[0x32];
    s16 first;
    s16 second;
} Object;

s32 func_0015B248(void *);
s32 func_0015B3F0(void *, s32);
void func_00159E28(void *, s32, s32);

void func_00161A60(Object *arg0)
{
    s32 pans[2];
    s32 i;
    s32 channels = func_0015B248(arg0->decoder);

    for (i = 0; i < 2; i++)
        pans[i] = func_0015B3F0(arg0->decoder, i);
    if (channels == 1) {
        if (arg0->first == -128 && pans[0] == -128)
            func_00159E28(arg0->output, 0, 0);
        else if (arg0->first != -128 && pans[0] == -128)
            func_00159E28(arg0->output, 0, arg0->first);
        else if (arg0->first == -128 && pans[0] != -128)
            func_00159E28(arg0->output, 0, pans[0]);
        else
            func_00159E28(arg0->output, 0, arg0->first + pans[0]);
    } else {
        if (arg0->first == -128 && pans[0] == -128)
            func_00159E28(arg0->output, 0, -15);
        else if (arg0->first != -128 && pans[0] == -128)
            func_00159E28(arg0->output, 0, arg0->first);
        else if (arg0->first == -128 && pans[0] != -128)
            func_00159E28(arg0->output, 0, pans[0]);
        else
            func_00159E28(arg0->output, 0, arg0->first + pans[0]);
        if (arg0->second == -128 && pans[1] == -128)
            func_00159E28(arg0->output, 1, 15);
        else if (arg0->second != -128 && pans[1] == -128)
            func_00159E28(arg0->output, 1, arg0->second);
        else if (arg0->second == -128 && pans[1] != -128)
            func_00159E28(arg0->output, 1, pans[1]);
        else
            func_00159E28(arg0->output, 1, arg0->second + pans[1]);
    }
}
