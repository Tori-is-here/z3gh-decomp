#include "m2c_prelude.h"

s32 func_00244F20(s32 a, s32 b);
void func_00246070(s32 a);
void func_00247950(s32 a);
s32 create_ordered_resource_record_for_descriptor(s32 a, s32 b, s32 c);
void set_record_word_0x38_to_minus_one(s32 a);
extern u8 *D_00427A54;

void func_002458E0(s32 arg0)
{
    s32 *p = (s32 *)(D_00427A54 + (arg0 << 7));
    s32 a;
    s32 b;
    s32 c;
    a = func_00244F20(arg0, 0);
    b = func_00244F20(arg0, 1);
    c = func_00244F20(arg0, 2);
    if (((void *)p[16]) != 0)
        set_record_word_0x38_to_minus_one(p[16]);
    if (((void *)p[17]) != 0)
        set_record_word_0x38_to_minus_one(p[17]);
    if (p[18] != 0)
        set_record_word_0x38_to_minus_one(p[18]);
    func_00247950(arg0);
    func_00246070(arg0);
    p[16] = create_ordered_resource_record_for_descriptor(a, 0x400008, 0);
    p[17] = create_ordered_resource_record_for_descriptor(b, 0x400008, 0);
    p[18] = create_ordered_resource_record_for_descriptor(c, 0x400008, 0);
}
