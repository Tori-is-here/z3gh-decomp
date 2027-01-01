#include "common.h"

typedef enum Event { EVENT_0, EVENT_1, EVENT_2 } Event;
typedef struct Object {
    u8 pad_00[0x48];
    s32 kind;
    u8 pad_4C[8];
    s32 depth;
} Object;

s32 func_0019AB78(Object *, Event);

s32 func_0019AAE8(Object *arg0, Event arg1)
{
    s32 result = 0;

    switch (arg1) {
    case 2:
        if (arg0->kind == 4)
            result = func_0019AB78(arg0, arg1);
        break;
    case 1:
        if (++arg0->depth == 1)
            result = func_0019AB78(arg0, arg1);
        break;
    case 0:
        if (--arg0->depth == 0)
            result = func_0019AB78(arg0, 0);
        break;
    }
    return result;
}
