#include "m2c_prelude.h"
#include "vu_inline.h"
typedef struct Trail { u8 unknown_00[0x6C]; u8 *scene; s32 count; void *starts[8]; void *ends[8]; } Trail;
extern u8 *D_00427D24, *D_00427A54;
extern s32 D_0040F350[][2];
extern Trail *func_00244F20(u32, s32);
extern void func_001CA7A0(u8 *, s32, f32 *);
extern void save_vu_matrix_and_load_optional(void *);
static inline void joint_position(void *position, u8 *character, s32 joint)
{
    f32 matrix[4][4];
    func_001CA7A0(character, joint, matrix[0]);
    save_vu_matrix_and_load_optional(matrix);
    vu_store_position(position);
    vu_restore_transform();
}
void func_002C60F0(u8 **task)
{
    u8 *scene = D_00427A54;
    Trail *first = func_00244F20(0, 0);
    Trail *second = func_00244F20(0, 1);
    Trail *third = func_00244F20(0, 2);
    Trail *fourth = func_00244F20(0, 3);
    s32 i;
    *(u8 **)(scene + 0x20) = D_00427D24;
    first->scene = second->scene = third->scene = fourth->scene = D_00427D24;
    first->count = second->count = third->count = fourth->count = 5;
    for (i = 0; i < first->count; i++) {
        s32 joint = D_0040F350[i][0];
        if (*(s32 *)(D_00427D24 + 0x1C0) & 1) {
            if (i == 5)
                joint = 4;
            if (i == 6)
                joint = 5;
        }
        joint_position(D_00427D24 + i * 16 + 0x30, *task, joint);
        first->starts[i] = second->starts[i] = third->starts[i] = fourth->starts[i] = D_00427D24 + i * 16 + 0x30;
        joint = D_0040F350[i][1];
        if (*(s32 *)(D_00427D24 + 0x1C0) & 1) {
            if (i == 5)
                joint = 6;
            if (i == 6)
                joint = 7;
        }
        joint_position(D_00427D24 + i * 16 + 0x80, *task, joint);
        first->ends[i] = second->ends[i] = third->ends[i] = fourth->ends[i] = D_00427D24 + i * 16 + 0x80;
    }
}
