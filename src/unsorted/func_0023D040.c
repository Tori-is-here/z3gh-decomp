#include "m2c_prelude.h"

M2C_UNK enqueue_render_graph_record();
M2C_UNK retire_tcb_record();
extern M2C_UNK D_00541CB0[];

typedef struct {
    s8 pad_0[0x34];
    s32 unk_34;
    s8 pad_38[0x14];
    s32 unk_4C;
} S_arg0;

void func_0023D040(u8 *arg0)
{
    s32 i;
    u8 *node;
    u8 *data = arg0 + 0x30;
    s32 index = *((s32 *)(arg0 + 0x34));
    D_00541CB0[index] = 0;
    node = *((u8 **)(arg0 + 0x4C));
    if (node != 0) {
        retire_tcb_record(node);
    }
    if (*((u8 **)(data + 0x18)) != 0) {
        enqueue_render_graph_record(*((u8 **)(data + 0x18)), 1);
        *((s32 *)(data + 0x18)) = 0;
    }
    i = 0;
    do {
        if (*((u8 **)(data + 0xC)) != 0) {
            enqueue_render_graph_record(*((u8 **)(data + 0xC)), 1);
        }
        i += 1;
        *((s32 *)(data + 0xC)) = 0;
        data += 4;
    } while (i < 3);
}
