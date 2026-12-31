#include "m2c_prelude.h"

typedef struct Action {
    u64 users;
    u8 unknown_08;
    u8 group;
    u8 unknown_0A;
    u8 flags;
    u8 unknown_0C;
    u8 cost;
    u8 unknown_0E[2];
    u16 required[2];
    u8 unknown_14[0x14];
} Action;

typedef struct Deck {
    u8 unknown_00[0x10];
    s16 character;
    u8 unknown_12[0x22];
    s16 count;
    s16 actions[7];
    u8 unknown_44[0xC];
} Deck;

typedef struct Record {
    u8 unknown_00[0x10];
    Deck decks[4];
    s16 deck_count;
} Record;

extern Action g_character_action_metadata_records[];
extern char D_0041F9D0[];
extern void *allocate_pool_block(s32, u32, char *, s32);
extern void release_pool_block(void *);
extern void *memset(void *, s32, u32);

static inline void remove_action(s16 *actions, s32 index)
{
    s32 i;

    for (i = index + 1; i < 7; i++)
        actions[i - 1] = actions[i];
    actions[6] = 0;
}

static inline s32 is_missing(Action *action, s16 *actions)
{
    s32 needed;
    s32 k;
    s32 n;

    needed = 0;
    for (k = 0; k < 2; k++) {
        if (action->required[k] > 0) {
            needed = 1;
            for (n = 0; n < 7; n++) {
                if (action->required[k] == actions[n])
                    needed = 0;
            }
        }
    }
    return needed;
}

void func_001ADAF0(Record *record)
{
    Deck *deck;
    s16 *actions;
    s32 j;
    s32 k;
    s32 b;
    s32 *used;
    s32 a;
    s32 *groups;
    Action *action;
    s32 count;
    s32 i;

    count = record->deck_count > 0 ? record->deck_count : 2;
    used = allocate_pool_block(0x980, 0, D_0041F9D0, 0x11D0);
    groups = allocate_pool_block(0x1C, 0, D_0041F9D0, 0x11D1);
    for (i = 0; i < count; i++) {
    again:
        deck = &record->decks[i];
        actions = deck->actions;
        memset(used, 0, 0x980);
        deck->count = 0;
        for (a = 0; a < 7; a++) {
            s32 id = actions[a];

            if (id <= 0 || id >= 0x253) {
                actions[a] = 0;
            } else {
                action = &g_character_action_metadata_records[id];
                if (!(action->users & (1LL << deck->character))) {
                    actions[a] = 0;
                } else if (action->cost <= 0) {
                    actions[a] = 0;
                } else if (used[id] > 0 && (used[id] == 2 || !(action->flags & 8))) {
                    actions[a] = 0;
                } else {
                    used[id]++;
                    deck->count++;
                }
            }
        }
        for (b = 0; b < 7; b++) {
            if (actions[b] <= 0)
                remove_action(actions, b);
        }
        memset(groups, 0, 0x1C);
        for (j = 0; j < 7; j++) {
            if (actions[j] <= 0)
                break;
            action = &g_character_action_metadata_records[actions[j]];
            groups[j] = action->group;
            if (groups[j] > 0) {
                for (k = 0; k < j; k++) {
                    if (groups[j] == groups[k]) {
                        actions[j] = 0;
                        goto again;
                    }
                }
            }
            if (is_missing(action, actions)) {
                actions[j] = 0;
                goto again;
            }
        }
    }
    release_pool_block(used);
    release_pool_block(groups);
}
