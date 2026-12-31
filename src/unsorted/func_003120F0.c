#include "m2c_prelude.h"

typedef struct {
    u8 unknown_00[0xE];
    u16 pressed;
    u8 unknown_10[2];
    u16 repeated;
    u8 unknown_14[0x5E];
    u16 stick_repeated;
    u8 unknown_74[0x44];
} Pad;

typedef struct {
    u8 unknown_00[0x1C];
    void (*callback)(void);
} Task;

typedef struct {
    u8 unknown_00[8];
    s32 unknown_08;
    u8 unknown_0C[8];
    s32 count;
    s32 items[3];
    s32 selected;
} MenuState;

extern Pad g_pads[];
extern s8 D_0046A5D6[];
extern f32 D_004960D0[];
extern MenuState *D_0042855C;

extern void func_00145200(s32, s32, f32);
extern s32 func_00145040(s32, s32, s32, s32);
extern void func_00289280(s32, s32, s32, s32);
extern void func_0012E450(f32 gain);
extern void func_002BD7D0(u64 buttons, u8 mode);
extern void func_00311F70(void);
extern void set_audio_route_state(s32 route, s32 state);
extern s32 request_audio_resource_on_route(s32 route, s32 resource, s32);

static inline void set_callback(Task *task, void (*callback)(void))
{
    task->callback = callback == 0 ? 0 : callback;
}

static inline void play_move_sound(void)
{
    func_00145200(0, 0, D_004960D0[0]);
    if (D_004960D0[0] > 0.0f) {
        func_00145040(0, 0, 2, 0);
    }
}

void func_003120F0(Task *task)
{
    MenuState *menu = D_0042855C;
    u32 pressed = g_pads[D_0046A5D6[0]].pressed;
    u32 repeated = g_pads[D_0046A5D6[0]].repeated | g_pads[D_0046A5D6[0]].stick_repeated;

    if (pressed & 1) {
        func_002BD7D0(0x4000040000ULL, 3);
        repeated = 0;
        pressed = 0;
    }
    if (repeated & 0x10) {
        play_move_sound();
        menu->selected--;
        if (menu->selected < 0) {
            menu->selected = menu->count - 1;
        }
    } else if (repeated & 0x40) {
        play_move_sound();
        menu->selected++;
        if (menu->selected >= menu->count) {
            menu->selected = 0;
        }
    }
    if (pressed & 0x4000) {
        func_00289280(0x5000, menu->items[menu->selected], 1, 0x11403000);
        menu->unknown_08 = 0;
        func_0012E450(1.0f);
        set_audio_route_state(1, 0);
        request_audio_resource_on_route(1, 0x2105A, 0);
        set_callback(task, func_00311F70);
    }
}
