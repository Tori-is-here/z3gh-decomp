#include "m2c_prelude.h"

typedef struct TextureUse {
    s32 texture, entry;
    s32 unknown_08, unknown_0C;
} TextureUse;

typedef struct Material {
    s32 unknown_00, count;
    TextureUse *uses;
} Material;

typedef struct Materials {
    u8 unknown_00[8];
    Material **items;
} Materials;

typedef struct TextureFlags {
    s32 flags;
    s32 kind;
} TextureFlags;

typedef struct Texture {
    u8 unknown_00[0xC];
    TextureFlags **entries;
} Texture;

typedef struct Textures {
    u8 unknown_00[8];
    Texture **items;
} Textures;

extern Textures *D_004D27C4[];
extern Materials *D_004D27C8[];
extern s32 collision_dispatch_flag_8(void);
extern void dispatch_collision_action_sequence(void *, s32, s32);
extern void clear_collision_dispatch_pending(void);
extern void clear_collision_dispatch_flag_8(void);
extern void clear_collision_state_bit_4(void);
extern void clear_collision_state_bit_2(void);

static inline s32 has_surface(s32 index, s32 flag, Texture **items)
{
    Material *list = D_004D27C8[0]->items[index];
    s32 count = list->count;
    s32 i;

    for (i = 0; i < count; i++) {
        TextureUse *use = &list->uses[i];

        if (!!(items[use->texture]->entries[use->entry]->flags & flag))
            return 1;
    }
    return 0;
}

s32 func_002002E0(s32 index, void *query, s32 *sound)
{
    s32 result = 1;
    s32 i;
    Material *material;
    s32 flags;
    TextureUse *use;
    TextureFlags *entry;
    s32 kind, number;
    Texture **items;
    Texture *texture;
    TextureFlags **entries;

    flags = 0;
    material = D_004D27C8[0]->items[index];
    if (sound == NULL) {
        for (i = 0; i < material->count; i++) {
            use = &material->uses[i];
            items = D_004D27C4[0]->items;
            entries = items[use->texture]->entries;
            entry = entries[use->entry];
            if (entry->flags & 1) {
                switch (use->texture) {
                case 0:
                    if (entry->kind == 0)
                        result = 0;
                    if (entry->kind > 0) {
                        s32 type = 0;

                        if (has_surface(index, 8, items))
                            type = 2;
                        dispatch_collision_action_sequence(query, entry->kind - 1, type);
                        flags = (flags & ~2) | 2;
                    }
                    break;
                }
            }
        }
    } else {
        result = 0;
        for (i = 0; i < material->count; i++) {
            use = &material->uses[i];
            entries = D_004D27C4[0]->items[use->texture]->entries;
            entry = entries[use->entry];
            if (entry->flags & 1) {
                if (use->texture == 1) {
                    kind = entry->kind;
                    if (kind > 0 && collision_dispatch_flag_8())
                        *sound = kind - 1;
                }
            }
        }
    }
    if (flags & 2)
        clear_collision_dispatch_pending();
    if (flags & 8)
        clear_collision_dispatch_flag_8();
    if (flags & 0x10)
        clear_collision_state_bit_4();
    if (flags & 4)
        clear_collision_state_bit_2();
    return result;
}
