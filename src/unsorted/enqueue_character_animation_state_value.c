#include "m2c_prelude.h"

typedef struct Actor { u8 unknown_0000[0xB70]; s32 state; u8 unknown_0B74[0xDF2]; s16 values[64]; s8 head; s8 tail; } Actor;
void enqueue_character_animation_state_value(Actor *actor, s32 value)
{
    s32 next = actor->tail + 1;
    next %= 64;
    if (actor->head == next)
        actor->head = (actor->head + 1) % 64;
    actor->values[actor->tail] = value == -1 ? actor->state : value;
    actor->tail = next;
}
