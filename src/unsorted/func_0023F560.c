#include "m2c_prelude.h"

typedef struct Group {
    u8 unknown_00[0x30];
    void *first[8];
    void *second[8];
} Group;

typedef struct Groups {
    u8 unknown_000[0x3A0];
    Group groups[1];
} Groups;

typedef struct Work {
    u8 unknown_0000[0x10D2];
    s16 mode;
} Work;

typedef struct Status {
    u8 unknown_00[0x4C];
    u16 flags;
} Status;

extern Work *D_00427A04;
extern Groups D_00541CE0;
extern s32 func_0021EA20(s32);
extern Status *func_0021EA50(s32);
extern s32 func_0021E7B0(u32);
extern void set_render_dispatch_mode(s32);
extern void collect_and_render_records_for_node(void *);
extern void render_record_if_active(void *);

void func_0023F560(s32 side)
{
    Work *work = D_00427A04;
    Status *status = func_0021EA50(func_0021EA20(side));
    s32 flags[6] = {0x1, 0x8, 0x30, 0xc0, 0x100, 0x200};

    if (func_0021E7B0(0x80000000) == 0)
        return;
    if (work->mode != 0 && work->mode != 1)
        return;
    {
        Group *group = &D_00541CE0.groups[side];
        s32 i;

        set_render_dispatch_mode(0);
        for (i = 0; i < 8; i++)
            collect_and_render_records_for_node(group->first[i]);
        for (i = 0; i < 6; i++) {
            if (status->flags & flags[i])
                render_record_if_active(group->second[i]);
        }
    }
}
