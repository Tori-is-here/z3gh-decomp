#include "m2c_prelude.h"

typedef struct SelectionDecode SelectionDecode;
s32 func_003007E0(SelectionDecode *, s32 (*)[8]);
M2C_UNK func_003016F0();
M2C_UNK func_00301A30();

extern s32 func_00300710();
s32 func_00301E00(SelectionDecode *arg0)
{
    s32 sp20[8];
    if (func_00300710(arg0) == 0) {
        return 0;
    }
    func_00301A30(&sp20, arg0);
    func_003016F0(&sp20);
    return func_003007E0(arg0, &sp20);
}
