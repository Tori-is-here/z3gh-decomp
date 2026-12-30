#include "m2c_prelude.h"

void *allocate_pool_block(s32 size, u32 mode, const char *name, s32 line);
void initialize_render_graph_pool_contents(void);
extern const char D_00421D08[];
extern s8 D_00428074;
extern void *D_0042829C, *D_004282A0, *D_004282B4, *D_004282B8, *D_004282BC;
extern void *D_004282D0, *D_004282D4, *D_004282E4, *D_004282E8;
extern s32 D_004282AC, D_004282C8, D_004282CC, D_004282E0, D_004282F4;
extern u32 D_00428304;
extern s32 D_00428308, D_0042830C, D_00428310;

void allocate_render_graph_pools(s32 nodes, s32 entries, s32 roots, s32 records)
{
    s32 record_indices;
    D_004282AC = nodes;
    D_0042829C = allocate_pool_block(nodes * 0x60, 0, D_00421D08, 0x195);
    D_004282A0 = allocate_pool_block(nodes * 4, 0, D_00421D08, 0x196);
    D_004282B4 = allocate_pool_block(entries * 8, 0, D_00421D08, 0x199);
    D_004282C8 = roots;
    D_004282CC = roots;
    D_004282B8 = allocate_pool_block(roots * 0x50, 0, D_00421D08, 0x19E);
    D_004282BC = allocate_pool_block(roots * 4, 0, D_00421D08, 0x19F);
    D_004282E0 = records;
    D_004282D0 = allocate_pool_block(records * 0x40, 0, D_00421D08, 0x1A3);
    record_indices = records * 4;
    D_004282D4 = allocate_pool_block(record_indices, 0, D_00421D08, 0x1A4);
    D_004282F4 = records;
    D_004282E4 = allocate_pool_block(records * 0x20, 0, D_00421D08, 0x1A8);
    D_004282E8 = allocate_pool_block(record_indices, 0, D_00421D08, 0x1A9);
    initialize_render_graph_pool_contents();
    if (D_00428074 == 3) {
        D_00428304 = 0x3F99999Au;
    } else {
        D_00428304 = 0x3F800000u;
    }
    D_00428308 = 0;
    D_0042830C = 0;
    D_00428310 = 0;
}
