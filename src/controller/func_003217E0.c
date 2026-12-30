#include "am_pad.h"

#define ABS(x) ((x) >= 0 ? (x) : -(x))

/* Removes the dead zone of a stick axis and stretches the rest to the full range. */
s8 func_003217E0(s8 value, s32 dead_zone)
{
    s8 distance = ABS(value);

    distance = distance - dead_zone;
    if (distance < 0)
        distance = 0;
    distance = distance * (128.0f / (128.0f - dead_zone));
    return value >= 0 ? distance : -distance;
}
