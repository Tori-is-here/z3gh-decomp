#include "common.h"

typedef struct Object {
    u8 pad_00[0x64];
    s32 unknown_64;
} Object;

void func_0018C3E8(Object *, s32);
void run_adxps2_worker_iteration(void);

void func_0018B870(Object *arg0)
{
    s32 i;

    for (i = 0; i < 10; i++) {
        func_0018C3E8(arg0, 1);
        run_adxps2_worker_iteration();
        func_0018C3E8(arg0, 0);
        if (arg0->unknown_64 == 0)
            break;
    }
}
