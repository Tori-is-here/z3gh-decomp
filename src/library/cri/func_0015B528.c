#include "common.h"

extern s32 (*D_003C4874)(s32, s32);
extern s32 D_003C4878;

s32 func_0015B528(s32 arg0)
{
    if (D_003C4874 != NULL) {
        D_003C4874(D_003C4878, arg0);
    }
    return 0;
}
