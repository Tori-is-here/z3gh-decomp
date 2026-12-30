#include "m2c_prelude.h"
typedef struct Task { u8 unknown_00[0x1C]; void (*callback)(struct Task *); u8 unknown_20[0x10]; s32 unknown_30[2]; s32 frames; } Task;
typedef struct Port { u8 unknown_00[0x38]; void *animation; } Port;
typedef struct Clock { s32 flags[2]; s32 frame; } Clock;
typedef struct Result { s32 mode; s32 unknown_04[2]; u32 amount; } Result;
typedef struct Scene { u8 unknown_000[0x40]; Port *port; u8 unknown_044[8]; Result result; u8 unknown_05C[0x18]; void *active_animation; u8 unknown_078[0x214]; Clock clock; } Scene;
extern Scene *D_00428554;
extern f32 D_0042803C;
extern s8 D_0057E940[];
extern f32 D_004960D0[];
extern u16 D_0058664E[], D_00586706[];
extern u32 D_00495568[];
typedef struct Profile { u8 unknown_00[0x1A]; s8 slot; u8 unknown_1B[0x8A]; s8 wins[10]; } Profile;
extern Profile D_0046A5B0;
extern s32 func_00145200(s32, s32, f32);
extern s32 func_00145040(s32, s32, s32, s32 *);
extern s32 audio_routes_all_report_state_0_or_5(s32);
extern void func_0020B650(void *);
extern void func_002A4390(void *, f32);
extern void func_002ED860(unsigned long, s32);
extern void func_002ED840(s32, s32, s32);
extern void func_001F3600(s32, s32);
extern void func_00306BB0(Task *);
extern void func_00306AC0(Task *);
static inline f32 absolute(f32 x)
{
    f32 r;
    asm volatile { abs.s r, x }
    return r;
}
static inline s32 is_time(Clock *clock, s32 frame)
{
    return absolute(D_0042803C * (clock->frame - frame)) == 0.0f;
}
static inline void add_money(s32 amount)
{
    D_00495568[0] = D_00495568[0] + amount;
    if (D_00495568[0] >= 0xF1B30)
        D_00495568[0] = 0xF1B30;
}
static inline s32 add_reward(void)
{
    Scene *scene = D_00428554;
    s32 *mode = &scene->result.mode;
    if (scene->result.mode == 0)
        return 0;
    if (D_0057E940[0] > 1)
        return 0;
    add_money(scene->result.amount);
    if (*mode == 2) {
        if (++D_0046A5B0.wins[D_0046A5B0.slot] > 100)
            D_0046A5B0.wins[D_0046A5B0.slot] = 100;
    }
    return 1;
}
static inline void set_callback(Task *task, void (*callback)(Task *))
{
    task->callback = callback == 0 ? 0 : callback;
}
void func_00306C30(Task *task)
{
    Clock *clock = &D_00428554->clock;
    s32 frame;
    s32 *timer;
    clock->frame++;
    frame = 175.0f / D_0042803C;
    if (D_00428554->result.mode == 0 && is_time(clock, frame) && D_0057E940[0] == 1) {
        func_00145200(1, 0, D_004960D0[0]);
        if (!(D_004960D0[0] <= 0.0f))
            func_00145040(1, 0, 7, 0);
    }
    timer = task->unknown_30;
    if (audio_routes_all_report_state_0_or_5(1) & 5)
        timer[2]++;
    else
        timer[2] = 0;
    func_0020B650(D_00428554->port->animation);
    if (D_00428554->active_animation)
        func_002A4390(D_00428554->active_animation, 1.0f);
    if (((D_0058664E[0] | D_00586706[0]) & 0x4008) || timer[2] * D_0042803C > 120.0f) {
        if (add_reward()) {
            func_002ED860(0x3000, 0);
            func_002ED840(6, -1, 0);
            set_callback(task, func_00306BB0);
        } else {
            func_001F3600(-1, 0);
            set_callback(task, func_00306AC0);
        }
    }
}
