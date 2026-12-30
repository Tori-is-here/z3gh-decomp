#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Vector {
    f32 v[4];
} Vector;
typedef struct Record {
    Vector position;
    Vector offset;
    u8 unknown_0020[0x20];
    f32 matrix[16];
    u8 unknown_0080[0x20B8];
    f32 distance;
    u8 unknown_213C[4];
} Record;
typedef struct Camera {
    Vector position;
    Vector target;
} Camera;
typedef struct Scene {
    u8 unknown_000[0x264];
    Camera *camera;
} Scene;
extern Record D_0051E750[];
extern Scene *g_render_data_base;
extern f32 normalize_vector3_in_place(void *);
extern void scale_vector4(f32, void *, const void *);
extern void save_vu_matrix_and_load_optional(const void *);
/* Places a record at its distance along the camera's line of sight. */
void func_00210DF0(u32 index)
{
    Vector direction;
    Record *record = &D_0051E750[index];
    Vector position;
    Vector *result;
    Camera *camera;
    Vector difference;
    Vector *vector;

    vu_subtract(&difference, &g_render_data_base->camera->target, &g_render_data_base->camera->position);
    vu_copy(&direction, &difference);
    vector = &direction;
    normalize_vector3_in_place(vector);
    scale_vector4(record->distance, vector, vector);
    camera = g_render_data_base->camera;
    result = &position;
    vu_add(result, &camera->position, vector);
    vu_add(&position, &position, &record->offset);
    vector = &position;
    vu_copy(&record->position, vector);
    save_vu_matrix_and_load_optional(record->matrix);
    vu_load_position(&position);
    vu_store_transform(record->matrix);
    vu_restore_transform();
}
