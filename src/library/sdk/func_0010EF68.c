#include "common.h"

typedef struct SemaParam {
    s32 count;
    s32 max_count;
    s32 init_count;
    s32 wait_threads;
    s32 attribute;
    const char *option;
} SemaParam;

extern s32 D_003A30C4;
extern const char D_00414CE8[];

s32 CreateSema(SemaParam *);

void func_0010EF68(void)
{
    SemaParam param;

    if (D_003A30C4 == -1) {
        param.init_count = 1;
        param.max_count = 1;
        param.option = D_00414CE8;
        D_003A30C4 = CreateSema(&param);
    }
}
