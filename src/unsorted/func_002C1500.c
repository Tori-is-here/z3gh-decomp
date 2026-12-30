#include "m2c_prelude.h"

typedef struct { s8 slot; u8 mode; s16 resource, parameter, next; } SelectCommand;
typedef struct { SelectCommand entries[5]; } SelectCommands;
typedef struct { s32 primary, optional, count; } MenuEntry;
typedef struct { u128 base, secondary; } MenuPosition;
typedef struct Tcb Tcb;
typedef struct RenderNode RenderNode;
extern const SelectCommands D_old_00456020;
extern const MenuPosition D_0040F290[];
extern u8 *g_mode_reset_word_004284DC;
extern void collect_render_node_graph(RenderNode *, s32);
extern void retire_tcb_record(Tcb *);
extern void func_002952A0(void *, void *, void *, void *, const SelectCommands *, s32, s32, s32);
extern void func_00294FF0(u8 *, s32, const void *);
extern void func_00294F90(void *, f32, f32);

#define NODE_AT(n) (*(u8 **)(g_mode_reset_word_004284DC + 0x38 + (n) * 4))

void func_002C1500(s32 first)
{
    MenuEntry *entry;
    s32 i;
    s32 offset;
    RenderNode *node;
    Tcb *task;
    s32 slot0;
    s32 res0;
    s32 slot1;
    const MenuPosition *pos;
    s32 res1;
    s32 slot2;
    s32 res2;
    s32 slot3;
    s32 res3;
    u8 *menu;
    {
        s16 commands[20] = {299,    36, -32767, -1, 300,    37, 42,  -1, 302, 39,
                            -32761, -1, 301,    38, -32759, -1, 255, 0,  0,   0};
        i = 0;
        offset = 0;
        do {
            node = *((RenderNode **)(g_mode_reset_word_004284DC + offset + 0x1F8));
            if (node != 0) {
                collect_render_node_graph(node, 1);
                *((RenderNode **)(g_mode_reset_word_004284DC + offset + 0x1F8)) = 0;
            }
            task = *((Tcb **)(g_mode_reset_word_004284DC + offset + 0xE4));
            if (task != 0) {
                retire_tcb_record(task);
                *((Tcb **)(g_mode_reset_word_004284DC + offset + 0xE4)) = 0;
            }
            ++i;
            offset += 4;
        } while (i < 24);
        menu = g_mode_reset_word_004284DC;
        offset = first * 12;
        entry = (MenuEntry *)(menu + offset + 0x424);
        i = 0;
        slot0 = 0x2B;
        res0 = 0x24;
        slot1 = 0x2C;
        res1 = 0x25;
        slot2 = 0x2E;
        res2 = 0x27;
        slot3 = 0x2D;
        res3 = 0x26;
        pos = D_0040F290;
        do {
            if (first >= *((s32 *)(g_mode_reset_word_004284DC + 0x41C)))
                break;
            ((SelectCommands *)commands)->entries[0].slot = slot0;
            ((SelectCommands *)commands)->entries[0].resource = res0;
            ((SelectCommands *)commands)->entries[1].slot = slot1;
            ((SelectCommands *)commands)->entries[1].resource = res1;
            ((SelectCommands *)commands)->entries[1].parameter = entry->primary;
            ((SelectCommands *)commands)->entries[2].slot = slot2;
            ((SelectCommands *)commands)->entries[2].resource = res2;
            if (entry->optional >= 0) {
                ((SelectCommands *)commands)->entries[0].parameter = -0x7FFF;
                ((SelectCommands *)commands)->entries[3].slot = slot3;
                ((SelectCommands *)commands)->entries[3].resource = res3;
            } else {
                ((SelectCommands *)commands)->entries[0].parameter = -0x7FFE;
                ((SelectCommands *)commands)->entries[3].slot = -1;
            }
            menu = g_mode_reset_word_004284DC;
            func_002952A0(menu + 0x38, menu + 0x14C, menu + 0x158, menu + 0x168, (SelectCommands *)commands,
                         *((s32 *)(menu + 0x274)), *((s32 *)(menu + 0x278)), 0x600000);
            func_00294FF0(NODE_AT(((SelectCommands *)commands)->entries[0].slot), 1, &pos->base);
            func_00294FF0(NODE_AT(((SelectCommands *)commands)->entries[1].slot), 0, &pos->secondary);
            func_00294FF0(NODE_AT(((SelectCommands *)commands)->entries[2].slot), 1, &pos->base);
            func_00294F90(NODE_AT(((SelectCommands *)commands)->entries[2].slot), entry->count, 0.0f);
            if (entry->optional >= 0) {
                func_00294FF0(NODE_AT(((SelectCommands *)commands)->entries[3].slot), 1, &pos->base);
                func_00294F90(NODE_AT(((SelectCommands *)commands)->entries[3].slot), entry->optional, 0.0f);
            }
            slot0 += 4;
            res0 += 4;
            slot1 += 4;
            res1 += 4;
            slot2 += 4;
            res2 += 4;
            slot3 += 4;
            ++pos;
            res3 += 4;
            ++i;
            ++first;
            ++entry;
        } while (i < 6);
    }
}
