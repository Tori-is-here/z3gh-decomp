#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Character {
    u8 unknown_0000[0xBA4];
    s32 level;
    u8 unknown_0BA8[0x7A8];
    s32 side;
} Character;

typedef struct Body {
    u8 unknown_000[0xD0];
    f32 direction[4];
    u8 unknown_0E0[0x50];
    f32 position[4];
    u8 unknown_140[0x1214];
    Character *character;
} Body;

typedef struct Entry {
    u8 unknown_00[0x10];
    s16 kind;
    s16 event;
    u8 unknown_14[2];
    s16 level;
    u8 unknown_18[0xC4];
    s16 lowest;
    s16 highest;
    u8 unknown_E0[0x10];
} Entry;

typedef struct Groups {
    u8 unknown_00[0x20];
    Entry *entries[2];
    s32 counts[2];
} Groups;

typedef struct Context {
    f32 unknown_00;
    s16 flags;
    s16 unknown_06;
    Character *character;
    Entry *entry;
    u8 unknown_10[0x10];
    f32 position[4];
    f32 direction[4];
} Context;

extern Groups *D_00427A64;
extern void *memset(void *, s32, u32);
extern f32 normalize_vector3_in_place(f32 *);
extern void func_002568B0(Context *);
extern void func_00256720(Context *);

static inline void vu_copy_to(void *a, void *dst)
{
    asm volatile {
        lqc2 vf1, 0(a)
        sqc2 vf1, 0(dst)
    }
}

void func_00257240(s32 event, Body *body)
{
    s32 side = body->character->side;
    Context context;
    f32 direction[4];
    s32 i;

    memset(&context, 0, sizeof(context));
    vu_copy(context.position, body->position);
    vu_copy(direction, body->direction);
    normalize_vector3_in_place(direction);
    vu_copy_to(direction, context.direction);
    context.character = body->character;
    for (i = 0; i < D_00427A64->counts[side]; i++) {
        s32 level;
        Entry *entry = &D_00427A64->entries[side][i];

        level = entry->level;
        if (level != 0) {
            if ((s16)level != body->character->level)
                continue;
        } else if (entry->lowest > body->character->level || entry->highest < body->character->level) {
            continue;
        }
        if (event == entry->event && entry->kind == 11) {
            context.entry = entry;
            func_002568B0(&context);
            func_00256720(&context);
        }
    }
}
