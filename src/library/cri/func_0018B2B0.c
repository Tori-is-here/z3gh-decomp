#include "common.h"

typedef struct Object {
    u8 pad_00[0x40];
    void *unknown_40;
} Object;

s32 func_0018B410(void);
s32 func_0018B430(void *);
void func_0018AF38(void *);
s32 func_00192138(void *, s32, s32, s32, s32);

void func_0018B2B0(Object *arg0)
{
    s32 temp_s0_2;
    void **temp_s1;
    void *temp_s0;
    void *temp_s2;
    void *temp_s3;

    temp_s0 = (u8 *)arg0 + 0x294;
    temp_s3 = arg0->unknown_40;
    func_0018B410();
    temp_s2 = (*(void **)((u8 *)temp_s0 + 0x14));
    temp_s1 = (*(void ***)((u8 *)temp_s0 + 0xC));
    temp_s0_2 = (*(s32 *)((u8 *)temp_s0 + 0x10));
    if (func_0018B430(temp_s0) != 1) {
        return;
    }
    if (temp_s2 != 0) {
        func_0018AF38(temp_s2);
    }
    (*(s32(**)(void **))((u8 *)*temp_s1 + 0x14))(temp_s1);
    func_00192138(temp_s3, temp_s0_2 + 0xC0, temp_s1, 0, 0);
}
