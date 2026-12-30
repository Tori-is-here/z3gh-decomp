#include "m2c_prelude.h"

s32 acquire_render_record_node(s32, float);
s32 build_render_node_from_source(s32, float);
M2C_UNK collect_render_node_graph(s32, s32);
M2C_UNK set_resource_translation_context(s32, s32);
extern s32 D_00427EB8;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern u8 *g_mode_reset_word_004284D8;

void func_002BF3A0(u8 *arg0)
{
    u8 *context;
    s32 i;
    u8 *p;
    s32 j;
    s32 offset;
    s32 resource;
    context = g_mode_reset_word_004284D8;
    resource = *((s32 *) (context + 0x10));
    D_004282F8 = resource;
    D_00428300 = 0x1000;
    D_004282FC = 0;
    set_resource_translation_context(resource, 0x1000);
    D_00427EB8 = 0;
    i = 0;
    p = arg0;
    do
    {
        if (((void *) (*((s32 *) (p + 0x10)))) != 0)
        {
            collect_render_node_graph(*((s32 *) (p + 0x10)), 1);
            *((s32 *) (p + 0x10)) = 0;
        }
        i++;
        p += 4;
    }
    while (i < 12);
    j = 0;
    offset = 0;
    p = arg0;
    do
    {
        *((s32 *) (p + 0x10)) = acquire_render_record_node(*((s32 *) (((*((u8 **) ((*((u8 **) (context + 12))) + 0x1C))) + offset) + 0x4C)), 0.0f);
        j++;
        offset += 4;
        p += 4;
    }
    while (j < 2);
    if ((*((s32 *) (arg0 + 0x48))) != 0)
    {
        collect_render_node_graph(*((s32 *) (arg0 + 0x48)), 1);
    }
    *((s32 *) (arg0 + 0x48)) = build_render_node_from_source(*((s32 *) ((*((u8 **) ((*((u8 **) (context + 12))) + 0x14))) + 0xC)), 0.0f);
    if ((*((s32 *) (arg0 + 0x4C))) != 0)
    {
        collect_render_node_graph(*((s32 *) (arg0 + 0x4C)), 1);
    }
    *((s32 *) (arg0 + 0x4C)) = build_render_node_from_source(*((s32 *) ((*((u8 **) ((*((u8 **) (context + 12))) + 0x14))) + 0x1C)), 0.0f);
}
