#include "m2c_prelude.h"
#include "task_callback.h"
M2C_UNK func_00134600();
void func_002828A0(s32);
s32 func_002830C0();
u8 *func_00283360(u8, u8, u8, s8, u8, u8, u8, u8);
M2C_UNK func_002C89D0();
M2C_UNK func_002C9360();
s32 func_0031C630();
void advance_render_animation_node(s32, f32);
M2C_UNK collect_render_node_graph();
M2C_UNK collect_render_queue_records();
M2C_UNK flush_render_queue_records();
M2C_UNK set_resource_translation_context();
extern s32 D_00427EB8;
extern f32 D_0042803C;
extern s32 D_004282F8, D_004282FC, D_00428300;
extern void func_002CA860(u8 *);
typedef struct { s32 head[3]; s32 nodes[12]; } NodeOwner;
void func_002CA950(u8 *arg0)
{
    u8 *p;
    s32 node;
    s32 i;
    s32 resource;
    s32 **cursor;
    f32 timer;
    u8 choice;
    u8 flags;
    p = *((u8 **)(arg0 + 0x30));
    resource = *((s32 *)(p + 4));
    D_004282F8 = resource;
    D_00428300 = 0x2000;
    D_004282FC = 0;
    set_resource_translation_context(resource, 0x2000);
    D_00427EB8 = 0;
    resource = *((s32 *)(p + 4));
    D_004282F8 = resource;
    D_00428300 = 0x2000;
    D_004282FC = 0;
    set_resource_translation_context(resource, 0x2000);
    D_00427EB8 = 0;
    node = *((s32 *)(p + 8));
    if (node) {
        advance_render_animation_node(node, 1.0f);
        collect_render_queue_records(node);
    }
    func_002C89D0(p);
    flush_render_queue_records();
    func_00134600(0, 0);
    timer = *((f32 *)(p + 0xD8));
    if (!(timer <= 0.0f)) {
        *((f32 *)(p + 0xD8)) = timer - D_0042803C;
        return;
    }
    if (!p[0xC6]) {
        if (!func_002830C0()) {
            return;
        }
        if (func_0031C630() != 1) {
            return;
        }
        p[0xC6] = 1;
    }
    {
        s32 *table[13] = {(s32 *)(p + 0xC),  (s32 *)(p + 0x10), (s32 *)(p + 0x14), (s32 *)(p + 0x18),
                          (s32 *)(p + 0x1C), (s32 *)(p + 0x20), (s32 *)(p + 0x24), (s32 *)(p + 0x28),
                          (s32 *)(p + 0x2C), (s32 *)(p + 0x34), (s32 *)(p + 0x38), (s32 *)(p + 0x30),
                          (s32 *)(p + 0xAC)};
        i = 0;
        cursor = table;
        do {
            node = *(*cursor);
            if (((void *)node) != 0) {
                collect_render_node_graph(node, 1);
            }
            i++;
            *(*cursor) = 0;
            cursor++;
        } while (i < 13);
    }
    func_002828A0(0);
    flags = 6;
    if (p[0xC1] > 1) {
        flags |= 0x80;
    }
    choice = p[0xC8 + 2 * p[0xC7]];
    p[0xC7] = 0;
    *((u8 **)(p + 0xA0)) = func_00283360(3, flags, 1, *(p + 0xC7), choice, 0, 0, 3);
    *((f32 *)(p + 0xD8)) = 60.0f;
    p[0xC4] = 10;
    func_002C9360(p);
    set_task_callback(arg0, func_002CA860);
}
