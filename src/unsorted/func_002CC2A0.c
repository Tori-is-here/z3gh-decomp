#include "m2c_prelude.h"
void collect_render_node_graph(s32, s32);
void func_002C88C0(void *);
void func_002C84C0(s32);
void func_002831D0(s32);
void func_00283130(void);
void func_00294360(void);
void func_002BD700(void);
void release_pool_block(void *);
void retire_tcb_record(s32);
extern u8 *g_mode_reset_word_004284E0;

void func_002CC2A0(void)
{
    u8 *record = g_mode_reset_word_004284E0;
    u8 *task = *((u8 **)(record + 0xC));
    u8 **slot = (u8 **)(task + 0x30);
    if (*((u8 **)(record + 0xC)) != 0) {
        u8 *context = *slot;
        if (((void *)(*((s32 *)(context + 8)))) != 0) {
            collect_render_node_graph(*((s32 *)(context + 8)), 1);
            *((s32 *)(context + 8)) = 0;
        }
        {
            s32 *nodes[13] = {0};
            s32 i;
            nodes[0] = (s32 *)(context + 0xC);
            nodes[1] = (s32 *)(context + 0x10);
            nodes[2] = (s32 *)(context + 0x14);
            nodes[3] = (s32 *)(context + 0x18);
            nodes[4] = (s32 *)(context + 0x1C);
            nodes[5] = (s32 *)(context + 0x20);
            nodes[6] = (s32 *)(context + 0x24);
            nodes[7] = (s32 *)(context + 0x28);
            nodes[8] = (s32 *)(context + 0x2C);
            nodes[9] = (s32 *)(context + 0x34);
            nodes[10] = (s32 *)(context + 0x38);
            nodes[11] = (s32 *)(context + 0x30);
            nodes[12] = (s32 *)(context + 0xAC);
            for (i = 0; i < 13; ++i) {
                if (((void *)(*nodes[i])) != 0) {
                    collect_render_node_graph(*nodes[i], 1);
                }
                *nodes[i] = 0;
            }
        }
        func_002C88C0(context);
        func_002C84C0(*((s32 *)(context + 0x9C)));
        if (((void *)(*((s32 *)(context + 0xA0)))) != 0) {
            func_002831D0(*((s32 *)(context + 0xA0)));
            func_00283130();
        }
        if (*((s32 *)(context + 0xA4)) != 0) {
            retire_tcb_record(*((s32 *)(context + 0xA4)));
        }
        release_pool_block(context);
        retire_tcb_record(*((s32 *)(record + 0xC)));
        if (*((void **)context) != 0) {
            release_pool_block(*((void **)context));
        }
        if (*((void **)(context + 4)) != 0) {
            release_pool_block(*((void **)(context + 4)));
        }
        if (*((void **)(context + 0xA8)) != 0) {
            release_pool_block(*((void **)(context + 0xA8)));
        }
    }
    release_pool_block(record);
    g_mode_reset_word_004284E0 = 0;
    func_002BD700();
    func_00294360();
    func_00283130();
}
