#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Vector {
    f32 x, y, z, w;
} Vector;

typedef struct Offset {
    f32 x, y;
} Offset;

typedef struct Part {
    struct Part *next;
    u8 unknown_04[8];
    s32 flags;
    s32 texture;
    s32 effect;
    void *geometry;
    void *transform;
    void *object;
    u8 unknown_24[12];
    Vector position;
} Part;

typedef struct Cell {
    Vector position;
    f32 radius;
    void *geometry;
    s32 is_drawn;
    s32 unknown_1C;
    Part *parts;
    u8 unknown_24[0x4C];
    s32 unknown_70;
    u8 unknown_74[12];
} Cell;

typedef struct Entry {
    Vector position;
    s32 depth;
    Cell *cell;
    void *geometry;
    s32 unknown_1C;
} Entry;

typedef struct Projection {
    u8 unknown_00[0x24];
    f32 distance, scale;
    u8 unknown_2C[0x34];
} Projection;

typedef struct Scene {
    u8 unknown_0000[0x274];
    u8 *textures[3];
    u8 unknown_0280[0x1838];
    Offset offsets[5];
    s8 size;
    u8 unknown_1AE1[15];
    Cell cells[6][6];
    Entry entries[128];
} Scene;

extern Scene *g_mode_reset_word_00428454;
extern f32 g_mode_vu_render_state_context_003A7000[];
extern f32 D_0044AAB8[], D_0044AABC[], D_0044AAC0[], D_0044AAC4[];
extern f32 D_0044AAF8[], D_0044AAFC[], D_0044AB00[], D_0044AB04[];
extern void configure_view_projection_state(Projection *, f32, f32);
extern void copy_masked_effect_rows_from_block(void *);
extern void copy_vu_matrix_stack_top_or_load(void *);
extern void fill_default_view_projection_parameters(Projection *);
extern void func_0012FD00(void);
extern f32 func_00134A50(void *, f32);
extern void func_0013EA90(void *);
extern s32 is_transform_position_rejected_by_bounds(void *, Vector *, f32);
extern void pop_vu_register_states(s32);
extern void process_resource_transform_object(void *);
extern void process_transform_matrix_descriptor(void *);
extern void push_vu_register_state(s32);
extern void set_resource_translation_context(u8 *, s32);
extern void store_effect_template_block_index(u32);
extern void transform_four_vectors_with_two_global_matrices(const void *);

static inline void set_part_scroll(Offset *offsets)
{
    D_0044AAB8[0] = offsets[4].x;
    D_0044AAF8[0] = offsets[4].y;
    D_0044AAC0[0] = offsets[2].x;
    D_0044AB00[0] = offsets[2].y;
    D_0044AAC4[0] = offsets[3].x;
    D_0044AB04[0] = offsets[3].y;
}

static inline void set_scroll(Offset *offsets)
{
    D_0044AAB8[0] = offsets[0].x;
    D_0044AAF8[0] = offsets[0].y;
    D_0044AABC[0] = offsets[1].x;
    D_0044AAFC[0] = offsets[1].y;
    D_0044AAC0[0] = offsets[2].x;
    D_0044AB00[0] = offsets[2].y;
    D_0044AAC4[0] = offsets[3].x;
    D_0044AB04[0] = offsets[3].y;
}

static inline void copy_entry(Entry *entry, Entry *source)
{
    entry->position = source->position;
    entry->depth = source->depth;
    entry->cell = source->cell;
    entry->geometry = source->geometry;
    entry->unknown_1C = source->unknown_1C;
}

static inline void swap_entries(Entry *first, Entry *second)
{
    Entry entry;

    copy_entry(&entry, first);
    copy_entry(first, second);
    copy_entry(second, &entry);
}

void func_002954B0(void)
{
    s32 left;
    f32 span;
    f32 matrix[4][4];
    Vector position;
    Part *part;
    Offset *scroll;
    Cell *cell;
    Entry *first;
    Vector screen;
    s32 j;
    s32 size;
    s32 number;
    Entry *best;
    s32 count;
    Entry *entry;
    Vector camera;
    s32 best_depth;
    s32 i;
    Projection projection;
    Entry *other;

    count = 0;
    entry = g_mode_reset_word_00428454->entries;
    push_vu_register_state(0);
    vu_store_transform(matrix);
    camera.x = matrix[3][0];
    camera.y = matrix[3][1];
    camera.z = matrix[3][2];
    camera.w = matrix[3][3];
    fill_default_view_projection_parameters(&projection);
    projection.scale = func_00134A50(NULL, 4000.0f);
    projection.distance = 4000.0f;
    configure_view_projection_state(&projection, 0.0f, 0.0f);
    transform_four_vectors_with_two_global_matrices(g_mode_vu_render_state_context_003A7000);
    size = g_mode_reset_word_00428454->size;
    span = 4000.0f * (f32)size;
    {
        Offset shifts[9] = {{0.0f, 0.0f},   {-span, 0.0f}, {span, 0.0f},  {0.0f, -span}, {0.0f, span},
                            {-span, -span}, {-span, span}, {span, -span}, {span, span}};

        cell = g_mode_reset_word_00428454->cells[0];
        for (i = 0; i < size * size; i++, cell++) {
            position.x = cell->position.x;
            position.y = cell->position.y;
            position.z = cell->position.z;
            position.w = cell->position.w;
            cell->is_drawn = 0;
            if (count >= 128)
                break;
            for (j = 0; j < 9; j++) {
                f32 depth;

                position.x += shifts[j].x;
                position.z += shifts[j].y;
                vu_transform_point(entry, &position);
                depth = entry->position.z;
                screen.x = entry->position.x;
                screen.y = entry->position.y;
                screen.z = entry->position.z;
                screen.w = entry->position.w;
                screen.z = -depth;
                if (!(depth < -9000.0f) &&
                    !is_transform_position_rejected_by_bounds(NULL, &screen, cell->radius)) {
                    entry->depth = 100.0f * depth;
                    entry->cell = cell;
                    entry->geometry = cell->geometry;
                    entry->unknown_1C = cell->unknown_70;
                    entry++;
                    count++;
                    if (count >= 128)
                        break;
                }
                position.x -= shifts[j].x;
                position.z -= shifts[j].y;
            }
            if (i % size == size - 1)
                cell += 6 - size;
        }
    }
    first = g_mode_reset_word_00428454->entries;
    left = count - 1;
    while (left > 0) {
        best_depth = first->depth;
        number = left;
        best = first;
        other = first + 1;
        left--;
        do {
            number--;
            if (best_depth < other->depth) {
                best_depth = other->depth;
                best = other;
            }
            other++;
        } while (number != 0);
        swap_entries(first, best);
        first++;
    }
    scroll = g_mode_reset_word_00428454->offsets;
    entry = g_mode_reset_word_00428454->entries;
    for (i = 0; i < count; i++) {
        if (!entry->cell->is_drawn) {
            set_part_scroll(scroll);
            vu_load_position(entry);
            set_resource_translation_context(g_mode_reset_word_00428454->textures[2], 0x420000);
            func_0013EA90(entry->geometry);
            part = entry->cell->parts;
            push_vu_register_state(0);
            for (; part != NULL; part = part->next) {
                if (part->flags & 1) {
                    set_resource_translation_context(g_mode_reset_word_00428454->textures[part->texture],
                                                     (part->texture << 16) + 0x400000);
                    vu_translate(&part->position);
                    if (part->effect != -1) {
                        store_effect_template_block_index(part->effect);
                        copy_masked_effect_rows_from_block(NULL);
                    }
                    if (part->geometry != NULL)
                        func_0013EA90(part->geometry);
                    if (part->transform != NULL)
                        process_transform_matrix_descriptor(part->transform);
                    if (part->object != NULL)
                        process_resource_transform_object(part->object);
                    if (part->effect != -1)
                        set_part_scroll(scroll);
                    copy_vu_matrix_stack_top_or_load(NULL);
                }
            }
            pop_vu_register_states(1);
            entry->cell->is_drawn = 1;
        }
        entry++;
    }
    func_0012FD00();
    pop_vu_register_states(1);
    set_scroll(scroll);
}
