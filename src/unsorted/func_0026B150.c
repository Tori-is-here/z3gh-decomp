#include "m2c_prelude.h"

typedef struct {
    s32 unknown_00[4];
    u8 unknown_10[0x7C];
    s32 unknown_8C;
    s32 unknown_90;
    s16 unknown_94;
    u8 selected;
    u8 count;
    u8 extended;
    u8 unknown_99;
    s32 unknown_9C;
    u8 unknown_A0[0xC];
} Menu;

typedef struct {
    Menu *menu;
    s32 unknown_04;
} MenuTask;

typedef struct {
    u8 unknown_00[0x30];
    MenuTask work;
} Task;

typedef struct {
    u8 unknown_00[0x10];
    Task *task;
} Owner;

extern Owner *D_00428384;
extern const char D_004229B0[];
extern const char D_004229C0[];

extern void func_0026AF00(void);
extern Task *register_tcb(void (*callback)(void), s32, s32, s32, s32, const char *name);
extern void *allocate_pool_block(s32 size, s32, const char *file, s32 line);
extern s32 func_002C8670(s32, s32, s32, s32);
extern void set_global_flag_001F35C0(void);
extern void func_002EB0F0(void);

void func_0026B150(u8 selected, u8 extended)
{
    Owner *owner = D_00428384;
    Task *task;
    MenuTask *work;
    Menu *menu;
    s32 kind;

    owner->task = task = register_tcb(func_0026AF00, 0, 0x1001, 8, 2, D_004229B0);
    work = &task->work;
    work->unknown_04 = 10;
    work->menu = menu = allocate_pool_block(sizeof(Menu), 0, D_004229C0, 0xE2);
    menu->unknown_00[0] = 0;
    menu->unknown_00[1] = 0;
    menu->unknown_00[2] = 0;
    menu->unknown_00[3] = 0;
    menu->unknown_8C = 0;
    menu->unknown_94 = 1;
    menu->extended = extended;
    menu->selected = selected;
    menu->count = menu->extended != 0 ? 7 : 6;
    if (menu->selected >= menu->count) {
        menu->selected = 0;
    }
    kind = menu->extended != 0 ? 0x32 : 0x52;
    menu->unknown_99 = kind;
    menu->unknown_9C = 0;
    menu->unknown_90 = func_002C8670(0x107CA, 0x2000, 0, kind);
    set_global_flag_001F35C0();
    func_002EB0F0();
}
