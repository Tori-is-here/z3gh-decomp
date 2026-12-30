#include "m2c_prelude.h"

typedef struct {
    u8 unk00[0x28];
    u8 *record;
    f32 opacity;
    u8 unk30[0xB2];
    s8 selector;
    u8 unkE3[1];
    s16 view_mode;
    u8 unkE6[0x1E];
    u16 param;
    u8 unk106[2];
    u8 enabled;
    u8 unk109[3];
    s32 unk10C, unk110, unk114;
    u8 unk118[0x10];
    u8 *child;
} MenuState;

extern u8 *D_00428528;
extern u16 D_0046A5C0[];
extern s8 D_0046A5CC[], D_0046A5D6[];
extern u8 D_00578810[];
extern const char D_00426E20[], D_00426E30[], D_00426E48[];

extern void func_002F02E0(u8 *);
extern void func_002EF230(void *);
extern u8 *register_tcb(u32, u32, u32, u32, u32, const char *);
extern u8 *allocate_pool_block(s32, u32, const char *, s32);
extern void *memset_00125858(void *, s32, u32);
extern void func_002ED910(void *);
extern void append_render_queue_record(u8 *);
extern void func_002EEFD0(void *, u16);
extern s32 func_002C8670(s32, s32, s32);

void func_002F06D0(u8 selector)
{
    u8 *context;
    MenuState *state;
    u16 file_mask;
    context = D_00428528;
    file_mask = *D_0046A5C0;
    context = (*((u8 **)(context + 0xC)) = register_tcb((u32)func_002F02E0, 0, 0x26A0, 0x8, 2, D_00426E20));
    state =
        (*((MenuState **)(context + 0x30)) = (MenuState *)allocate_pool_block(0x12C, 0, D_00426E30, 0x13F));
    memset_00125858(state, 0, 0x12C);
    state->view_mode = 0;
    switch (*D_00578810) {
    case 0:
        state->view_mode = 2;
        break;

    case 1:
        state->view_mode = 0x86;
        break;

    case 2:
        state->view_mode = 0x86;
        break;

    default:
        break;
    }

    state->param = selector;
    state->unk10C = 0;
    state->unk110 = 0;
    state->unk114 = 0;
    state->enabled = 1;
    state->opacity = 1.0f;
    state->child = register_tcb((u32)func_002EF230, 0, 0x2680, 0x8, 2, D_00426E48);
    {
        u8 *child = state->child;
        *((s32 *)(child + 0x30)) = -1;
        *((s16 *)(child + 0x34)) = -1;
        *((s16 *)(child + 0x36)) = -1;
    }
    func_002ED910(state);
    *((f32 *)(state->record + 0x5C)) = state->opacity;
    append_render_queue_record(state->record);
    switch (*D_0046A5CC) {
    case 1:

    case 2:
        state->selector = (*D_0046A5D6 != 0) ? (2) : (1);
        break;

    case 0:

    case 3:
        state->selector = 3;
        break;

    default:
        break;
    }

    func_002EEFD0(state, file_mask | 0x1800u);
    *((s32 *)(((u8 *)state) + 0x8)) = func_002C8670(0x107C7, 0x4000, 0);
}
