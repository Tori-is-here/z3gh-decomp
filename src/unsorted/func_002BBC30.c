#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct Card {
    u8 unknown_00[0xC];
    s32 phase;
    u8 unknown_10[4];
    s32 is_cycling;
    u8 unknown_18[8];
    s32 cost;
    u8 unknown_24[0x98];
    s32 actions[8];
    s32 animation;
    u8 unknown_E0[4];
    s32 time;
    u8 unknown_E8[0xA0];
} Card;
typedef struct Resources {
    u8 unknown_00[0x1C];
    void **animations;
} Resources;
typedef struct CardMenu {
    u8 unknown_00[0x10];
    Resources *resources;
    u8 unknown_14[0x30];
    Card card;
} CardMenu;
typedef struct Task {
    u8 unknown_00[0x30];
    s32 index;
} Task;
typedef struct ActionRecord {
    u8 unknown_00[8];
    u8 cost;
    u8 unknown_09[0x1F];
} ActionRecord;
extern CardMenu *g_mode_reset_word_004284C8;
extern f32 D_0042803C;
extern ActionRecord g_character_action_metadata_records[];
extern s32 query_render_animation_mask(void *, f32);
extern void func_002BB300(Task *);
extern void func_002BB340(Task *);

static inline s32 total_cost(s32 *actions)
{
    s32 total;
    s32 i;
    s32 *action = actions;

    total = 0;
    for (i = 0; i < actions[0]; i++) {
        if (i >= 8)
            break;
        total += g_character_action_metadata_records[action[1]].cost & 7;
        action++;
    }
    return total;
}

void func_002BBC30(Task *task)
{
    Card *card = &g_mode_reset_word_004284C8[task->index].card;
    s32 cost;

    if (query_render_animation_mask(g_mode_reset_word_004284C8->resources->animations[card->animation],
                                    card->time * D_0042803C) == 0xFF) {
        cost = total_cost(card->actions);
        if (cost > 6)
            card->cost = 7;
        else
            card->cost = cost + 1;
        if (card->is_cycling) {
            card->phase = 4;
            set_task_callback(task, func_002BB300);
        } else {
            card->phase = 5;
            set_task_callback(task, func_002BB340);
        }
    }
}
