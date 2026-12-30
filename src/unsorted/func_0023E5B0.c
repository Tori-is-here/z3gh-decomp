#include "m2c_prelude.h"
void func_0023C4B0(void *, s32, s32, s32, float);
s32 acquire_render_record_buffer(s32, float);
s32 find_character_animation_scale_key_index();
void load_default_render_state_record(s32);
void *memset_00125858(void *, s32, s32);
void pop_render_state_record(void);
void push_render_state_record(s32);
u8 *register_tcb(void *, void *, s32, s32, s32, char *);
void set_resource_translation_context(s32, s32);
s32 sprintf_00127DD8(char *, void *, ...);
extern char D_00422228[], D_00422238[];
extern u8 *D_00427A04;
extern s32 D_00427EB8, D_004282F8, D_004282FC, D_00428300;
extern u8 *D_00541CB0[];
extern void func_0023CF40(), func_0023D040(), func_0023D5D0();
typedef struct {
    s8 pad_0[0x1110];
    s32 unk_1110;
    u8 *unk_1114;
} S_base;

void func_0023E5B0(s32 arg0, s32 arg1)
{
    char buf[16];
    S_base *base;
    s32 idx;
    u8 *p;
    u8 *q;
    s32 odd;
    u8 **slot;
    s32 context;
    s32 offset;
    u8 *records;
    base = (S_base *)D_00427A04;
    idx = find_character_animation_scale_key_index();
    slot = &D_00541CB0[idx];
    if (((s32)(*slot)) != 0 || arg1 <= 1)
        return;
    sprintf_00127DD8(buf, D_00422228, idx);
    *slot = register_tcb(func_0023D5D0, func_0023D040, 0x5410, 0x1000, 0x2000000, buf);
    p = *slot + 0x30;
    memset_00125858(p, 0, 0x20);
    *((s32 *)(p + 4)) = idx;
    *((s32 *)(p + 8)) = arg1;
    context = base->unk_1110;
    D_004282F8 = context;
    D_00428300 = 0x04010000;
    D_004282FC = 0;
    set_resource_translation_context(context, 0x04010000);
    D_00427EB8 = 0;
    push_render_state_record(0);
    load_default_render_state_record(0);
    func_0023C4B0(p + 0xC, idx, arg1, 0, 0.0f);
    odd = idx & 1;
    if (odd)
        pop_render_state_record();
    offset = idx * 12;
    records = base->unk_1114;
    records = *((u8 **)(records + 0x1C));
    *((s32 *)(p + 0x18)) = acquire_render_record_buffer(*((s32 *)(offset + ((s32)records) + 0xE8)), 0.0f);
    if (!odd)
        pop_render_state_record();
    sprintf_00127DD8(buf, D_00422238, idx);
    *((u8 **)(p + 0x1C)) = register_tcb(func_0023CF40, 0, 0x3A10, 0x1000, 0x2000000, buf);
    q = *((u8 **)(p + 0x1C)) + 0x30;
    memset_00125858(q, 0, 4);
    *((u8 **)q) = p;
}
