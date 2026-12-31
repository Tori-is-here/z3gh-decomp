#include "m2c_prelude.h"

u8 *func_0021EC70(s32);
s32 *func_0021EC40(s32);
s32 find_character_animation_scale_key_index(s32);
void func_002D4EE0(void *, void *, s32, s32);
s32 build_render_node_from_source(s32, float);
void memset(void *, s32, s32);
u8 *register_tcb(void *, void *, s32, s32, s32, void *);
void retire_tcb_record(void *);
void set_resource_translation_context(s32, s32);
extern u8 *D_00427A04;
extern s32 D_00426780[][4];
extern u8 *D_00576740[];
extern u8 D_00426988[];
extern u8 D_00426998[];
extern s32 D_00427FDC;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern s32 g_mode_render_context_reset_word_00427EB8;
extern void func_002D57C0();
extern void func_002D53D0();
extern void func_002D52F0();

s32 func_002D5990(s32 arg0, s32 arg1)
{
    u32 temp;
    u8 *ctx = D_00427A04;
    u8 **slot;
    u8 *parent;
    u8 *child;
    u8 *data = func_0021EC70(arg0);
    s32 *flags = func_0021EC40(arg0);
    s32 index = find_character_animation_scale_key_index(arg0);
    slot = &D_00576740[arg0];
    if ((*slot) == 0) {
        *((s32 *)(data + 0xC8)) = arg1 - 100;
        *((s32 *)(data + 0xCC)) = D_00426780[*((s32 *)(data + 0xC8))][0];
        if ((*((s32 *)(data + 0xCC))) & 0x4000) {
            {
                *flags &= ~0x800;
            }
        }
        *slot = register_tcb(func_002D57C0, func_002D53D0, 0x5410, 0x1000, 0x02000000, D_00426988);
        if ((*slot) == 0) {
            return 0;
        }
        parent = (*slot) + 0x30;
        {
            s32 size;
            temp = D_00427FDC;
            memset(parent, 0, temp);
        }
        *((s32 *)(parent + 0xC)) = arg0;
        *((s32 *)(parent + 8)) = 0;
        if ((*((s32 *)(data + 0xCC))) & 0x20040000) {
            *((float *)(parent + 4)) = 120.0f;
        }
        *((u8 **)parent) = register_tcb(func_002D52F0, 0, 0x3A10, 0x1000, 0x02000008, D_00426998);
        if (*((u8 **)parent)) {
            child = (*((u8 **)parent)) + 0x30;
            {
                u32 size = D_00427FDC;
                memset(child, 0, size);
            }
            *((u8 **)child) = parent;
            func_002D4EE0(child, data, index, 0);
            D_004282F8 = *((s32 *)(ctx + 0x1110));
            D_00428300 = 0x04010000;
            D_004282FC = 0;
            set_resource_translation_context(D_004282F8, 0x04010000);
            g_mode_render_context_reset_word_00427EB8 = 0;
            *((s32 *)(child + 0x14)) = build_render_node_from_source(
                ((s32 *)((*((u8 ***)(ctx + 0x1114)))[5] + 0x64))[index & 1], 0.0f);
            return 1;
        }
        retire_tcb_record(*slot);
        *slot = 0;
        return 0;
    }
    return 0;
}
