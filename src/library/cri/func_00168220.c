#include "common.h"

void func_00128160(s32, s8 *);
void func_00167800(s32);
s32 strcmp_00128290(s32, s8 *);
void strcpy_001283D8(s32, s32 *);
s32 strlen_001284F0(s32);
extern s32 D_003C9F60;
extern s8 D_0041AC90;
extern s8 D_0041AC98;

void func_00168220(s8 *arg0, s32 arg1)
{
    s8 temp_v1;

    strcpy_001283D8(arg1, &D_003C9F60);
    temp_v1 = *arg0;
    if ((temp_v1 != 0x2F) && (temp_v1 != 0x5C)) {
        func_00128160(arg1, &D_0041AC90);
    }
    func_00128160(arg1, arg0);
    if (strcmp_00128290((arg1 + strlen_001284F0(arg1)) - 2, &D_0041AC98) != 0) {
        func_00128160(arg1, &D_0041AC98);
    }
    func_00167800(arg1);
}
