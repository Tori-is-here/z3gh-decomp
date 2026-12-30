#include "m2c_prelude.h"

s32 func_0021E7B0(s32);
void func_0021EC70(s32);
void collect_and_render_records_for_node(s32);
extern void *D_00428160;

void func_002D52F0(void *arg0)
{
    s32 *p;
    s32 i;
    if (*(((s8 *)D_00428160) + 0x89b5) == 1 || func_0021E7B0(0x80000000) == 0)
        return;
    if (func_0021E7B0(1) == 0)
        return;
    p = (s32 *)(((u8 *)arg0) + 0x30);
    func_0021EC70(*((s32 *)(((u8 *)(*p)) + 0xC)));
    for (i = 0; i < 3; i++) {
        if (((void *)p[i + 1]) != 0)
            collect_and_render_records_for_node(p[i + 1]);
    }

    if (((void *)p[4]) != 0)
        collect_and_render_records_for_node(p[4]);
    if (((void *)p[5]) != 0)
        collect_and_render_records_for_node(p[5]);
}
