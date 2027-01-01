#include "common.h"

void *func_00188E28(void *);
void func_001A4620(void *, s32 *, s32 *, s32 *);

void func_00189E68(void *arg0, s32 *arg1, s32 *arg2, s32 *arg3)
{
    s32 first;
    s32 second;
    s32 third;
    s32 flag;
    s32 one;
    s32 two;

    func_001A4620(func_00188E28(arg0), &first, &second, &third);
    flag = third;
    one = first;
    two = second;
    if (flag != 1)
        flag = 0;
    do {
        *arg1 = one;
    } while (0);
    *arg3 = flag;
    *arg2 = two;
}
