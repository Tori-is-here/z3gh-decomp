#include "m2c_prelude.h"
#include "task_callback.h"

M2C_UNK func_00265430();
extern M2C_UNK func_00267280[];
extern M2C_UNK (*D_0040B9A0[])(f32);
extern s32 D_004285B4;
extern s32 D_00428348;
extern f32 D_0042834C;
extern f32 D_00428350;
extern s32 D_00428354;
extern M2C_UNK (*D_00428358)();
extern M2C_UNK (*D_0042835C)(f32);

void fade_decrement_tick(u8 *arg0)
{
    f32 temp_f1;
    f32 new_var;
    temp_f1 = D_0042834C - (new_var = D_00428350);
    D_0042834C = temp_f1;
    if (temp_f1 <= 0.0f) {
        D_0042834C = temp_f1;
        D_0042834C = 0.0f;
        D_0042834C = (D_0042834C = 0.0f);
        set_task_callback(arg0, func_00267280);
        if (D_00428358 != 0) {
            D_00428358();
        }
        D_00428358 = 0;
    }
    if (D_00428348 == 0) {
        if (D_0042835C != 0) {
            D_0042835C(D_0042834C);
        }
    } else {
        D_0040B9A0[D_00428348](D_0042834C);
    }
    if (D_0042834C == 1.0f) {
        if (D_004285B4 != 0) {
            D_00428354 += 1;
            if (D_00428354 >= 0x14) {
                func_00265430(D_00428354 - 0x14);
            }
        } else {
            D_00428354 = 0;
            D_00428354 = 0;
        }
    } else {
        D_00428354 = 0;
    }
}
