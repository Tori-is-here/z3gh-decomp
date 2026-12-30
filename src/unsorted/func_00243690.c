#include "m2c_prelude.h"

typedef struct SceneActionKeyBank {
    u32 unused00;
    s16 *secondary_keys;
    s16 *primary_keys;
    s8 secondary_count;
    s8 primary_count;
} SceneActionKeyBank;

typedef struct SceneActionKeySet {
    SceneActionKeyBank *bank;
} SceneActionKeySet;

typedef struct SceneActionAsset {
    u8 opaque00[8];
    SceneActionKeySet *keys;
} SceneActionAsset;

typedef struct SceneActionDraw {
    u8 opaque00[0x34];
    s16 selected_key;
    s16 key_offset;
    unsigned char grown_38[0x4];
    u8 draw_code;
} SceneActionDraw;

extern s32 D_00408F20[];
extern s32 func_001C87B0(s32, s32);
extern s32 func_002580F0(SceneActionAsset *, s32);

s32 func_00243690(SceneActionDraw *draw, s32 side, SceneActionAsset *asset, s32 frame)
{
    s32 primary_index = 0;
    s32 cumulative = 0;
    SceneActionKeyBank *bank = asset->keys->bank;
    if (primary_index < bank->primary_count) {
        s32 offset = 0;
        do {
            s32 key = *((s16 *)(((u8 *)bank->primary_keys) + offset));
            if (func_001C87B0(side, key)) {
                s32 length = func_002580F0(asset, *((s16 *)(((u8 *)bank->primary_keys) + offset)));
                if (cumulative + length > frame) {
                    draw->selected_key = bank->primary_keys[primary_index];
                    draw->key_offset = frame - cumulative;
                    return 1;
                }
                cumulative += length;
            }
            ++primary_index;
            offset += 2;
        } while (primary_index < bank->primary_count);
    }
    {
        s32 offset;
        s32 i = 0;
        if (i < bank->secondary_count) {
            offset = 0;
            do {
                s32 key = *((s16 *)(((u8 *)bank->secondary_keys) + offset));
                if (func_001C87B0(side, key)) {
                    s32 length = func_002580F0(asset, *((s16 *)(((u8 *)bank->secondary_keys) + offset)));
                    if (length == 0) {
                        s32 *special;
                        s32 live_key;
                        if (D_00408F20[0] != 0) {
                            special = D_00408F20;
                            live_key = *((s16 *)(((u8 *)bank->secondary_keys) + offset));
                            do {
                                if (live_key == *special) {
                                    length = 1;
                                    draw->draw_code = 0x1B;
                                    break;
                                }
                                ++special;
                            } while (*special != 0);
                        }
                    } else {
                        draw->draw_code = 0;
                    }
                    if (cumulative + length > frame) {
                        draw->selected_key = bank->secondary_keys[i];
                        draw->key_offset = frame - cumulative;
                        return 1;
                    }
                    cumulative += length;
                }
                ++i;
                offset += 2;
            } while (i < bank->secondary_count);
        }
    }
    draw->selected_key = 0;
    draw->key_offset = 0;
    return 0;
}
