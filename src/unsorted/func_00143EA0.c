#include "m2c_prelude.h"
typedef struct Slot { void *player; u8 unknown_04[0x10C]; } Slot;
extern Slot sofdec_playback_slots[];
extern s32 func_00187328(void *, s32, s32, s32 *);
s32 func_00143EA0(s32 number, s32 a, s32 b, s32 *result)
{
    s32 local[8];
    Slot *slot = &sofdec_playback_slots[number];
    if (slot->player == 0)
        return 0;
    if (result == 0)
        result = local;
    if (func_00187328(slot->player, a, b, result) != 1)
        return 0;
    return result[1];
}
