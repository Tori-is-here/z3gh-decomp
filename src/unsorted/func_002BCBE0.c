#include "m2c_prelude.h"

typedef struct Buttons {
    u16 held;
    u16 pressed;
    u16 released;
    u16 repeated;
} Buttons;

typedef struct Pad {
    u8 unknown_00[0xC];
    Buttons buttons;
    u8 unknown_14[4];
    s8 sticks[4];
    u8 unknown_1C[0x4C];
    s8 moves[4];
    Buttons directions;
    u8 unknown_74[0x44];
} Pad;

typedef struct Input {
    u8 unknown_00[0x2C];
    u16 pressed;
    u16 held;
    u16 buttons_pressed[2], buttons_repeated[2], buttons_released[2], buttons_held[2];
    u16 directions_pressed[2], directions_repeated[2], directions_released[2], directions_held[2];
    s8 left_x[2], left_y[2], right_x[2], right_y[2], move_0[2], move_1[2], move_2[2], move_3[2];
    u8 enabled;
} Input;

extern Input *g_mode_reset_word_004284D4;
extern Pad g_pads[];

void func_002BCBE0(void)
{
    Input *input = g_mode_reset_word_004284D4;
    s32 i;

    input->pressed = 0;
    input->held = 0;
    for (i = 0; i < 2; i++) {
        Pad *pad = &g_pads[i];

        if (input->enabled & (1 << i)) {
            input->pressed |= (u16)(pad->buttons.pressed | pad->directions.pressed);
            input->held |= (u16)(pad->buttons.held | pad->directions.held);
        }
        input->buttons_pressed[i] = pad->buttons.pressed;
        input->buttons_repeated[i] = pad->buttons.repeated;
        input->buttons_released[i] = pad->buttons.released;
        input->buttons_held[i] = pad->buttons.held;
        input->directions_pressed[i] = pad->directions.pressed;
        input->directions_repeated[i] = pad->directions.repeated;
        input->directions_released[i] = pad->directions.released;
        input->directions_held[i] = pad->directions.held;
        input->left_x[i] = pad->sticks[0];
        input->left_y[i] = pad->sticks[1];
        input->right_x[i] = pad->sticks[2];
        input->right_y[i] = pad->sticks[3];
        input->move_0[i] = pad->moves[0];
        input->move_1[i] = pad->moves[1];
        input->move_2[i] = pad->moves[2];
        input->move_3[i] = pad->moves[3];
        pad->buttons.held = 0;
        pad->buttons.pressed = 0;
        pad->buttons.released = 0;
        pad->buttons.repeated = 0;
        pad->directions.held = 0;
        pad->directions.pressed = 0;
        pad->directions.released = 0;
        pad->directions.repeated = 0;
        pad->sticks[0] = 0;
        pad->sticks[1] = 0;
        pad->sticks[2] = 0;
        pad->sticks[3] = 0;
        pad->moves[0] = 0;
        pad->moves[1] = 0;
        pad->moves[2] = 0;
        pad->moves[3] = 0;
    }
}
