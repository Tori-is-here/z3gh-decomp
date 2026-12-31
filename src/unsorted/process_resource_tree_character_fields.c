#include "m2c_prelude.h"
typedef struct Actor { u8 unknown_0000[0x1350]; s32 slot; } Actor;
typedef struct ResourceNode {
    u8 unknown_00[0xE];
    s16 child_count;
    s16 action;
    u8 unknown_12[0xE];
    s32 flags;
    u8 unknown_24[0x17];
    u8 is_active;
    u8 unknown_3C[4];
    struct ResourceNode *children[1];
} ResourceNode;
typedef struct SlotState {
    u8 unknown_00[0xB7];
    u8 has_action;
    u8 unknown_B8;
    u8 kind;
    s16 amount;
    u8 unknown_BC[4];
} SlotState;
typedef struct ActionRecord { u8 unknown_00[0xE]; u8 kind; u8 amount; u8 unknown_10[0x18]; } ActionRecord;
extern SlotState D_00541920[];
extern ActionRecord g_character_action_metadata_records[];
extern s32 evaluate_character_resource_selector(Actor *, s32);
static inline s32 is_set(s32 action)
{
    return action > 0 ? 1 : 0;
}
static inline s32 has_action(ResourceNode *node)
{
    return node->flags & 0x1000;
}
static inline void update_slot(Actor *actor, SlotState *slot, s32 action)
{
    if (is_set(action)) {
        if (evaluate_character_resource_selector(actor, action) > 0)
        {
            ActionRecord *record = &g_character_action_metadata_records[action];

            slot->has_action = 1;
            slot->amount = record->amount * 100;
            slot->kind = record->kind;
        }
    } else {
        slot->has_action = 1;
    }
}
void process_resource_tree_character_fields(Actor *actor, ResourceNode *node)
{
    SlotState *slot = &D_00541920[actor->slot];
    s32 i;

    node->is_active = 0;
    if (node->flags & 0x1000)
        update_slot(actor, slot, node->action);
    for (i = 0; i < node->child_count; i++)
        process_resource_tree_character_fields(actor, node->children[i]);
}
