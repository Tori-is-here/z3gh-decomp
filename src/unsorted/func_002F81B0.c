#include "m2c_prelude.h"
typedef struct {
    s8 enabled, kind, reserved02, value;
    u8 reserved04[0x26];
} GalleryEntry;
typedef struct {
    s8 available;
    u8 reserved01[3];
    void *thumbnail, *separator, *tens, *ones;
    u8 reserved14[0x24];
} GalleryTile;
typedef struct {
    u8 reserved00[0x1c];
    void **models;
} GalleryModelBank;
typedef struct {
    u8 reserved00[0xe];
    s16 count;
    u8 reserved10[6];
    s16 offset;
    u8 reserved18[0x14];
    s16 banner_index;
    u8 reserved2e[0x4e];
    void *banner;
    GalleryTile tiles[8];
    GalleryModelBank *bank;
    u8 *translation;
} GalleryState;
extern u8 D_0046A5B0[];
extern u8 *D_004282F8;
extern s32 D_00428300, D_004282FC, D_00427EB8;
extern void set_resource_translation_context(u8 *, s32);
extern void func_002F8650(GalleryTile *);
extern void *acquire_render_record_node(const void *, f32);
extern void func_002F72A0(GalleryState *, GalleryTile *, const GalleryEntry *);
extern void collect_render_node_graph(void *, s32);

static inline void *acquire_gallery_model(s32 model, GalleryModelBank *bank) { return acquire_render_record_node(bank->models[model], 0.0f); }

void func_002F81B0(GalleryState *state)
{
    GalleryEntry *entry = (GalleryEntry *)(D_0046A5B0 + state->offset * 42 + 0x2b5e6);
    GalleryTile *tile;
    s32 i;
    s16 ones;
    u8 *cursor;
    s16 tens;
    void *banner;
    u8 *translation = state->translation;
    D_004282F8 = translation;
    D_00428300 = 0x4000;
    D_004282FC = 0;
    set_resource_translation_context(translation, 0x4000);
    D_00427EB8 = 0;
    i = 0;
    cursor = (u8 *)state;
    do {
        s32 index = state->offset + i;
        tile = (GalleryTile *)(cursor + 0x80);
        if (index >= state->count) {
            tile->available = -1;
        } else {
            tile->available = 0;
            func_002F8650(tile);
            if (entry->enabled == 0)
                goto next;
            tens = entry->value / 10;
            ones = entry->value - tens * 10;
            {
                s32 model = 15 + entry->kind;
                tile->thumbnail = acquire_render_record_node(state->bank->models[model], 0.0f);
            }
            tile->separator = acquire_render_record_node(state->bank->models[0x73], 0.0f);
            if (tens) {
                tile->tens = acquire_render_record_node(state->bank->models[0x7a + tens], 0.0f);
            } else {
                tile->tens = 0;
            }
            tile->ones = acquire_render_record_node(state->bank->models[0x7a + ones], 0.0f);
            func_002F72A0(state, tile, entry);
        }
    next:
        i++;

        cursor += 0x38;
        entry++;
    } while (i < 8);
    if (state->banner)
        collect_render_node_graph(state->banner, 1);
    if (state->banner_index == -1) {
        banner = 0;
        goto store_banner;
    }
    {
        s32 model = state->banner_index + 0x4b;
        banner = acquire_gallery_model(model, state->bank);
    }
store_banner:
    state->banner = banner;
}
