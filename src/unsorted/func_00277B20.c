#include "m2c_prelude.h"

#define CAPSULE_COUNT 0x253

typedef struct Capsule {
    u64 owners;
    u8 unknown_08[2];
    u8 kind;
    u8 unknown_0B;
    u8 weight;
    u8 limit;
    u8 unknown_0E[0x1A];
} Capsule;

typedef struct Slot {
    s32 kind;
    s32 capsule;
    u8 unknown_08[0xC];
} Slot;

typedef struct Shop {
    u8 unknown_00[0x50];
    s32 save;
    u8 *owned;
    u8 unknown_58[0x24];
    Slot slots[16];
} Shop;

typedef struct Save {
    u64 characters;
    u8 unknown_08[0xD6B8];
} Save;

extern s32 *allocate_pool_block(s32, s32, void *, s32);
extern void release_pool_block(void *);
extern u32 advance_pseudorandom_state(s32);
extern s32 func_00271500(void);
extern u8 D_00422AF0[];
extern Capsule g_character_action_metadata_records[];
extern Save D_00543D20[];
extern Shop *D_004283A8;

static inline s32 is_free(s32 capsule)
{
    s32 i;
    Slot *slot = D_004283A8->slots;

    for (i = 0; i < 16; i++, slot++) {
        if (slot->kind != 0x242 && slot->capsule == capsule)
            break;
    }
    return i == 16;
}

/* Picks a random capsule for the shop; the more of one the player has, the
 * less likely it is. */
s32 func_00277B20(s32 kinds, s32 groups, s32 is_any)
{
    s32 *wanted;
    s32 *all;
    s32 i;
    s32 *wanted_weight;
    s32 *weight_out;
    u8 *owned;
    u32 wanted_total;
    u32 total;
    s32 *weights;
    u64 characters;
    s32 kind;
    s32 weight;
    s32 index;
    s32 value;
    Capsule *capsule;
    s32 level;
    f32 rates[2][10] = {
        {1.0f, 0.8f, 0.7f, 0.65f, 0.6f, 0.55f, 0.5f, 0.45f, 0.4f, 0.3f},
        {1.0f, 0.5f, 0.2f, 0.1f, 0.1f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
    };

    wanted = allocate_pool_block(CAPSULE_COUNT * 4, 0, D_00422AF0, 0x890);
    all = allocate_pool_block(CAPSULE_COUNT * 4, 0, D_00422AF0, 0x891);
    capsule = g_character_action_metadata_records;
    wanted_weight = wanted;
    weight_out = all;
    owned = D_004283A8->owned;
    characters = D_00543D20[D_004283A8->save].characters;
    wanted_total = 0;
    total = 0;
    for (i = 0; i < CAPSULE_COUNT; i++, capsule++, owned++, wanted_weight++, weight_out++) {
        *wanted_weight = 0;
        *weight_out = 0;
        level = *owned;
        if (level > 9)
            level = 9;
        weight = (f32)(u32)capsule->weight * rates[(u8)func_00271500()][level];
        if (weight <= 0)
            continue;
        if (func_00271500() != 0)
            weight = 100.0f * rates[(u8)func_00271500()][level];
        kind = capsule->kind;
        if (!is_any && !((1 << (kind >> 4)) & groups))
            continue;
        if (capsule->limit == 0)
            continue;
        if (!(capsule->owners & characters))
            continue;
        if (!((1 << (kind & 3)) & kinds))
            continue;
        if (!is_any) {
            if (is_free(i)) {
                *weight_out = weight;
                total += weight;
                if (*owned < capsule->limit) {
                    *wanted_weight = weight;
                    wanted_total += weight;
                }
            }
        } else {
            *weight_out = weight;
            total += weight;
            if (*owned < capsule->limit) {
                *wanted_weight = weight;
                wanted_total += weight;
            }
        }
    }
    if (wanted_total != 0) {
        value = advance_pseudorandom_state(0x20) % wanted_total;
        weights = wanted;
    } else if (total != 0) {
        value = advance_pseudorandom_state(0x20) % total;
        weights = all;
    } else {
        release_pool_block(all);
        release_pool_block(wanted);
        return 0;
    }
    for (index = -1; value >= 0; index++)
        value -= *weights++;
    release_pool_block(all);
    release_pool_block(wanted);
    return index;
}
