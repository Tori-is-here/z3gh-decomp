#include "m2c_prelude.h"

typedef struct ActionList {
    s16 *first;
    s16 *second;
    s8 first_count;
    s8 second_count;
} ActionList;
typedef struct ActionHeader {
    u8 unknown_00[4];
    ActionList list;
} ActionHeader;
typedef struct ActionAsset {
    u8 unknown_00[8];
    ActionHeader **header;
} ActionAsset;
typedef struct Panel {
    u8 unknown_0000[0x114C];
    ActionAsset *assets[2];
} Panel;
extern s32 D_00408F20[];
extern Panel *D_00427A04;
extern s32 func_001C87B0(s32, s32);
extern s32 func_002580F0(ActionAsset *, s32);

static inline s32 is_listed(s32 action)
{
    s32 *entry = D_00408F20;

    if (*entry != 0) {
        do {
            if (*entry == action)
                return 1;
            entry++;
        } while (*entry != 0);
    }
    return 0;
}

s32 func_002438B0(s32 player)
{
    ActionAsset *asset = D_00427A04->assets[player];
    ActionHeader *header = *asset->header;
    s32 count = 0;
    s32 i;

    for (i = 0; i < header->list.second_count; i++) {
        if (func_001C87B0(player, header->list.second[i]))
            count += func_002580F0(asset, header->list.second[i]);
    }
    for (i = 0; i < header->list.first_count; i++) {
        if (func_001C87B0(player, header->list.first[i])) {
            s32 found = func_002580F0(asset, header->list.first[i]);

            if (!found && D_00408F20[0] != 0) {
                s32 *entry = D_00408F20;

                do {
                    if (*entry == header->list.first[i]) {
                        found = 1;
                        break;
                    }
                    entry++;
                } while (*entry != 0);
            }
            count += found;
        }
    }
    return count;
}
