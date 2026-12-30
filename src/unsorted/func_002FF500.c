#include "m2c_prelude.h"
extern void func_002FF0A0(u8 *);
extern void func_002FF220(u8 *);
extern void set_resource_translation_context(s32,s32);
extern void collect_render_node_graph(s32,s32);
extern s32 acquire_render_record_node(s32,f32);
extern s32 D_00427EB8,D_004282F8,D_004282FC,D_00428300;
extern u8 *D_0042854C;
extern f32 D_0042803C;
void func_002FF500(u8 *task)
{
    u8 *node = *((u8 **)(task + 0x30));
    func_002FF0A0(node);
    *((f32 *)(node + 0x14)) -= D_0042803C;
    if (!(*((f32 *)(node + 0x14)) <= 0.0f))
        return;
    {
        u8 *state;
        s32 context;
        u32 offset;
        u32 base;
        void (*callback)(u8 *);
        *((s16 *)(node + 0xE)) = 2;
        state = D_0042854C;
        switch (*((s16 *)(node + 0xC))) {
        case 0:

        case 4:

        case 6:
            context = *((s32 *)(state + 0x10));
            D_004282F8 = context;
            D_00428300 = 0x5000;
            D_004282FC = 0;
            set_resource_translation_context(context, 0x5000);
            D_00427EB8 = 0;
            if (*((s32 *)(node + 8)) != 0)
                collect_render_node_graph(*((s32 *)(node + 8)), 1);
            base = *((u32 *)(*((u8 **)(state + 0xC)) + 0x1C));
            offset = (*((s16 *)(node + 0x10)) + 64) * 4u;
            *((s32 *)(node + 8)) = acquire_render_record_node(*((s32 *)(base + offset)), 0.0f);
        }

        callback = &func_002FF220;
        if (callback == 0)
            callback = 0;
        else
            callback = &func_002FF220;
        *((void (**)(u8 *))(task + 0x1C)) = callback;
    }
}
