#include "m2c_prelude.h"

typedef struct Key {
    u8 unknown_00[8];
    s32 frames;
    s32 unknown_0C;
} Key;

typedef struct Motion {
    u8 unknown_00[0x14];
    Key *keys;
} Motion;

typedef struct Bank {
    u8 unknown_000[0x46C];
    Motion *motions[1];
} Bank;

typedef struct Actor {
    u8 unknown_0000[0xD4];
    f32 height;
    u8 unknown_00D8[0xAB0];
    Bank *bank;
    u8 unknown_0B8C[0xC8];
    s32 motion;
    f32 motion_time;
    u8 unknown_0C5C[0x58];
    s16 unknown_0CB4;
    s16 unknown_0CB6;
    f32 time;
    u8 unknown_0CBC[0xAF0];
    s32 angle;
    u8 unknown_17B0[0xC];
    f32 turn;
} Actor;

extern s32 is_phase_in_window_centered_at_180(s32, f32);

static inline Motion *get_motion(Bank *bank, s32 index)
{
    return bank->motions[index];
}

/* Moves the pose of a character to match its height above the ground. */
void func_001BC330(Actor *actor)
{
    s32 frames = get_motion(actor->bank, (actor->motion >> 16) - 1)->keys[actor->motion & 0xFFFF].frames;

    actor->motion_time = frames * ((2.5f - actor->height) / 5.0f - 0.2f);
    if (!(actor->motion_time <= frames))
        actor->motion_time = frames - 1.0f;
    if (actor->motion_time < 0.0f)
        actor->motion_time = 0.0f;
    if (actor->unknown_0CB4 == 0 && actor->time <= 2.0f) {
        if (is_phase_in_window_centered_at_180(actor->angle, 180.0f))
            actor->turn = -0.3f;
        else
            actor->turn = 0.3f;
    } else {
        actor->turn = 0.0f;
    }
}
