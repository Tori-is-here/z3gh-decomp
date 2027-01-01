#include "common.h"

void func_001713F0(void);
void func_001652B0(void);
void func_00171468(void);

extern volatile s32 D_003C7D98;
extern volatile s32 D_003C7DF8;

s32 *func_001652E0(void)
{
    s32 *var_s1;

    var_s1 = 0;
    func_001713F0();
    if ((*(s8 *)((u8 *)&D_003C7D98)) == 0) {
        func_001652B0();
        (*(s8 *)((u8 *)&D_003C7D98)) = 1;
        (*(s8 *)((u8 *)&D_003C7D98 + 3)) = -1;
        (*(s8 *)((u8 *)&D_003C7D98 + 2)) = 0;
        D_003C7DF8 += 1;
        (*(s32 *)((u8 *)&D_003C7D98 + 4)) = 0;
        var_s1 = &D_003C7D98;
    }
    func_00171468();
    return var_s1;
}
