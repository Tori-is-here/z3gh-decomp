#include "m2c_prelude.h"
#include <stdint.h>

typedef struct MenuLoadTask {
    u8 pad[0x1C];
    uintptr_t callback_address;
} MenuLoadTask;

typedef struct MenuLoadScene {
    u8 pad00[0x50];
    s32 profile_mode;
    u8 pad054[0x9C];
    s32 command_0F0;
    u8 pad0f4[4];
    s32 tick_0F8;
    u8 pad0fc[0x8C];
    s32 track_tick;
    u8 pad18c[4];
    s32 track_logo;
    u8 pad194[0x2C];
    s32 track_state;
    u8 pad1c4[0x4C];
    s32 command_210;
    u8 pad214[4];
    s32 tick_218;
    u8 pad21c[0x24];
    s32 flag_240;
    u8 pad244[4];
    s32 tick_248;
    u8 pad24c[4];
    s32 flag_250;
    u8 pad254[0x1C];
    u8 *active_profile;
} MenuLoadScene;

extern u8 *D_0042838C;
#define MENU_STATE ((MenuLoadScene *)D_0042838C)

extern void func_0026D430(void), func_0026D5A0(void);
extern s32 func_002ED7B0(void);
extern void func_001F2300(u8 *, s32);
extern void release_pool_block(void *);
extern void func_0026F670(u8 *);
extern s32 func_002943F0(s32, s32, s32, s32, s32, s32, s32, void *, s32);

void func_0026DEA0(void *task_bytes)
{
    MenuLoadTask *task = (MenuLoadTask *)task_bytes;
    MenuLoadScene *scene;

    func_0026D430();
    func_0026D5A0();
    switch (func_002ED7B0()) {
    case 4:
        func_001F2300(MENU_STATE->active_profile, 0xD6C0);
        break;
    case 5:
    case 3:
        break;
    default:
        return;
    }
    release_pool_block(MENU_STATE->active_profile);
    MENU_STATE->active_profile = 0;
    scene = MENU_STATE;
    scene->command_210 = 0x3C;
    scene->tick_218 = 0;
    scene = MENU_STATE;
    scene->command_0F0 = 0x45;
    scene->tick_0F8 = 0;
    scene = MENU_STATE;
    scene->flag_240 = 1;
    scene->tick_248 = 0;
    scene->flag_250 = 0;
    MENU_STATE->track_state = -1;
    scene = MENU_STATE;
    scene->track_logo = -1;
    scene->track_tick = 0;
    task->callback_address = func_0026F670 == 0 ? 0 : (uintptr_t)func_0026F670;
    func_002943F0(6, 0, MENU_STATE->profile_mode, 0, 0, 0, 0, 0, 0x1F);
}
