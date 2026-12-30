#include "m2c_prelude.h"
#include "task_callback.h"

M2C_UNK func_00119B48();
M2C_UNK func_001F2510();
M2C_UNK func_001F2650();
void func_001F2B90(u8 *, u8 *);
M2C_UNK func_001F3580();
M2C_UNK func_001F3590();
s32 func_002943F0(s32, s32, s32, s32, s32, s32, s32, void *, s32);
extern u8 D_0046A630[];
s32 allocate_pool_block();
M2C_UNK release_pool_block();
extern M2C_UNK D_00426D10[];
extern M2C_UNK D_004283E0;
extern M2C_UNK D_0046A5B0[];
extern void func_002ED260();
extern void func_002ED320();

void func_002ECFA0(u8 *arg0)
{
    unsigned int new_var4;
    M2C_UNK *new_var2;
    s8 *new_var;
    u8 *temp_s0;
    temp_s0 = arg0 + 0x30;
    new_var = temp_s0;
    *((s32 *)(new_var + 0x28)) = allocate_pool_block(0xD6C0, new_var4 = 0, new_var2 = D_00426D10, 0x1f8);
    *((u16 *)(new_var + 0x24)) = 1;
    func_001F2B90((u8 *)(*((s32 *)(new_var + 0x28))), D_0046A5B0);
    func_00119B48(&D_004283E0);
    func_001F2650(*((s32 *)(new_var + 0x28)), &D_004283E0);
    func_001F2510(*((s32 *)(new_var + 0x28)));
    func_001F3580();
    if (func_002943F0(2, *((s32 *)(new_var + 0xC)), 0, *((s32 *)(new_var + 0x28)), *((s32 *)(new_var + 0x10)),
                     *((s32 *)(new_var + 0x14)), 0, D_0046A630, 0x1F) != 0) {
        set_task_callback(arg0, func_002ED260);
        *((s32 *)(new_var + 0x18)) = 2;
    } else {
        release_pool_block(*((s32 *)(new_var + 0x28)));
        *((s32 *)(new_var + 0x28)) = 0;
        *((s32 *)(new_var + 0x18)) = 3;
        func_001F3590();
        *((s32 *)(new_var + 0x2C)) = 0;
        set_task_callback(arg0, func_002ED320);
    }
}
