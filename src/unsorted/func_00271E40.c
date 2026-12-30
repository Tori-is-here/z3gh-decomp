#include "m2c_prelude.h"

typedef struct CharacterActionMetadata {
    u64 flags;
    u8 pad08[5];
    u8 limit;
    u8 pad0e[6];
    u8 group;
    u8 pad15[0x13];
} CharacterActionMetadata;

extern CharacterActionMetadata D_00496120[];
extern char D_00422A08[];
extern u8 *allocate_pool_block(s32, u32, char *, s32);
extern void release_pool_block(void *);
extern u32 advance_pseudorandom_state(s32);

s32 func_00271E40(s32 group, u64 mask, u8 *available)
{
    s32 preferred_count;
    s32 fallback_count;
    s32 *preferred;
    s32 *fallback;
    s32 *weights;
    s32 roll;
    s32 result;
    s32 i;
    s32 *first;
    s32 *second;
    CharacterActionMetadata *entry;
    preferred = (s32 *)allocate_pool_block(0x94C, 0, D_00422A08, 0x21A);
    fallback = (s32 *)allocate_pool_block(0x94C, 0, D_00422A08, 0x21B);
    entry = D_00496120;
    first = preferred;
    second = fallback;
    preferred_count = 0;
    fallback_count = 0;
    i = 0;
    do {
        *first = 0;
        *second = 0;
        if (entry->group == group) {
            u64 flags = entry->flags;
            if (!flags || flags & mask) {
                if (flags) {
                    *second = 1;
                    fallback_count++;
                }
                if (available[0] < entry->limit) {
                    *first = 1;
                    preferred_count++;
                }
            }
        }
        ++i;
        ++entry;
        ++available;
        ++first;
        ++second;
    } while (i < 0x253);
    if (preferred_count) {
        roll = advance_pseudorandom_state(0x20) % preferred_count;
        weights = preferred;
    } else if (fallback_count) {
        roll = advance_pseudorandom_state(0x20) % fallback_count;
        weights = fallback;
    } else {
        release_pool_block(fallback);
        release_pool_block(preferred);
        return 0;
    }
    result = -1;
    while (roll >= 0) {
        s32 weight = *weights;
        ++result;
        roll -= weight;
        ++weights;
    }

    release_pool_block(fallback);
    release_pool_block(preferred);
    return result;
}
