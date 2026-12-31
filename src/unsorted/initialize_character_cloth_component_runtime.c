#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Matrix {
    f32 m[16];
} Matrix;

typedef struct Model {
    u8 unknown_000[0x408];
    Matrix *matrices;
} Model;

typedef struct Vertex {
    f32 position[4];
    u8 unknown_10[0x60];
    u32 flags;
    u8 unknown_74[0xC];
} Vertex;

typedef struct Grid {
    u8 unknown_00[0x54];
    Vertex *vertices;
    u8 unknown_58[0x14];
    s16 columns, rows;
} Grid;

typedef struct Sample {
    u8 unknown_00[0x38];
    s32 matrix;
    u8 unknown_3C[4];
} Sample;

typedef struct Slot {
    s32 matrix;
    Vertex *vertex;
} Slot;

typedef struct Source {
    u8 unknown_00[6];
    s16 column_count;
    s32 row_count;
    u8 unknown_0C[0x14];
    f32 lengths[8];
    char slot_names[8][0x10];
    char sample_names[1][0x20];
} Source;

typedef struct Cloth {
    Grid *grid;
    Sample *samples;
    Slot slots[8];
    s32 slot_count;
    s32 center;
    u8 unknown_50[4];
    s32 left;
    Vertex *left_vertex;
    s32 right;
    Vertex *right_vertex;
    s32 sample_count;
    Source *source;
    Model *model;
    void *context;
} Cloth;

extern const char *const D_00402FF0[];
extern void *allocate_16byte_aligned_block(s32);
extern void map_motion_factory_names_to_indices(s16 *, s32, void *, const char *const *);
extern void push_vu_register_state(void *);
extern void pop_vu_register_states(s32);
extern void transform_vectors_with_vu_matrix(void *);
extern void copy_vu_matrix_stack_top_or_load(void *);
extern void save_vu_matrix_and_load_optional(void *);
extern void func_001D2AE0(Grid *);

static inline void map_slots(Cloth *cloth)
{
    s16 *indices = allocate_16byte_aligned_block(cloth->slot_count * 2);
    const char **names = allocate_16byte_aligned_block(cloth->slot_count * 4);
    s32 i;
    s32 j;
    for (i = 0; i < cloth->slot_count; i++)
        names[i] = cloth->source->slot_names[i];
    map_motion_factory_names_to_indices(indices, cloth->slot_count, cloth->model, names);
    for (j = 0; j < cloth->slot_count; j++) {
        cloth->slots[j].matrix = indices[j];
        cloth->slots[j].vertex = &cloth->grid->vertices[j];
        cloth->slots[j].vertex->flags |= 1;
    }
}

static inline void map_mantle(Cloth *cloth)
{
    s16 *indices = allocate_16byte_aligned_block(6);
    map_motion_factory_names_to_indices(indices, 3, cloth->model, D_00402FF0);
    cloth->center = indices[0];
    cloth->left = indices[1];
    cloth->right = indices[2];
    cloth->left_vertex = &cloth->grid->vertices[cloth->grid->columns * (cloth->grid->rows - 1)];
    cloth->right_vertex = &cloth->grid->vertices[cloth->grid->columns * cloth->grid->rows - 1];
}

static inline void map_samples(Cloth *cloth)
{
    s16 *indices = allocate_16byte_aligned_block(cloth->sample_count * 2);
    const char **names = allocate_16byte_aligned_block(cloth->sample_count * 4);
    s32 i;
    s32 j;
    for (i = 0; i < cloth->sample_count; i++)
        names[i] = cloth->source->sample_names[i];
    map_motion_factory_names_to_indices(indices, cloth->sample_count, cloth->model, names);
    for (j = 0; j < cloth->sample_count; j++)
        cloth->samples[j].matrix = indices[j];
}

static inline void place_slots(Cloth *cloth)
{
    Model *model = cloth->model;
    s32 i;
    push_vu_register_state(0);
    for (i = 0; i < cloth->slot_count; i++) {
        transform_vectors_with_vu_matrix(&model->matrices[cloth->slots[i].matrix]);
        vu_store_position(cloth->slots[i].vertex);
        copy_vu_matrix_stack_top_or_load(0);
    }
    pop_vu_register_states(1);
}

static inline void transform(void *a, void *dst)
{
    asm volatile {
        lqc2 vf1, 0(a)
        vmulax.xyzw ACC, vf28, vf1x
        vmadday.xyzw ACC, vf29, vf1y
        vmaddz.xyz vf1, vf30, vf1z
        sqc2 vf1, 0(dst)
    }
}

static inline void place_rows(Cloth *cloth)
{
    f32 offset[4];
    f32 moved[4];
    s32 columns, rows;
    s32 i, j;
    save_vu_matrix_and_load_optional(0);
    columns = cloth->source->column_count;
    rows = cloth->source->row_count;
    for (i = 0; i < columns; i++) {
        vu_clear(offset);
        for (j = 1; j < rows; j++) {
            Grid *grid;
            offset[0] = 0.0f;
            offset[1] = 0.0f;
            offset[2] = cloth->source->lengths[j];
            offset[3] = 1.0f;
            transform(offset, moved);
            grid = cloth->grid;
            vu_add(&grid->vertices[i + grid->columns * j], &grid->vertices[i + grid->columns * (j - 1)],
                   moved);
        }
    }
    vu_restore_transform();
}

void initialize_character_cloth_component_runtime(Cloth *cloth, Model *model, void *context)
{
    if (cloth == 0 || model == 0 || context == 0)
        return;
    cloth->model = model;
    cloth->context = context;
    map_slots(cloth);
    map_mantle(cloth);
    map_samples(cloth);
    place_slots(cloth);
    place_rows(cloth);
    func_001D2AE0(cloth->grid);
}
