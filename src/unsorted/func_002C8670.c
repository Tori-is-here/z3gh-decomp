#include "m2c_prelude.h"
#include "vector4.h"
#include "vu_inline.h"
typedef struct Position { f32 x; f32 y; f32 z; f32 w; } Position;
typedef struct Picture { void *request; s32 file; s16 step; s32 values[3]; f32 scale_x; f32 scale_y; Vector4 position; Vector4 color; } Picture;
typedef struct Task { u8 unknown_00[0x30]; Picture picture; } Task;
extern void func_002C8400();
extern const char D_00426628[];
extern Task *register_tcb(void *, void *, u32, u32, u32, const char *);
extern void *queue_file_read_by_id(s32, u8 *, s32);
Task *func_002C8670(s32 file, s16 priority, Position *position)
{
    Position origin = {0.0f, 0.0f, 0.0f, 1.0f};
    Vector4 color = {1.0f, 1.0f, 1.0f, 1.0f};
    Task *task = register_tcb(func_002C8400, 0, priority, 8, 2, D_00426628);
    Picture *picture = &task->picture;
    memset(picture, 0, sizeof(Picture));
    if (position == 0)
        position = &origin;
    vu_copy(&picture->position, position);
    picture->position.position.w = 1.0f;
    vu_copy(&picture->color, &color);
    picture->request = queue_file_read_by_id(file, 0, 0);
    picture->step = 0;
    picture->scale_x = 1.0f;
    picture->scale_y = 1.0f;
    picture->values[0] = -1;
    picture->values[1] = -1;
    picture->values[2] = -1;
    return task;
}
