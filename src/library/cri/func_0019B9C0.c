#include "common.h"

typedef struct Object {
    u8 pad_00[0x1C78];
    s32 unknown_1C78;
} Object;

s32 func_0019E0E8(s32, s32);

s32 func_0019B9C0(Object *arg0)
{
    s32 temp_v0;
    s32 var_v0;
    void **temp_a0;
    void *temp_s0;

    temp_s0 = (u8 *)arg0 + (arg0->unknown_1C78 * 0x74) + 0x1290;
    temp_a0 = (*(void ***)((u8 *)temp_s0 + 4));
    temp_v0 = (*(s32(**)(void **, s32))((u8 *)*temp_a0 + 0x24))(temp_a0, 1);
    if (temp_v0 < (((*(s32 *)((u8 *)temp_s0 + 0xC)) * 0x50) / 100)) {
        var_v0 = 0;
        if (temp_v0 < func_0019E0E8(arg0, 0x46)) {
            return var_v0;
        }
    }
    var_v0 = 1;
    return var_v0;
}
