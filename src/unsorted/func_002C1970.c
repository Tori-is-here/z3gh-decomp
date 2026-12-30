#include "m2c_prelude.h"
#include <stddef.h>

typedef struct tcb_record tcb_record;
typedef void (*FrameCallback)(tcb_record *);

typedef struct MenuLabelPosition {
    f32 lane[4];
} MenuLabelPosition;

typedef struct MenuTranslationRef {
    u8 prefix[0x1C];
    const MenuLabelPosition *position;
} MenuTranslationRef;

typedef struct MenuSlotRef {
    u32 unused;
    const MenuTranslationRef *translation;
} MenuSlotRef;

typedef struct MenuSlotEntry {
    const MenuSlotRef *resource;
    u32 unused;
} MenuSlotEntry;

typedef struct MenuSlotRows {
    u8 prefix[0x104];
    MenuSlotEntry slots[7];
} MenuSlotRows;

typedef struct MenuTreeRoot {
    u8 prefix[0x1C];
    const MenuSlotRows *rows;
} MenuTreeRoot;

typedef struct MenuState {
    u8 prefix[0x3C];
    tcb_record *main_draw;
    u8 pad40[4];
    void *widgets[19];
    u8 pad90[8];
    tcb_record *overlay_draw;
    u8 pad9c[4];
    tcb_record *marker_draw;
    tcb_record *detail_draw;
    u8 padA8[0xC];
    tcb_record *final_draw;
    u8 padB8[0x8C];
    tcb_record *finish_draw;
    u8 pad148[4];
    MenuTreeRoot *label_tree;
    u8 pad150[0x124];
    u32 priority_base, task_match;
    u8 pad27c[4];
    s32 mode;
    u8 pad284[4];
    s32 target_row;
    u8 pad28c[0xC];
    s32 round;
    s32 slot_numbers[7];
    u8 pad2b8[0x1C];
    s32 ticks;
    u8 pad2d8[0xB8];
    MenuLabelPosition positions[7];
} MenuState;

typedef struct MenuCommand {
    s8 target;
    u8 flags;
    s16 resource_index, display_slot, duration;
} MenuCommand;

typedef union MenuCommands {
    u128 alignment[11];
    MenuCommand entries[22];
} MenuCommands;

extern MenuState *g_mode_reset_word_004284DC;
extern const MenuCommands D_old_00455F20;
extern const s32 *const D_0040E980[];
extern s8 D_0046A5B1[];
extern const char D_00426500[], D_00426510[], D_00426520[],
    D_00426530[], D_00426540[], D_00426550[];
extern void func_002952A0(void *, void *, void *, void *, const MenuCommand *, u32, u32, u32);
extern void func_00294F90(void *, f32, f32);
extern void func_00294FF0(void *, s32, const MenuLabelPosition *);
extern tcb_record *register_tcb(FrameCallback, FrameCallback, u32, u32, u32, const char *);
extern void func_00294F20(void), func_00294EE0(void), func_00294E80(void);
extern void func_002C2FD0(tcb_record *), func_002C2E70(tcb_record *), func_002C3220(tcb_record *);

void func_002C1970(void)
{
    s16 commands[88] = {2,   0,  -32768, -1, 3,   1,  -32767, -1, 4,  2,  -32765, -1, 5,  3,  -32764, -1,
                        6,   4,  -32763, -1, 7,   5,  -32762, -1, 8,  6,  -32761, -1, 9,  7,  -32753, -1,
                        10,  8,  -32761, -1, 11,  9,  -32753, -1, 12, 10, -32761, -1, 13, 11, -32753, -1,
                        14,  12, -32761, -1, 15,  13, -32753, -1, 16, 14, -32761, -1, 17, 15, -32753, -1,
                        18,  16, -32761, -1, 19,  17, -32753, -1, 20, 18, -32761, -1, 21, 19, -32753, -1,
                        291, 28, -32768, -1, 255, 0,  0,      0};
    MenuState *menu;
    s32 value;
    s32 target_ticks;
    s32 bias;
    f32 baseline;
    if (g_mode_reset_word_004284DC->mode == 0)
        ((MenuCommands *)commands)->entries[20].target = -1;
    menu = g_mode_reset_word_004284DC;
    func_002952A0(((u8 *)menu) + 0x38, ((u8 *)menu) + 0x14C, ((u8 *)menu) + 0x158, ((u8 *)menu) + 0x168,
                 ((MenuCommands *)commands)->entries, menu->priority_base, menu->task_match, 0x600000u);
    func_00294F90(g_mode_reset_word_004284DC->widgets[0], g_mode_reset_word_004284DC->round, 0.0f);
    value = g_mode_reset_word_004284DC->ticks;
    func_00294F90(g_mode_reset_word_004284DC->widgets[2], value / 10000, 0.0f);
    bias = (value >= 10000) ? (10000) : (0);
    func_00294F90(g_mode_reset_word_004284DC->widgets[1], value % 10000 + bias, 0.0f);
    target_ticks = D_0040E980[g_mode_reset_word_004284DC->target_row][g_mode_reset_word_004284DC->round];
    value = (target_ticks != 0) ? (target_ticks - value) : (0);
    if (D_0046A5B1[0] == 6 && g_mode_reset_word_004284DC->mode == 0)
        value = 0;
    func_00294F90(g_mode_reset_word_004284DC->widgets[4], value / 10000, 0.0f);
    bias = (value >= 10000) ? (10000) : (0);
    func_00294F90(g_mode_reset_word_004284DC->widgets[3], value % 10000 + bias, 0.0f);
    func_00294F90(g_mode_reset_word_004284DC->widgets[5], g_mode_reset_word_004284DC->slot_numbers[0], 0.0f);
    func_00294F90(g_mode_reset_word_004284DC->widgets[6], g_mode_reset_word_004284DC->slot_numbers[0], 0.0f);
    func_00294F90(g_mode_reset_word_004284DC->widgets[7], g_mode_reset_word_004284DC->slot_numbers[1], 0.0f);
    func_00294F90(g_mode_reset_word_004284DC->widgets[8], g_mode_reset_word_004284DC->slot_numbers[1], 0.0f);
    func_00294F90(g_mode_reset_word_004284DC->widgets[9], g_mode_reset_word_004284DC->slot_numbers[2], 0.0f);
    func_00294F90(g_mode_reset_word_004284DC->widgets[10], g_mode_reset_word_004284DC->slot_numbers[2], 0.0f);
    func_00294F90(g_mode_reset_word_004284DC->widgets[11], g_mode_reset_word_004284DC->slot_numbers[3], 0.0f);
    func_00294F90(g_mode_reset_word_004284DC->widgets[12], g_mode_reset_word_004284DC->slot_numbers[3], 0.0f);
    func_00294F90(g_mode_reset_word_004284DC->widgets[13], g_mode_reset_word_004284DC->slot_numbers[4], 0.0f);
    func_00294F90(g_mode_reset_word_004284DC->widgets[14], g_mode_reset_word_004284DC->slot_numbers[4], 0.0f);
    func_00294F90(g_mode_reset_word_004284DC->widgets[15], g_mode_reset_word_004284DC->slot_numbers[5], 0.0f);
    func_00294F90(g_mode_reset_word_004284DC->widgets[16], g_mode_reset_word_004284DC->slot_numbers[5], 0.0f);
    func_00294F90(g_mode_reset_word_004284DC->widgets[17], g_mode_reset_word_004284DC->slot_numbers[6], 0.0f);
    func_00294F90(g_mode_reset_word_004284DC->widgets[18], g_mode_reset_word_004284DC->slot_numbers[6], 0.0f);
    baseline = g_mode_reset_word_004284DC->label_tree->rows->slots[0].resource->translation->position->lane[1];
    g_mode_reset_word_004284DC->positions[0].lane[0] = 0.0f;
    g_mode_reset_word_004284DC->positions[0].lane[1] = 0.0f;
    g_mode_reset_word_004284DC->positions[0].lane[2] = 0.0f;
    g_mode_reset_word_004284DC->positions[0].lane[3] = 1.0f;
    value = 1;
    do {
        g_mode_reset_word_004284DC->positions[value].lane[0] = 0.0f;
        g_mode_reset_word_004284DC->positions[value].lane[1] =
            g_mode_reset_word_004284DC->label_tree->rows->slots[value].resource->translation->position->lane[1] - baseline;
        g_mode_reset_word_004284DC->positions[value].lane[2] = 0.0f;
        g_mode_reset_word_004284DC->positions[value].lane[3] = 1.0f;
        func_00294FF0(g_mode_reset_word_004284DC->widgets[5 + 2 * value], 1, &g_mode_reset_word_004284DC->positions[value]);
        func_00294FF0(g_mode_reset_word_004284DC->widgets[6 + 2 * value], 1, &g_mode_reset_word_004284DC->positions[value]);
        ++value;
    } while (value < 7);
    g_mode_reset_word_004284DC->main_draw = register_tcb((FrameCallback)func_00294F20, 0, g_mode_reset_word_004284DC->priority_base + 0x01u,
                                         2u, g_mode_reset_word_004284DC->task_match, D_00426510);
    g_mode_reset_word_004284DC->overlay_draw = register_tcb((FrameCallback)func_00294EE0, 0, g_mode_reset_word_004284DC->priority_base + 0x18u,
                                            2u, g_mode_reset_word_004284DC->task_match, D_00426520);
    g_mode_reset_word_004284DC->finish_draw = register_tcb((FrameCallback)func_00294E80, 0, g_mode_reset_word_004284DC->priority_base + 0x43u,
                                           2u, g_mode_reset_word_004284DC->task_match, D_00426530);
    g_mode_reset_word_004284DC->marker_draw = register_tcb(func_002C2FD0, 0, g_mode_reset_word_004284DC->priority_base + 0x1Au, 2u,
                                           g_mode_reset_word_004284DC->task_match, D_00426540);
    g_mode_reset_word_004284DC->detail_draw = register_tcb(func_002C2E70, 0, g_mode_reset_word_004284DC->priority_base + 0x1Bu, 2u,
                                           g_mode_reset_word_004284DC->task_match, D_00426500);
    g_mode_reset_word_004284DC->final_draw = register_tcb(func_002C3220, 0, g_mode_reset_word_004284DC->priority_base + 0x1Fu, 2u,
                                          g_mode_reset_word_004284DC->task_match, D_00426550);
}
