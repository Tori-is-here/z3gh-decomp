#include "common.h"

s32 func_00168108(void);
s32 func_00168118(void);
s32 func_00168138(void);
s32 func_00168140(void);

s32 func_00168158(void *arg0, s32 arg1)
{
    s32 result = 0;

    if (arg0 == NULL)
        return 0;
    switch (arg1) {
    case 200:
        result = func_00168108();
        break;
    case 201:
        result = func_00168118();
        break;
    case 202:
    case 204:
        result = func_00168138();
        break;
    case 203:
    case 205:
        result = func_00168140();
        break;
    case 299:
        result = 1;
        break;
    }
    return result;
}
