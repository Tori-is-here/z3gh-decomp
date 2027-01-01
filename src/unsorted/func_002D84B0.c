#include "m2c_prelude.h"

#pragma always_inline on

typedef struct Key {
    s32 frame;
    f32 value;
    u8 unknown_08[8];
} Key;

typedef struct Channel {
    s32 count;
    s32 length;
    Key *keys;
    f32 value;
} Channel;

typedef struct Track {
    Channel channels[6];
    s32 count;
    u8 unknown_64[0x1C];
} Track;

typedef struct Animation {
    u8 unknown_00[4];
    s32 count;
    Track *tracks;
} Animation;

typedef struct State {
    f32 values[4];
    f32 speed[2];
    f32 offset[2];
} State;

typedef struct Block {
    State states[16];
} Block;

extern Block D_005767F0[];
extern s32 D_004284F4;
extern f64 func_0011EC48(f64, f64 *);

static inline s32 is_before(f32 position, Key *key)
{
    return !(key->frame > position);
}

static inline s32 find_key(Channel *channel, f32 position)
{
    Key *key = &channel->keys[1];
    s32 i = 1;
    while (i < channel->count) {
        if (is_before(position, key) == 0)
            return i - 1;
        i++;
        key++;
    }
    return channel->count - 1;
}

static inline f32 get_value(f32 time, Channel *channel)
{
    f32 amount;
    s32 index;
    f32 extra;
    Key *first;
    Key *second;
    index = time;
    channel = channel;
    if ((u32)channel->keys != 0) {
        if (index < 0)
            return channel->value;
        extra = 0.0f;
        if (channel->length < index) {
            extra = time - index;
            index = index % channel->length;
        }
        amount = index + extra;
        index = find_key(channel, amount);
        if (index == channel->count - 1) {
            first = &channel->keys[index];
            amount = (amount - first->frame) / (channel->length - first->frame);
            second = channel->keys;
        } else {
            first = &channel->keys[index];
            second = first + 1;
            amount = (amount - first->frame) / (second->frame - first->frame);
        }
        return first->value * (1.0f - amount) + second->value * amount;
    }
    return channel->value;
}

/* Samples the channels of one animation track at a time and moves the two texture offsets. */
void func_002D84B0(Animation *animation, s32 number, f32 time, State *state)
{
    s32 i;
    f64 whole;
    Track *track;
    if (state == NULL)
        state = D_005767F0[D_004284F4].states;
    track = &animation->tracks[number];
    for (i = 0; i < (s32)track->count; i++) {
        state->values[i] = get_value(time, &track->channels[i]);
    }
    state->offset[0] += state->speed[0];
    state->offset[1] += state->speed[1];
    state->offset[0] = func_0011EC48(state->offset[0], &whole);
    state->offset[1] = func_0011EC48(state->offset[1], &whole);
}
