#include "m2c_prelude.h"

s32 func_0021E7B0();
M2C_UNK func_0021EA90();
M2C_UNK collect_and_render_records_for_node();
extern u8 *D_00428160;

void func_0025D590(u8 *arg0)
{
    u8 *base = arg0 + 0x30;
    u8 *state = *((u8 **)(arg0 + 0x30));
    s32 i;
    u8 *p;
    s32 flag;
    s32 node;
    func_0021EA90(*((s32 *)(state + 0x34)));
    do {
        if (func_0021E7B0(0x80000000) == 0)
            goto stop;
        if (D_00428160 != 0) {
            flag = *((s8 *)(D_00428160 + 0x89b5));
        } else {
            flag = 0;
        }
        if (flag == 1) {
        stop:
            return;
        }
        node = *((s32 *)(base + 4));
        if (((void *)node) != 0) {
            collect_and_render_records_for_node(node);
        }
        node = *((s32 *)(state + 4));
        if (node == 0 || node == 3) {
            return;
        }
        i = 0;
        p = base;
        do {
            node = *((s32 *)(p + 0x10));
            if (((void *)node) != 0) {
                collect_and_render_records_for_node(node);
            }
            i++;
            p += 4;
        } while (i < 5);
        node = *((s32 *)(base + 0x24));
        if (((void *)node) != 0) {
            collect_and_render_records_for_node(node);
        }
        node = *((s32 *)(base + 8));
        if (((void *)node) != 0) {
            collect_and_render_records_for_node(node);
        }
        node = *((s32 *)(base + 0x28));
        if (((void *)node) != 0) {
            collect_and_render_records_for_node(node);
        }
        if (*((s32 *)(state + 4)) == 1) {
            node = *((s32 *)(base + 0xC));
            if (node != 0) {
                collect_and_render_records_for_node(node);
            }
        }
    } while (0);
}
