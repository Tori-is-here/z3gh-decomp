#include "m2c_prelude.h"
#include "task_callback.h"

void func_0026D430(void);
void func_0026D5A0(void);
void func_0027B690();
u32 advance_pseudorandom_state(s32);
s32 query_render_animation_mask(s32, f32);
extern f32 D_0042803C;
extern u8 *D_0042838C;
extern void func_0026DFF0(void);

void func_0026F1F0(void *arg0)
{
    s32 *s;
    func_0026D430();
    func_0026D5A0();
    s = (s32 *)(D_0042838C + 0x120);
    if (query_render_animation_mask((*((s32 **)(*((u8 **)(D_0042838C + 0x24)) + 0x1C)))[*s],
                                    *((s32 *)(D_0042838C + 0x128)) * D_0042803C) == 0xFF) {
        D_0042838C[0x5D] = advance_pseudorandom_state(0x20) % 3U == 0;
        s[0] = (D_0042838C[0x5D] & 1) ? (0x10) : (0x14);
        s[2] = 0;
        s[4] = 1;
        s[5] = 1000;
        func_0027B690();
        set_task_callback(arg0, func_0026DFF0);
    }
}
