#include "m2c_prelude.h"
#include "vu_inline.h"
extern void *memset(void *, s32, s32);
typedef struct Vector { f32 x, y, z, w; } Vector;
typedef struct Item { s32 key, flags; u8 unknown_08[8]; Vector position; } Item;
typedef struct Actor { struct Actor *next; struct Actor **link; s32 key, state, kind, parent, unknown_18, model, effect; u8 unknown_24[0xC]; Vector position; const char *name; u8 unknown_44[0xC]; } Actor;
typedef struct Cell { Vector origin; u8 unknown_10[0x10]; Actor *actors; u8 unknown_24[0x5C]; } Cell;
typedef struct State {
    u8 unknown_000[0x23C]; s32 models[43]; s32 parents[13]; s32 effects[69]; Actor actors[72]; s32 loaded; s8 size; u8 unknown_1AB5[0x3B]; Cell cells[6][6];
} State;
extern State *g_mode_reset_word_00428454;
extern s8 D_00427C68[8];
static inline Actor *find_actor(s32 key)
{
    Actor *actor = g_mode_reset_word_00428454->actors;
    s32 i;
    for (i = 0; i < 72; i++, actor++) {
        if (actor->key == key)
            return actor;
    }
    return 0;
}
static inline void unlink_actor(Actor *actor)
{
    *actor->link = actor->next;
    if (actor->next)
        actor->next->link = actor->link;
}
static inline void link_actor(Actor *actor, Cell *cell)
{
    actor->link = &cell->actors;
    actor->next = cell->actors;
    cell->actors = actor;
    if (actor->next)
        actor->next->link = &actor->next;
}
static inline Cell *find_cell(Vector *position)
{
    State *state = g_mode_reset_word_00428454;
    f32 half = 0.5f * (4000.0f * D_00427C68[state->size]);
    f32 z = position->z;
    f32 x = position->x;
    z += half;
    x += half;
    z /= 4000.0f;
    x /= 4000.0f;
    return &state->cells[(s32)z][(s32)x];
}
void func_00296880(Item *item)
{
    Actor *actor;
    Cell *cell;
    s32 key;
    s32 kind;
    s32 number;
    s32 i;
    if (!g_mode_reset_word_00428454)
        return;
    key = item->key;
    if (key == -1)
        return;
    kind = item->flags & 0xE00;
    actor = find_actor(key);
    if (!actor) {
        if (!kind)
            return;
        actor = g_mode_reset_word_00428454->actors;
        for (i = 0; i < 72; i++, actor++) {
            if (!actor->name && actor->key == -1)
                break;
        }
        if (i == 72)
            return;
    } else {
        unlink_actor(actor);
        if (!kind) {
            memset(actor, 0, sizeof(Actor));
            actor->key = -1;
            return;
        }
    }
    actor->key = key;
    actor->state = 1;
    number = kind >> 9;
    actor->kind = number + 3;
    if (g_mode_reset_word_00428454->parents[number])
        actor->parent = number - 1;
    else
        actor->parent = -1;
    actor->unknown_18 = 0;
    switch (kind) {
    case 0x200:
    case 0x400:
    case 0x600:
        actor->model = g_mode_reset_word_00428454->models[number];
        actor->effect = 0;
        break;
    case 0x800:
    case 0xA00:
        actor->model = 0;
        actor->effect = g_mode_reset_word_00428454->effects[number];
        break;
    }
    actor->name = 0;
    cell = find_cell(&item->position);
    link_actor(actor, cell);
    vu_subtract(&actor->position, &item->position, &cell->origin);
}
