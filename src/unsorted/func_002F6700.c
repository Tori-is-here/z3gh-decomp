#include "m2c_prelude.h"
#include "task_callback.h"
s16 func_00282B20(void *);
M2C_UNK func_00282B30();
M2C_UNK func_002F5FD0();
M2C_UNK func_002F60E0();
extern M2C_UNK func_002F6480[];
extern s32 *D_0040E980[];
extern f32 D_0042803C;
void func_002F6700(u8 *arg0)
{
    struct {
        s8 first;
        s8 bytes[7];
        s32 value;
    } data;
    u8 *p;
    long kind;
    s8 *bytes;
    u32 index;
    s32 base;
    s32 value;
    s32 result;
    char new_var3;
    f32 timer;
    p = *((u8 **)(arg0 + 0x30));
    func_002F60E0(p);
    timer = *((f32 *)(p + 0x54)) - D_0042803C;
    *((f32 *)(p + 0x54)) = timer;
    if (timer > 0.0f) {
        return;
    }
    func_00282B30(*((s32 *)(p + 8)), &data);
    kind = func_00282B20(*((void **)(p + 8)));
    bytes = data.bytes;
    *(p + 0x5F) = data.first;
    *(p + 0x58) = bytes[0];
    *(p + 0x59) = bytes[1];
    *(p + 0x5A) = bytes[2];
    *(p + 0x5B) = bytes[3];
    *(p + 0x5C) = bytes[4];
    *(p + 0x5D) = bytes[5];
    *(p + 0x5E) = bytes[6];
    *((s32 *)(p + 0x60)) = data.value;
    base = *((s32 *)(p + 0x60));
    index = *(p + 0x5F);
    new_var3 = kind;
    if (new_var3 == 0x26) {
        result = 0;
    } else {
        value = D_0040E980[new_var3][(u8)index];
        result = (value == 0) ? (0) : (value - base);
    }
    *((s32 *)(p + 0x64)) = result;
    func_002F5FD0(p);
    *((void **)(arg0 + 0x1C)) = (func_002F6480 == 0) ? (0) : (func_002F6480);
}
