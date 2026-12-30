#include "character_animation_state.h"
#include <stdint.h>
int32_t has_positive_one_zero_one_descriptor_pattern(void *animation_state)
{
    uint8_t *state = animation_state;
    uint8_t *base;
    int32_t index;
    int16_t *current;
    int16_t *previous;
    int16_t *preceding;
    int32_t total;
    int32_t value;
    int32_t magnitude;
    base = state + 0x64;
    current = (int16_t *)(base + *((int32_t *)(state + 0x58)) * 4);
    if (current[0] != 1) {
        return 0;
    }
    total = current[1];
    if (total < 14) {
        return 0;
    } else {
        total = (total < 0) ? (-total) : (total);
        index = *((int32_t *)(state + 0x58)) - 1 & 0x1F;
        previous = (int16_t *)(base + index * 4);
        if (previous[0] != 0) {
            return 0;
        }
        value = previous[1];
        magnitude = (value < 0) ? (-value) : (value);
        if (magnitude >= 9) {
            return 0;
        }
        total += (value < 0) ? (-value) : (value);
        preceding = (int16_t *)(base + (index - 1 & 0x1F) * 4);
        if (preceding[0] != 1) {
            return 0;
        }
        value = preceding[1];
        magnitude = (value < 0) ? (-value) : (value);
        if (magnitude >= 9) {
            return 0;
        }
        total += (value < 0) ? (-value) : (value);
        if (*((int32_t *)(state + 0x410)) < total) {
            return 0;
        }
        return 1;
    }
}
