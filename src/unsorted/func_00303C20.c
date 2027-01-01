#include "m2c_prelude.h"

/* Builds the visible entries of a list menu after releasing the old ones. */
typedef struct Item {
    s16 is_used;
    s8 kind;
    void *panel;
    void *icon;
    s8 number;
    s8 entry_kind;
    s16 unknown_0E;
    s32 value;
    u8 unknown_14[8];
} Item;

typedef struct Entry {
    u8 unknown_00[2];
    s16 kind;
    s32 value;
} Entry;

typedef struct Resources {
    u8 unknown_00[0x1C];
    void **timelines;
} Resources;

typedef struct Menu {
    Resources *resources;
    void *textures;
    u8 unknown_08;
    s8 cursor;
    u8 unknown_0A[2];
    s8 count;
    u16 texture_flags;
    u8 unknown_10[0x1C];
    Item items[39];
    Entry entries[39];
} Menu;

extern s32 g_mode_render_context_reset_word_00427EB8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern void *D_004282F8;
extern void *acquire_render_record_node(void *, f32);
extern void collect_render_node_graph(void *, s32);
extern void func_003037C0(Item *, s8);
extern void set_resource_translation_context(void *, s32);

static inline void use_textures(void *textures, s32 flags)
{
    D_004282F8 = textures;
    D_004282FC = 0;
    D_00428300 = flags;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

static inline void *get_timeline(Menu *menu, s32 index)
{
    return menu->resources->timelines[index];
}

static inline void create_panel(Menu *menu, Item *item, s8 kind)
{
    item->panel = acquire_render_record_node(get_timeline(menu, 61 + kind), 0.0f);
}

static inline void show_item(Menu *menu, Item *item, s8 kind, s32 number)
{
    item->is_used = 1;
    if (item->panel == NULL)
        create_panel(menu, item, kind);
    if (item->icon == NULL)
        item->icon = acquire_render_record_node(get_timeline(menu, 144), 0.0f);
    item->number = number;
}

static inline void set_entry_kind(Item *item, s32 kind)
{
    item->entry_kind = kind;
}

void func_00303C20(Menu *menu)
{
    Item *item;
    s32 j;
    Entry *entry;
    s32 i;

    for (i = 0; i < 39; i++) {
        Item *item = &menu->items[i];

        if (item->panel != NULL) {
            collect_render_node_graph(item->panel, 1);
            item->panel = NULL;
        }
        if (item->icon != NULL) {
            collect_render_node_graph(item->icon, 1);
            item->icon = NULL;
        }
    }
    use_textures(menu->textures, menu->texture_flags);
    for (j = 0; j < menu->count; j++) {
        entry = &menu->entries[j];
        item = &menu->items[j];
        show_item(menu, item, item->kind, j);
        item->unknown_0E = 0;
        item->value = entry->value;
        set_entry_kind(item, entry->kind);
        func_003037C0(item, menu->cursor);
    }
}
