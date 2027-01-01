#include "common.h"

char *strncpy_00128990(char *, const char *, u32);

void func_001A5B08(char *arg0, s32 *arg1)
{
    const char *first[2] = {"A", "D"};
    const char *second[2] = {"N", "C"};
    const char *third[2] = {"P", "I"};

    strncpy_00128990(arg0 + 2, first[arg1[0]], 1);
    strncpy_00128990(arg0 + 3, second[arg1[1]], 1);
    strncpy_00128990(arg0 + 4, third[arg1[2]], 1);
}
