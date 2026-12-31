#include "m2c_prelude.h"
#include "wheel_position.h"

typedef struct {
    s16 tag;
    s16 active;
    s32 angle;
} WheelSlot;

typedef struct {
    u8 unknown_00[0xC];
    s8 count;
    u8 unknown_0D[0x13];
    f32 frames_left;
    u8 unknown_24[4];
    WheelPosition *selected;
    WheelPosition positions[38];
    u8 unknown_454[0x1C];
    WheelSlot slots[1];
} Wheel;

extern f32 D_0042803C;

/* Moves every entry of the character wheel one place back. */
void func_00303680(Wheel *wheel)
{
    WheelPosition *position;
    s32 i;

    for (i = 0; i < wheel->count; i++) {
        s32 old;
        s16 next;
        position = &wheel->positions[i];
        old = position->idx;

        if (old == 0) {
            next = wheel->count - 1;
        } else {
            next = old - 1;
        }
        position->idx = next;
        if (position->idx == 0) {
            wheel->selected = position;
        }
        if (wheel->slots[next].active == 0) {
            position->enabled = 0;
        } else {
            position->enabled = 1;
            if (wheel->slots[(s16)old].active == 0) {
                position->val = wheel->slots[next].angle;
                position->step = 0;
            } else {
                s32 from = wheel->slots[(s16)old].angle;
                s32 to = wheel->slots[next].angle;

                if (from < to) {
                    from += 0x10000;
                }
                position->step = D_0042803C * (f32)((to - from) / 12);
            }
        }
    }
    wheel->frames_left = 12.0f;
}
