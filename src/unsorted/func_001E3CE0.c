#include "m2c_prelude.h"

extern void retire_tcb_record(void *);
extern void apply_collision_scene_action(s32, s32);
void func_001E3CE0(u8 *actor)
{
    if (*(void **)(actor + 0x1AB0) != 0) {
        retire_tcb_record(*(void **)(actor + 0x1AB0));
        *(void **)(actor + 0x1AB0) = 0;
        apply_collision_scene_action(*(s32 *)(actor + 0x1350), 9);
    }
}
