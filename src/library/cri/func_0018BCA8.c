#include "common.h"

typedef struct Object {
    u8 pad_00[0x8];
    s32 unknown_08;
} Object;

void func_0018B8D8(Object *);
void func_0018BC18(Object *);
void func_0018BD20(Object *);
void func_00187C40(Object *);

s32 func_0018BCA8(Object *arg0)
{
    switch (arg0->unknown_08) {
    case 0:
        break;
    case 1:
        func_0018B8D8(arg0);
        break;
    case 2:
        func_0018BC18(arg0);
        break;
    case 3:
    case 4:
        break;
    }
    func_0018BD20(arg0);
    func_00187C40(arg0);
    return 0;
}
