#include "common.h"

s32 func_0018B430(void *);
s32 func_0018B410(void);
void func_0018B7D8(void);
void func_0018AF38(void *);
void func_0018AE98(s32);
void func_0018AD78(void);

void func_0018B360(void *arg0)
{
    void **temp_s2;
    void *temp_s0;

    if (func_0018B430(arg0) == 1) {
        func_0018B410();
        temp_s0 = (*(void **)((u8 *)arg0 + 0x14));
        temp_s2 = (*(void ***)((u8 *)arg0 + 0xC));
        if (temp_s0 != 0) {
            func_0018B7D8();
            func_0018AF38(temp_s0);
            *(s32 *)arg0 = 0;
            func_0018AE98(temp_s0);
            (*(s32(**)(void **))((u8 *)*temp_s2 + 0xC))(temp_s2);
            (*(void **)((u8 *)arg0 + 0x14)) = 0;
            func_0018AD78();
        }
    }
}
