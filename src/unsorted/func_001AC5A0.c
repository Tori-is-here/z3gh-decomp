#include "m2c_prelude.h"

typedef struct Actor {
    u8 unknown_0000[0xC58];
    f32 time;
    u8 unknown_0C5C[0x6F4];
    s32 side;
    u8 unknown_1354[0xCDC];
} Actor;

typedef struct RenderData {
    u8 unknown_0000[0x830];
    Actor actors[4];
    u8 unknown_88F0[0x58];
    f32 time;
} RenderData;

typedef struct Event {
    s32 unknown_00[2];
    s32 flags;
    s32 unknown_0C;
    s16 kind;
} Event;

typedef struct Command {
    u8 unknown_00[0xE];
    s16 count;
    u8 unknown_10[0x30];
    Event *events[1];
} Command;

typedef struct Table {
    u8 unknown_00[8];
    Command *first;
} Table;

typedef struct Entry {
    s32 flags;
    s32 start;
    s32 time;
    Command *command;
} Entry;

typedef struct Player {
    u8 unknown_000[0x46];
    s16 side;
    u8 unknown_048[0x19C];
    Table *table;
    Command *command;
    s32 unknown_1EC;
    s32 unknown_1F0;
    s32 unknown_1F4;
    Entry entries[32];
    s32 next;
    s32 previous;
    u8 unknown_400[0xC];
    s32 count;
} Player;

typedef struct Request {
    s16 count;
    s16 found;
    s16 unknown_04;
    s8 side;
    s8 is_other;
    Event **events;
    Command **commands;
    s32 *values;
    s16 *scores;
} Request;

extern RenderData *g_render_data_base;
extern const char D_0041F8A0[];
extern Command D_0044ADE0;
extern void *allocate_pool_block(s32, u32, const char *, s32);
extern void release_pool_block(void *);
extern void func_001AA820(Request *);
extern s32 func_001E9DC0(Request *);
extern s32 test_character_animation_event_condition(Actor *, s32, s32);
extern void func_0022AA80(s32, s32 *);

static inline Command *get_first(Player *player)
{
    return player->table != 0 ? player->table->first : 0;
}

static inline void clear_command(Player *player)
{
    player->unknown_1EC = 0;
    player->command = get_first(player);
    player->unknown_1F0 = 0;
    player->entries[player->next].flags = 0;
    player->entries[player->next].start = -1;
    player->entries[player->next].command = 0;
    player->next = (player->next + 1) & 0x1F;
    player->count++;
}

static inline void announce(Player *player)
{
    Actor *actor = &g_render_data_base->actors[player->side];
    s32 i;
    player->unknown_1F4 = 0;
    for (i = 0; i < player->command->count; i++) {
        Event *event = player->command->events[i];
        if (event->flags & 2) {
            if (test_character_animation_event_condition(actor, event->kind, 2)) {
                s32 arguments[4];
                arguments[0] = actor->side;
                arguments[1] = event->kind;
                func_0022AA80(0x30, arguments);
            }
        }
    }
}

static inline void record(Player *player)
{
    player->entries[player->next].flags = 0;
    player->entries[player->next].command = player->command;
    player->entries[player->next].time = g_render_data_base->time;
}

static inline void advance(Player *player)
{
    player->next = (player->next + 1) & 0x1F;
}

static inline Command *get_command(Player *player, Command *command)
{
    return command;
}

static inline s16 *count_of(Command *command)
{
    return &command->count;
}

static inline s32 request_count(Command *command)
{
    s32 count = command->count;
    return count;
}

/* Picks the next command of a fighter from those that can follow the current one, and starts it. */
void func_001AC5A0(Player *player)
{
    Command *command;
    Actor *actor;
    Command *next;
    s32 index;
    void *block;
    Request request;
    command = player->command;
    if (command == 0)
        return;
    if (player->count > 0)
        return;
    if (command->count == 0) {
        clear_command(player);
        return;
    }
    if (command != player->table->first && command != player->entries[player->previous].command)
        return;
    request.side = player->side;
    actor = &g_render_data_base->actors[player->side];
    request.is_other = command != player->table->first;
    request.found = 0;
    block = allocate_pool_block(((const Command *)command)->count * 8, 1, D_0041F8A0, 0x30A);
    request.commands = block;
    request.values = (s32 *)(request.commands + command->count);
    request.scores = (s16 *)request.values + command->count;
    request.count = command->count;
    request.events = command->events;
    func_001AA820(&request);
    if (request.found > 0) {
        index = func_001E9DC0(&request);
        next = index < 0 ? 0 : request.commands[index];
    } else {
        index = -1;
        next = 0;
    }
    release_pool_block(block);
    if (next == 0) {
        if (command != player->table->first && index == -2) {
            player->unknown_1F0 = 0;
            player->command = &D_0044ADE0;
            player->unknown_1EC = 0;
            record(player);
            advance(player);
        }
        return;
    }
    player->command = next;
    player->unknown_1F0 = 0;
    announce(player);
    record(player);
    if (command == player->entries[player->previous].command)
        player->entries[player->next].start = actor->time;
    else
        player->entries[player->next].start = -1;
    if (command == player->table->first)
        player->entries[player->next].flags |= 2;
    advance(player);
}
