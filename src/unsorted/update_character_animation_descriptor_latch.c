#include "m2c_prelude.h"

typedef struct Step {
    s16 id;
    s16 value;
} Step;

typedef struct Descriptor {
    u8 unknown_000[0x58];
    s32 head;
    s32 unknown_05C;
    s32 current;
    Step inputs[64];
    Step outputs[64];
    u8 unknown_264[0x1AC];
    s32 threshold;
    u8 unknown_414[8];
    s32 latched;
} Descriptor;

static inline s32 get_absolute(s32 value)
{
    if (value < 0)
        value = -value;
    return value;
}

static inline s32 get_magnitude(s32 value)
{
    return value < 0 ? -value : value;
}

/* Tells whether the stick has been moved to one side, back and out again within the time limit. */
s32 update_character_animation_descriptor_latch(Descriptor *descriptor)
{
    Step *inputs = descriptor->inputs;
    Step *outputs = descriptor->outputs;
    s32 id = outputs[descriptor->current].id;
    s32 index;
    s32 total;
    Step *step;
    s32 side;

    if (descriptor->latched) {
        if (id == descriptor->latched)
            return 1;
        descriptor->latched = 0;
        return 0;
    }
    index = descriptor->head;
    step = &inputs[index];
    side = step->id;
    if (side != 0) {
        if ((s16)side != -1)
            return 0;
        total = step->value;
        if (total < 14)
            return 0;
        total = get_magnitude(total);
    } else {
        if (id == 0)
            return 0;
        total = outputs[descriptor->current].value;
        if (total < 14)
            return 0;
        total = get_magnitude(total);
    }
    index = (index - 1) & 31;
    step = &inputs[index];
    if (step->id != 0)
        return 0;
    if (get_magnitude(step->value) > 8)
        return 0;
    total += get_absolute(step->value);
    step = &inputs[(index - 1) & 31];
    if (step->id != -1)
        return 0;
    if (get_magnitude(step->value) > 8)
        return 0;
    if (total + get_absolute(step->value) > descriptor->threshold)
        return 0;
    descriptor->latched = id;
    return 1;
}
