#include "m2c_prelude.h"
#include "vu_inline.h"
typedef struct Pose { s32 unknown_000; void *names; u8 unknown_008[0x400]; f32 (*matrices)[16]; } Pose;
typedef struct Actor {
    u8 unknown_0000[0x650];
    f32 position[4];
    u8 unknown_0660[0x528];
    Pose *pose;
    u8 unknown_0B8C[0x7C8];
    struct Actor *opponent;
    u8 unknown_1358[0x44C];
    s32 angle;
} Actor;
typedef struct Settings { u8 unknown_00[0x56]; s16 mode; u8 unknown_58[2]; s16 bone_name; } Settings;
typedef struct Task { s32 effect; s32 unknown_04; Actor *actor; u8 unknown_0C[0xC]; Settings *settings; } Task;
extern void *func_0020FD20(s32);
extern void func_00210930(s32, void *, s32);
extern void func_0020FA70(f32 *);
extern f32 normalize_vector3_in_place(f32 *);
extern void func_00210700(s32, const f32 *, s32, u32);
extern void func_0020F100(s64, char *);
extern s32 find_motion_factory_entry(void *, const char *);
extern s32 push_vu_register_state(const void *);
extern s32 pop_vu_register_states(u32);
extern void rotate_loaded_vu_matrix_about_y(s32);
extern void motion_matrix_to_quaternion(f32 *, const f32 *);
extern void write_motion_matrix_from_quaternion(f32 *, const f32 *, const f32 *);
static inline f32 *get_matrix(Task *task, u32 bone)
{
    return task->actor->pose->matrices[bone];
}
void func_0025FE50(Task *task)
{
    f32 direction[4];
    f32 rotation[4];
    char name[16];
    u8 *output = func_0020FD20(task->effect);
    u32 bone;

    switch (task->settings->mode) {
    case 0:
        break;
    case 1:
        func_00210930(task->effect, output + 0x30, 1);
        break;
    case 2:
        func_0020FA70(direction);
        normalize_vector3_in_place(direction);
        func_00210700(task->effect, direction, 1, 4);
        break;
    case 3:
        vu_subtract(direction, task->actor->opponent->position, task->actor->position);
        normalize_vector3_in_place(direction);
        func_00210700(task->effect, direction, 1, 4);
        break;
    case 4:
        func_0020F100(task->settings->bone_name, name);
        bone = find_motion_factory_entry(task->actor->pose->names, name);
        push_vu_register_state(0);
        vu_load_transform(get_matrix(task, bone));
        rotate_loaded_vu_matrix_about_y(task->actor->angle);
        motion_matrix_to_quaternion(rotation, 0);
        pop_vu_register_states(1);
        write_motion_matrix_from_quaternion((f32 *)(output + 0x50), rotation, 0);
        break;
    }
}
