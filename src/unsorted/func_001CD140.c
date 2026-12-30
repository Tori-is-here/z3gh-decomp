#include "m2c_prelude.h"

void func_0021ADE0(s32, s32, s32, s32, f32, f32);
extern s32 g_render_data_base;

s32 func_001CD140(void **arg0, void *arg1)
{
    void *data = *arg0;
    void *params = *(void **)((s8 *)arg1 + 0x2C);
    func_0021ADE0(g_render_data_base + (*(s32 *)((s8 *)params + 8) << 5) + 0x5C4,
        *(s32 *)((s8 *)data + 0x10),
        *(s32 *)((s8 *)data + 0x14),
        *(s32 *)((s8 *)data + 0x18),
        *(f32 *)((s8 *)params + 4),
        (f32)*(s32 *)params);
    return 1;
}
