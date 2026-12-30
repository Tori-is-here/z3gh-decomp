#include "m2c_prelude.h"
void func_002A4B30(u8 *);
void func_002A7C10(void);
void func_002B7BB0(s32);
void collect_render_node_graph(void *, s32);
void *memset_00125858(void *, s32, u32);
void release_file_work_reference(void *);
void release_pool_block(u8 *);
extern u8 *D_00428480;
extern u8 D_0055FA90[];
extern u8 D_0055FCE0[];
extern s32 D_0055FEC0[];
void func_002B05F0(s32 arg0)
{
    s32 i;
    u8 *p;
    u8 *base;
    u8 *second;
    u8 *state;
    u8 *slot;
    i = 0;
    base = D_0055FA90 + arg0 * 0x68u;
    p = base;
    do {
        if (((void *)(*((s32 *)(p + 4)))) != 0) {
            release_file_work_reference((void *)(*((s32 *)p)));
            *((s32 *)p) = 0;
        }
        memset_00125858(p, 0, 0x34);
        i++;
        p += 0x34;
    } while (i < 2);
    memset_00125858(base, 0, 0x68);
    i = 0;
    second = D_0055FCE0 + arg0 * 0xF0u;
    do {
        if (((void *)(*((s32 *)second))) != 0) {
            release_file_work_reference((void *)(*((s32 *)second)));
            *((s32 *)second) = 0;
        }
        if (((void *)(*((s32 *)(second + 8)))) != 0) {
            release_file_work_reference((void *)(*((s32 *)(second + 8))));
            *((s32 *)(second + 8)) = 0;
        }
        if (((void *)(*((s32 *)(second + 0xC)))) != 0) {
            release_file_work_reference((void *)(*((s32 *)(second + 0xC))));
            *((s32 *)(second + 0xC)) = 0;
        }
        memset_00125858(second, 0, 0x18);
        i++;
        second += 0x18;
    } while (i < 10);
    func_002A7C10();
    state = D_00428480;
    if (state) {
        if (*((s32 *)(state + 0x1C))) {
            release_file_work_reference((void *)(*((s32 *)(state + 0x18))));
            *((s32 *)(state + 0x18)) = 0;
            *((s32 *)(state + 0x1C)) = 0;
        }
        if (*((s32 *)(state + 0x3C))) {
            release_file_work_reference((void *)(*((s32 *)(state + 0x38))));
            *((s32 *)(state + 0x38)) = 0;
            *((s32 *)(state + 0x3C)) = 0;
        }
        if (((void *)(*D_0055FEC0)) != 0) {
            func_002A4B30((u8 *)(*D_0055FEC0));
            *D_0055FEC0 = 0;
        }
        i = 0;
        slot = state;
        do {
            if (((void *)(*((s32 *)(slot + 0x80)))) != 0) {
                collect_render_node_graph((void *)(*((s32 *)(slot + 0x80))), 1);
                *((s32 *)(slot + 0x80)) = 0;
            }
            if (((void *)(*((s32 *)(slot + 0x88)))) != 0) {
                collect_render_node_graph((void *)(*((s32 *)(slot + 0x88))), 1);
                *((s32 *)(slot + 0x88)) = 0;
            }
            i++;
            slot += 4;
        } while (i < 2);
        if (((void *)(*((s32 *)(state + 0x74)))) != 0) {
            release_pool_block((u8 *)(*((s32 *)(state + 0x74))));
            *((s32 *)(state + 0x74)) = 0;
        }
        if (*((s32 *)(state + 0x78))) {
            release_pool_block((u8 *)(*((s32 *)(state + 0x78))));
            *((s32 *)(state + 0x78)) = 0;
        }
    }
    func_002B7BB0(arg0);
}
