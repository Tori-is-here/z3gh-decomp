#include "m2c_prelude.h"
M2C_UNK func_0020FA70();
M2C_UNK func_0021A520();
M2C_UNK func_0024CBC0();
M2C_UNK func_00257240();
M2C_UNK configure_character_animation_event();
M2C_UNK memset_00125858();
extern s32 D_00427A5C;
void func_0024AA00(s32 arg0, u8 **arg1)
{
    struct { u8 *owner; void *vec; u8 pad[24]; s16 kind; s16 flags; u8 tail[8]; } event;
    s32 vec[4];
    u8 *owner;
    u8 *state;
    s32 index;
    u8 *slot;
    s32 action;
    owner = *arg1;
    state = *(u8 **)(owner + 0x1354);
    index = *(s32 *)(state + 0x1350);
    slot = (u8 *)(D_00427A5C + index * 0x480 + 0x10);
    memset_00125858(&event, 0, 0x2C);
    if (arg0 == 0) {
        action = *(s32 *)(state + 0x1CFC);
        switch (action) {
        case 14: configure_character_animation_event(state, index + 2, 0x2B); break;
        case 37: configure_character_animation_event(state, index + 2, 0x30); break;
        case 8: configure_character_animation_event(state, index + 2, 0x30); break;
        case 1:
            configure_character_animation_event(state, index + 2, 0x33);
            configure_character_animation_event(state, 1, 2); break;
        default: configure_character_animation_event(state, 1, 0x3B); break;
        }
    } else if (arg0 == 1) {
        action = *(s32 *)(state + 0x1CFC);
        switch (action) {
        case 14:
            if (*(s16 *)(slot + 0x36) == 0) {
                configure_character_animation_event(state, index + 2, 0x2D);
                *(s16 *)(slot + 0x36) = 1;
            }
            break;
        case 37: configure_character_animation_event(state, index + 2, 0x31); break;
        case 8: configure_character_animation_event(state, index + 2, 0x31); break;
        case 34:
            configure_character_animation_event(state, index + 2, 0x33);
            func_0020FA70(vec);
            event.vec = vec;
            event.owner = owner + 0x130;
            event.flags = 0;
            event.kind = 3;
            func_0021A520(1, &event);
            break;
        case 1:
            configure_character_animation_event(state, index + 2, 0x33);
            configure_character_animation_event(state, 1, 2); break;
        default: configure_character_animation_event(state, 1, 0x3B); break;
        }
    }
    if (arg0 >= 2 && arg0 < 4) {
        func_0024CBC0(owner, arg0);
    } else if (arg0 >= 4 && *(s32 *)(state + 0x1CFC) == 1) {
        configure_character_animation_event(state, 1, 0x3B);
        configure_character_animation_event(state, index + 2, 0x33);
    }
    if (arg0 < 15) func_00257240(arg0, owner);
}
