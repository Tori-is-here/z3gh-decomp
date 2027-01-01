#include "common.h"

u8 *func_00190938(u8 *, s32, s32);
void func_00190690(u8 *, s32, s32 *);

s32 func_001905A8(u8 *arg0, s32 arg1, s32 *arg2)
{
    u8 *first;
    u8 *second;
    u8 *third;
    s32 length;
    s32 size;
    s32 left;

    *arg2 = 0;
    first = func_00190938(arg0, arg1, 0x10000);
    length = first - arg0;
    left = arg1 - length;
    if (first == NULL)
        return 0;
    second = func_00190938(first + 1, left - 1, 0x10000);
    if (second == NULL)
        return 0;
    third = func_00190938(second + 1, arg1 - (second - arg0) - 1, 0x10000);
    if (third == NULL)
        return 0;
    size = second - first;
    if (size != third - second)
        return -1;
    if (length % size != 0)
        return -1;
    func_00190690(first, left, arg2);
    return size;
}
