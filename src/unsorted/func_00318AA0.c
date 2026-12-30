#include "m2c_prelude.h"
#include "task_callback.h"
void func_00317C80(void *);
void func_00317FD0(void *);
void func_00318450(void *);
void collect_render_node_graph(s32, s32);
void set_resource_translation_context(s32, s32);
extern s32 D_00427EB8;
extern f32 D_0042803C;
extern s32 D_004282F8, D_004282FC, D_00428300;
extern u8 *D_00428574;
extern void func_003185F0(void);
extern void func_003186C0(void);
extern void func_00317F40();
void func_00318AA0(u8 *arg0)
{
    u8 *p;
    u8 *q;
    s32 context;
    f32 time;
    p = *((u8 **)(arg0 + 0x30));
    func_00317C80(p);
    time = *((f32 *)(p + 0x1c)) - D_0042803C;
    *((f32 *)(p + 0x1c)) = time;
    if (time > 0.0f) {
        return;
    }
    func_00318450(p);
    func_00317F40(p);
    func_00317FD0(p);
    *((s16 *)(p + 4)) = 2;
    switch (*((s16 *)(p + 2))) {
    case 1:
        *((s16 *)(p + 2)) = -1;
        *((s16 *)p) = 5;
        q = *((u8 **)(arg0 + 0x30));
        *((s16 *)q) = 5;
        *((s16 *)(q + 2)) = 1;
        *((s16 *)(q + 4)) = 3;
        context = *((s32 *)(D_00428574 + 0xc));
        D_004282F8 = context;
        D_00428300 = 0x4000;
        D_004282FC = 0;
        set_resource_translation_context(context, 0x4000);
        D_00427EB8 = 0;
        if (((void *)(*((s32 *)(q + 0x68)))) != 0) {
            collect_render_node_graph(*((s32 *)(q + 0x68)), 1);
            *((s32 *)(q + 0x68)) = 0;
        }
        set_task_callback(arg0, func_003185F0);
        break;

    case 0:
        *((s16 *)(p + 2)) = -1;
        *((s16 *)p) = 5;
        if (((void *)(*((s32 *)(p + 0x68)))) != 0) {
            collect_render_node_graph(*((s32 *)(p + 0x68)), 1);
            *((s32 *)(p + 0x68)) = 0;
        }
        set_task_callback(arg0, func_003185F0);
        break;

    default:
        *((s16 *)p) = 4;
        set_task_callback(arg0, func_003186C0);
        break;
    }
}
