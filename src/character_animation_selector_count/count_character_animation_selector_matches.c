#include "m2c_prelude.h"
typedef struct {u8 pad00[0x15];u8 selector;u8 pad16[0x12];} Metadata;
extern Metadata D_00496120[];
extern u8 *D_00428160;
s32 count_character_animation_selector_matches(void *character_or_null, s32 selector)
{
    u8 *record;
    int count;
    s32 i;
    int matches;
    u8 *scene;
    s8 *table;
    u8 *slot;
    scene = D_00428160;
    if (character_or_null == 0) {
        count = *((s32 *)(scene + 0x8918));
        record = scene + 0x830;
    } else {
        record = character_or_null;
        count = 1;
    }
    matches = 0;
    if (selector < 100) {
        for (i = 0; i < count; i++, record += 0x2030) {
            table = record + 0x1FBD;
            slot = table + selector;
            matches += *((s8 *)slot);
        }

    } else {
        for (i = 0; i < count; i++, record += 0x2030) {
            s16 index = *((s16 *)(record + 0x1FF0));
            Metadata *entry;
            u8 value;
            if (index == 0) {
                entry = 0;
            } else {
                entry = &D_00496120[index];
            }
            if (entry) {
                value = entry->selector;
            } else {
                value = 0;
            }
            if (selector == value) {
                matches++;
            }
        }
    }
    return matches;
}
