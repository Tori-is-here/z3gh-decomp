#include "m2c_prelude.h"

typedef struct Fade {
    f32 weight;
    u32 key;
    u8 color[4];
    u8 other_color[4];
} Fade;

typedef struct Actor {
    u8 unknown_0000[0x1870];
    s32 fade_count;
    Fade current;
    Fade previous;
} Actor;

void func_001E13A0(Actor *actor)
{
    if (actor->fade_count < 2)
        return;
    if (actor->current.weight < 1.0f) {
        f32 weight;
        f32 rest;

        actor->previous.color[0] *= actor->previous.weight;
        actor->previous.color[1] *= actor->previous.weight;
        actor->previous.color[2] *= actor->previous.weight;
        actor->previous.other_color[0] *= actor->previous.weight;
        actor->previous.other_color[1] *= actor->previous.weight;
        actor->previous.other_color[2] *= actor->previous.weight;
        weight = actor->current.weight;
        rest = 1.0f - weight;
        actor->current.color[0] = actor->current.color[0] * weight + actor->previous.color[0] * rest;
        actor->current.color[1] = actor->current.color[1] * weight + actor->previous.color[1] * rest;
        actor->current.color[2] = actor->current.color[2] * weight + actor->previous.color[2] * rest;
        actor->current.other_color[0] =
            actor->current.other_color[0] * weight + actor->previous.other_color[0] * rest;
        actor->current.other_color[1] =
            actor->current.other_color[1] * weight + actor->previous.other_color[1] * rest;
        actor->current.other_color[2] =
            actor->current.other_color[2] * weight + actor->previous.other_color[2] * rest;
        actor->current.weight = rest * actor->previous.weight + actor->current.weight;
        return;
    }
}
