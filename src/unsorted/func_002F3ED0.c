#include "m2c_prelude.h"

void set_render_record_value(s32, s32, float);
extern s32 D_0057E80C[];
extern s32 D_0057E858[];

void func_002F3ED0(s32 arg0)
{
    *D_0057E80C = arg0;
    if (arg0 == 0 && *D_0057E858 != 0) {
        set_render_record_value(*D_0057E858, 1, 0.0f);
    }
}
