#include "common.h"

typedef struct Status {
    s32 state;
    s32 rest[11];
} Status;

s32 ReferThreadStatus(s32, Status *);
s32 func_0010A1F0(s32);

s32 func_001585F0(s32 arg0)
{
    s32 result = 0;
    Status status;

    if (arg0 != 0) {
        ReferThreadStatus(arg0, &status);
        if (status.state == 8 || status.state == 0xC)
            result = func_0010A1F0(arg0);
    }
    return result;
}
