#include "m2c_prelude.h"
#include "task_callback.h"

extern void func_00145040(s32, s32, s32, s32);
extern void func_00145200(s32, s32, f32);
extern void func_0028DFB0(s32);
extern void func_002901D0();
extern void func_00294200();
extern s32 D_004283F0;
extern s32 D_00428400;
extern s32 D_00428438;
extern TaskCallback D_00428444;
extern u16 D_0058664E[];
extern u16 D_00586706[];
extern f32 D_004960D0[];

static inline void play_sound(s32 sound)
{
    func_00145200(0, 0, D_004960D0[0]);
    if (!(D_004960D0[0] <= 0.0f))
        func_00145040(0, 0, sound, 0);
}

static inline s32 get_bit(s32 value, s32 bit)
{
    return (value >> bit) & 1;
}

void func_00290290(void *task)
{
    s8 texts[8] = {-1, 40, -1, 41, -1, 42, 41, 40};

    if (D_00428438 == 0x12 && D_00428400 == 0)
        set_task_callback(task, func_002901D0);
    if (--D_004283F0 != 0 && !((D_0058664E[0] | D_00586706[0]) & 0x4000))
        return;
    D_004283F0 = 0x78;
    play_sound(3);
    switch (D_00428438) {
    case 0x12:
        if (D_00428400 != 0) {
            if (get_bit(D_00428400, 3)) {
                func_0028DFB0(0x2D);
            } else if (get_bit(D_00428400, 1) && get_bit(D_00428400, 2)) {
                func_0028DFB0(0x27);
                D_00428400 = 7;
            } else if (get_bit(D_00428400, 2)) {
                func_0028DFB0(0x26);
                D_00428400 = 3;
            } else if (get_bit(D_00428400, 1)) {
                func_0028DFB0(0x25);
                D_00428400 = 1;
            }
        } else {
            set_task_callback(task, func_002901D0);
        }
        break;
    case 0x2D:
        if (D_00428400 != 0) {
            if (get_bit(D_00428400, 1) && get_bit(D_00428400, 2)) {
                func_0028DFB0(0x27);
                D_00428400 = 7;
            } else if (get_bit(D_00428400, 2)) {
                func_0028DFB0(0x26);
                D_00428400 = 3;
            } else if (get_bit(D_00428400, 1)) {
                func_0028DFB0(0x25);
                D_00428400 = 1;
            } else {
                set_task_callback(task, func_002901D0);
            }
        } else {
            set_task_callback(task, func_002901D0);
        }
        break;
    case 0x25:
    case 0x26:
    case 0x27:
    case 0x28:
    case 0x29:
    case 0x2A:
        if (texts[D_00428400] >= 0) {
            func_0028DFB0(texts[D_00428400--]);
            set_task_callback(task, func_00294200);
            if (texts[D_00428400] >= 0)
                D_00428444 = func_00290290;
            else
                D_00428444 = func_002901D0;
        } else {
            set_task_callback(task, func_002901D0);
        }
        break;
    default:
        set_task_callback(task, func_002901D0);
        break;
    }
}
