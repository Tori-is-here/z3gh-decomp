#include "common.h"

typedef struct Status {
    s32 status;
    s32 words[11];
} Status;

extern s32 D_003BC4FC;
extern volatile s32 D_003BC548;

s32 ReferThreadStatus(s32, Status *);
s32 WakeupThread(s32);

void func_00159510(void)
{
    Status status;

    if (D_003BC4FC == 1) {
        ReferThreadStatus(D_003BC548, &status);
        if (status.status == 4 || status.status == 12) {
            if (WakeupThread(D_003BC548) == D_003BC548)
                D_003BC4FC = 0;
        }
    }
}
