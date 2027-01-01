#include "common.h"

typedef struct Object {
    u8 pad_00[0x4];
    s32 unknown_04;
    s32 unknown_08;
    u8 pad_0C[0x34];
    u8 *unknown_40;
    u8 pad_44[0x28];
    s32 unknown_6C;
} Object;

void func_0018C378(u8 *, s32);
void func_0018C388(u8 *, s32);
s32 func_0019AEC0(u8 *);
s32 func_0019AE30(void *);

void func_0018BCA8(u8 *);
extern u8 *D_003DE8B8;

s32 func_0018C238(Object *arg0)
{
    s32 temp_s1;
    u8 *temp_s2;

    temp_s2 = arg0->unknown_40;
    func_0018C378(arg0, 1);
    temp_s1 = arg0->unknown_04;
    if (temp_s1 != 1) {
        func_0018C378(arg0, 0);
        return 0;
    }
    D_003DE8B8 = arg0;
    func_0018C388(arg0, 1);
    func_0019AEC0(temp_s2);
    func_0018C388(arg0, 0);
    if (arg0->unknown_08 == 0) {
        arg0->unknown_6C = 0;
    } else {
        arg0->unknown_6C = temp_s1;
        func_0018BCA8(arg0);
    }
    func_0018C378(arg0, 0);
    return func_0019AE30(temp_s2) != 1;
}
