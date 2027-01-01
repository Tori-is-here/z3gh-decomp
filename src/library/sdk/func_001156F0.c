#include "common.h"

typedef struct Timer {
    u8 pad_00[8];
    volatile s32 users;
    u8 pad_0C[4];
    volatile s32 count;
} Timer;

extern Timer D_003A46C8;

s32 func_001156F0(s32 *free_count, s32 *used)
{
    if (D_003A46C8.users < 0)
        return 0x80008001;
    if (free_count != 0)
        *free_count = D_003A46C8.count;
    if (used != 0)
        *used = 0x80 - D_003A46C8.count;
    return 0;
}
