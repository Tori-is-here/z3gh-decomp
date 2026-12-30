#include "m2c_prelude.h"
#include "vu_inline.h"
typedef struct Mode { u8 unknown_00[0x40]; void *first; void *second; void *third; u8 unknown_4C[0x24]; void *record; s32 unknown_74; s32 side; } Mode;
typedef struct Status { u8 unknown_000[0x194]; void *texture; void *palette; s32 flags; s32 value; } Status;
typedef struct Pack { u8 unknown_00[0xC]; s32 number; s32 unknown_10; void *textures[58]; void *palettes[1]; } Pack;
typedef struct Task { u8 *setup; s32 unknown_04[2]; s32 state; } Task;
extern Mode *D_00427A54;
extern Status *D_00427A58;
extern void *D_00427D24;
extern void *D_00542778[];
extern char D_00426600[];
extern u8 *func_00244F20(u32, s32);
extern Pack *func_00248190(s32);
extern void func_00247950(s32);
extern void func_002C60F0(Task *);
extern void *create_ordered_resource_record_for_descriptor(void *, u32, s32);
extern s32 find_motion_factory_entry(void *, const char *);
extern void *create_ordered_resource_record_with_children(void *, u32, s32);
void func_002C6330(Task *task)
{
    Mode *mode = D_00427A54;
    Status *status = D_00427A58;
    s32 color = 0;
    u8 *first = func_00244F20(0, 0);
    u8 *second = func_00244F20(0, 1);
    u8 *third = func_00244F20(0, 2);
    u8 *fourth = func_00244F20(0, 3);

    *(s32 *)(first + 0x24) = 0;
    *(s32 *)(second + 0x24) = 0;
    *(s32 *)(fourth + 0x24) = 0;
    *(s32 *)(third + 0x24) = 0;
    {
        Pack *pack = func_00248190(0);

        status->texture = pack->textures[pack->number];
        pack = func_00248190(0);
        status->palette = pack->palettes[pack->number];
    }
    status->flags = 0x3006000;
    func_00247950(0);
    vu_clear(D_00427D24);
    func_002C60F0(task);
    mode->first = create_ordered_resource_record_for_descriptor(first, 0x400008, 0);
    mode->second = create_ordered_resource_record_for_descriptor(second, 0x400008, 0);
    mode->third = create_ordered_resource_record_for_descriptor(third, 0x400008, 0);
    if (task->state == 14) {
        void *resource;

        mode->side = find_motion_factory_entry(*(void **)(*(u8 **)(task->setup + 0x4C) + 4), D_00426600);
        status->value = (s32)D_00542778[0];
        resource = D_00542778[(s32)(color ? (void *)13 : (void *)12)];
        mode->record = create_ordered_resource_record_with_children(resource, 0x400040, 0);
    }
}
