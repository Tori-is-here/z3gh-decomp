#include "m2c_prelude.h"

M2C_UNK func_001F3620();
M2C_UNK func_00294360();
M2C_UNK func_002EE750();
M2C_UNK func_002F04F0();
s64 func_002FF810(s32);
M2C_UNK func_002FF820();
M2C_UNK begin_fade_increment_and_set_ready();

typedef struct {
  u8 head[0x30];
  s8 *state;
} Owner;

void func_002EF3E0(Owner *arg0)
{
    s8 *new_var = arg0->state;
    func_002EE750(new_var);
    if (((s16)func_002FF810(*((s32 *)(new_var + 0xC)))) != 4) {
        return;
    }
    func_002FF820(*((s32 *)(new_var + 0xC)));
    *((s32 *)(new_var + 0xC)) = 0;
    if (*((u16 *)(arg0->state + 0xE4)) & 0x80) {
        func_00294360();
    }
    func_002F04F0(arg0);
    func_001F3620(0x19, 0);
    begin_fade_increment_and_set_ready(0xA, 0);
}
