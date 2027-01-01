#include "common.h"

typedef struct Object {
    u8 pad_00[0x4];
    void *unknown_04;
} Object;

typedef struct Object2 {
    u8 pad_00[0xE8];
    s32 unknown_E8;
} Object2;

void adxt_stop(void *);
void func_001592F0(void);
void func_0016C710(s32);
void func_0016C580(s32);
void func_00159308(void);

void func_0016CF70(Object *arg0)
{
    s32 temp_s0;
    Object2 *temp_s1;

    temp_s1 = (*(void **)((u8 *)arg0->unknown_04 + 4));
    temp_s0 = temp_s1->unknown_E8;
    if (temp_s0 == 0) {
        return;
    }
    adxt_stop(arg0);
    func_001592F0();
    func_0016C710(temp_s0);
    temp_s1->unknown_E8 = 0;
    func_0016C580(0);
    func_00159308();
}
