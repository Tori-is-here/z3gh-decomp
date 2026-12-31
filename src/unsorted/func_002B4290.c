#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Matrix {
    f32 values[16];
} Matrix;

typedef struct MotionInfo {
    s32 unknown_00;
    s32 unknown_04;
    s32 length;
    s32 unknown_0C;
} MotionInfo;

typedef struct MotionFile {
    u8 unknown_00[0x14];
    MotionInfo *motions;
} MotionFile;

typedef struct Camera {
    s32 is_active;
    MotionFile *file;
    s32 motion;
    f32 frame;
    f32 step;
    s32 repeats;
    u8 unknown_18[8];
    Matrix view;
    Matrix world;
    f32 unknown_A0;
    f32 unknown_A4;
    u8 unknown_A8[8];
} Camera;

typedef struct Request {
    s32 slot;
    s32 unknown_04;
    s32 unknown_08;
    s32 mode;
} Request;

typedef struct Player {
    Request *request;
    u8 unknown_04[0xC];
    s32 is_playing;
} Player;

typedef struct Target {
    u8 unknown_00[8];
    s32 index;
} Target;

typedef struct Event {
    u8 unknown_00[0x2C];
    Target *target;
} Event;

typedef struct Row {
    f32 x, y, z, w;
} Row;

typedef struct Projection {
    f32 left, top, near, far;
    Row rows[5];
} Projection;

typedef struct Bytes {
    u8 values[0x50];
} Bytes;

extern Camera D_00570850[][2];
extern Matrix D_005715B0;
extern Projection D_005715F0;
extern void func_0012EB40(Matrix *, MotionFile *, f32, s32);
extern void save_vu_matrix_and_load_optional(void *);
extern void func_001327B0(Projection *, s32, f32, f32);
extern void compute_projection_scale_and_apply_view(f32, Projection *, Matrix *);
extern void configure_view_projection_state(Projection *, f32, f32);
extern void transform_four_vectors_with_two_global_matrices(void *);
extern void *memcpy(void *, const void *, u32);

static inline Camera *get_camera(s32 slot, s32 index)
{
    return &D_00570850[slot][index];
}

static inline void apply_camera(Camera *camera)
{
    Row rows[5];
    Row size;
    Matrix *world;

    func_0012EB40(&camera->view, camera->file, camera->frame, camera->motion);
    save_vu_matrix_and_load_optional(0);
    size.x = D_005715F0.left;
    size.y = D_005715F0.top;
    size.z = D_005715F0.near;
    size.w = D_005715F0.far;
    rows[0].x = D_005715F0.rows[0].x;
    rows[0].y = D_005715F0.rows[0].y;
    rows[0].z = D_005715F0.rows[0].z;
    rows[0].w = D_005715F0.rows[0].w;
    rows[1].x = D_005715F0.rows[1].x;
    rows[1].y = D_005715F0.rows[1].y;
    rows[1].z = D_005715F0.rows[1].z;
    rows[1].w = D_005715F0.rows[1].w;
    rows[2].x = D_005715F0.rows[2].x;
    rows[2].y = D_005715F0.rows[2].y;
    rows[2].z = D_005715F0.rows[2].z;
    rows[2].w = D_005715F0.rows[2].w;
    rows[3].x = D_005715F0.rows[3].x;
    rows[3].y = D_005715F0.rows[3].y;
    rows[3].z = D_005715F0.rows[3].z;
    rows[3].w = D_005715F0.rows[3].w;
    rows[4].x = D_005715F0.rows[4].x;
    rows[4].y = D_005715F0.rows[4].y;
    rows[4].z = D_005715F0.rows[4].z;
    rows[4].w = D_005715F0.rows[4].w;
    func_001327B0(&D_005715F0, 0, camera->unknown_A0, camera->unknown_A4);
    compute_projection_scale_and_apply_view(480.0f, &D_005715F0, &camera->view);
    configure_view_projection_state(&D_005715F0, 0.0f, 0.0f);
    transform_four_vectors_with_two_global_matrices(0);
    world = &camera->world;
    vu_store_transform(&camera->world);
    memcpy(&D_005715B0, world, sizeof(Matrix));
    D_005715F0.left = size.x;
    D_005715F0.top = size.y;
    D_005715F0.near = size.z;
    D_005715F0.far = size.w;
    vu_restore_transform();
    *(Bytes *)D_005715F0.rows = *(Bytes *)rows;
}

s32 func_002B4290(Player *player, Event *event)
{
    Camera *camera = get_camera(player->request->slot, event->target->index);
    f32 length;

    if (camera->is_active == 0) {
        player->is_playing = 0;
        return 1;
    }
    length = camera->file->motions[camera->motion].length;
    if (player->request->mode != 3) {
        camera->frame += camera->step;
        if (camera->repeats == 1) {
            f32 last = length - 1.0f;
            if (camera->frame > last) {
                camera->frame -= last;
                camera->repeats--;
                player->is_playing = 0;
                return 1;
            }
            if (camera->frame < 0.0f) {
                camera->frame += last;
                camera->repeats--;
                player->is_playing = 0;
                return 1;
            }
        } else if (camera->frame > length - 1.0f) {
            camera->frame -= length;
            if (camera->frame < 0.0f)
                camera->frame = 0.0f;
            if (camera->repeats != -1) {
                camera->repeats--;
                if (camera->repeats <= 0) {
                    player->is_playing = 0;
                    return 1;
                }
            }
        } else if (camera->frame < 0.0f) {
            camera->frame += length;
            if (camera->frame > length - 1.0f)
                camera->frame = length - 1.0f;
            if (camera->repeats != -1) {
                camera->repeats--;
                if (camera->repeats <= 0) {
                    player->is_playing = 0;
                    return 1;
                }
            }
        }
    }
    apply_camera(camera);
    return 3;
}
