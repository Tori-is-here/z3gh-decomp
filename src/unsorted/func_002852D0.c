#include "m2c_prelude.h"

typedef struct Panel {
    s32 records[2];
    u8 unknown_08[0x34];
    s8 unknown_3C;
    s8 unknown_3D;
    s32 unknown_40;
    s32 unknown_44;
} Panel;

typedef struct Setup {
    s32 unknown_00;
    s8 side;
    s8 mode;
    Panel *panel;
} Setup;

typedef struct Task {
    u8 unknown_00[0x30];
    Setup setup;
} Task;

extern s8 D_0046A5CC[];
extern u8 D_00543C28[], D_00543C2A[], D_00543C2C[], D_00543C2D[], D_00543C32[], D_00543C33[], D_00543C34[],
    D_00543C35[];
extern void func_002828A0(s32);
extern s32 func_00283360(u8, u8, u8, s32, u8, u8, u8, u8);
extern void func_00283F00(Panel *);
extern void func_00294360(void);
extern s32 func_002943F0(s32, s32, s32, s32, s32, s32, s32, s32, s64);

static inline u8 get_model(s32 index)
{
    return D_00543C28[index];
}

static inline s32 create_record(s32 c, u8 side, s32 a, u8 kind, u8 d, u8 e, u8 flag)
{
    return func_00283360(side, kind | 0x80, flag, -1, a, c, d, e);
}

void func_002852D0(Task *task)
{
    Setup *setup = &task->setup;
    Panel *panel = setup->panel;
    u8 first_kind;
    u8 second_kind;
    u8 first_flag;
    u8 second_flag;
    u8 side;

    switch (setup->mode) {
    case 0:
        first_kind = 2;
        second_kind = 11;
        first_flag = 1;
        second_flag = 0;
        D_0046A5CC[0] = 1;
        break;
    case 1:
        first_kind = 2;
        second_kind = 5;
        first_flag = 1;
        second_flag = 2;
        D_0046A5CC[0] = 0;
        break;
    case 2:
        first_kind = 12;
        second_kind = 5;
        first_flag = 0;
        second_flag = 2;
        D_0046A5CC[0] = 2;
        break;
    case 3:
        first_kind = 6;
        second_kind = 15;
        first_flag = 0;
        second_flag = 0;
        D_0046A5CC[0] = 3;
        break;
    }
    switch (setup->side) {
    case 0:
        side = 2;
        break;
    case 1:
        side = 4;
        break;
    }
    func_002828A0(0);
    panel->records[0] = create_record(D_00543C2C[0], side, get_model(0), first_kind, D_00543C32[0],
                                      D_00543C34[0], first_flag);
    panel->records[1] = create_record(D_00543C2D[0], side, get_model(2), second_kind, D_00543C33[0],
                                      D_00543C35[0], second_flag);
    func_00283F00(panel);
    func_00294360();
    func_002943F0(6, 0, 0, 0, 0, 0, 0, 0, 31);
    panel->unknown_3D = 1;
    panel->unknown_3C = 0;
    panel->unknown_44 = 0;
}
