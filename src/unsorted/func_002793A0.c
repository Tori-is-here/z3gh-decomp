#include "m2c_prelude.h"
#include "progress_menu_task.h"
#include <stddef.h>

typedef struct {
  MenuTask menu;
  u8 padding_20[0x10];
  s32 transition_countdown;
} MenuTaskTransitionStorage;

typedef char MenuTaskTransitionSlotCheck[(offsetof(MenuTask, step) == 0x1C) ? 1 : -1];
typedef char MenuTaskTransitionCountCheck[(offsetof(MenuTaskTransitionStorage, transition_countdown) == 0x30) ? 1 : -1];

void func_00271570(s32);
void func_00278AC0(void);
void func_00289620(s32);
void set_audio_route_state(s32, char);
extern u8 *D_004283A8;
extern u16 D_0058664E[];
extern u16 D_00586706[];
extern void func_0027B0A0(u8 *);

typedef struct { s32 motion; u8 gap[4]; s32 elapsed; } MenuAnimationTrack;
static inline void start_menu_track(MenuAnimationTrack *track, s32 motion)
{
  track->motion = motion;
  track->elapsed = 0;
}

void func_002793A0(MenuTask *task)
{
    s32 *p30 = &((MenuTaskTransitionStorage *)task)->transition_countdown;
    (*((u32 *)(D_004283A8 + 0x1DC)))++;
    (*((u32 *)(D_004283A8 + 0x20c)))++;
    (*((u32 *)(D_004283A8 + 0x23c)))++;
    (*((u32 *)(D_004283A8 + 0x26c)))++;
    (*((u32 *)(D_004283A8 + 0x29c)))++;
    (*((u32 *)(D_004283A8 + 0x2CC)))++;
    (*((u32 *)(D_004283A8 + 0x3BC)))++;
    func_00278AC0();
    if (*D_0058664E | *D_00586706) {
        set_audio_route_state(1, 1);
        func_00289620(0);
        *p30 = 0x3C;
        start_menu_track((MenuAnimationTrack *)(D_004283A8 + 0x1D4), 1);
        start_menu_track((MenuAnimationTrack *)(D_004283A8 + 0x234), 0x17);
        {
            u8 *menu_state = D_004283A8;
            *((s32 *)(menu_state + 0x204)) = 0x14;
            *((s32 *)(menu_state + 0x20c)) = 0;
            *((s32 *)(menu_state + 0x214)) = -1;
        }
        start_menu_track((MenuAnimationTrack *)(D_004283A8 + 0x3B4), 1);
        func_00271570(0);
        task->step.raw = (func_0027B0A0 == 0) ? (0) : (func_0027B0A0);
    }
}
