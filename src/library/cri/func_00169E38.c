#include "common.h"

s32 func_00169D98(void);
s32 func_00169DB8(void);
s32 func_00169DE8(void);
s32 func_00169E08(void);

s32 func_00169E38(void *arg0, s32 arg1)
{
    s32 result = 0;

    if (arg0 == NULL)
        return 0;
    switch (arg1) {
    case 200:
        result = func_00169D98();
        break;
    case 201:
        result = func_00169DB8();
        break;
    case 202:
    case 204:
        result = func_00169DE8();
        break;
    case 203:
    case 205:
        result = func_00169E08();
        break;
    case 299:
        result = 1;
        break;
    }
    return result;
}
