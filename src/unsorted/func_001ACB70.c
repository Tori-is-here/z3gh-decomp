#include "m2c_prelude.h"

typedef struct Command {
    s16 direction;
    s16 buttons;
    u8 unknown_04[2];
    s16 last_frame;
    s32 flags;
    u16 conditions;
    s16 count;
    s16 action;
    u8 unknown_12[0x2E];
    struct Command *children[1];
} Command;

typedef struct Tree {
    u8 unknown_00[8];
    Command *root;
} Tree;

typedef struct Entry {
    s32 flags;
    s32 frame;
    s32 time;
    Command *command;
} Entry;

typedef struct Input {
    u8 unknown_000[0x44];
    s16 pad;
    s16 side;
    u8 unknown_048[8];
    s32 is_mirrored;
    u8 unknown_054[0x190];
    Tree *tree;
    Command *current;
    Command *previous;
    s32 frames;
    s32 is_accepted;
    Entry history[32];
    s32 write;
    s32 read;
    u8 unknown_400[0xC];
    s32 pending;
    u8 unknown_410[8];
    f32 timer;
    u8 unknown_41C[4];
    f32 timers[3];
} Input;

typedef struct Character {
    u8 unknown_0000[0xC58];
    f32 frame;
    u8 unknown_0C5C[0x6F4];
    s32 player;
    u8 unknown_1354[0x4F8];
    f32 unknown_184C;
    u8 unknown_1850[0x7C1];
    s8 unknown_2011;
    u8 unknown_2012[0x1E];
} Character;

typedef struct Render {
    u8 unknown_0000[0x830];
    Character characters[4];
    u8 unknown_88F0[0x40];
    f32 step;
    u8 unknown_8934[0x14];
    f32 time;
} Render;

typedef struct Event {
    s32 player;
    s32 action;
    s32 unknown_08[2];
} Event;

extern Render *g_render_data_base;
extern s32 D_0042815C;
extern s32 D_0041F850[], D_0041F890[];
extern Command D_0044ADE0;
extern Command D_0044AE30[];
extern s32 func_001AA9F0(Command *, Character *);
extern s32 func_001AAAB0(Command *, Character *);
extern s32 func_001AB650(Input *, Command *, s32);
extern void func_001AB750(Input *);
extern void func_001AC160(Input *);
extern void func_0022AA80(s32, Event *);
extern s32 test_character_animation_event_condition(Character *, s32, s32);

static inline void report(Input *input)
{
    Character *character = &g_render_data_base->characters[input->side];
    s32 i;

    input->is_accepted = 0;
    for (i = 0; i < input->current->count; i++) {
        Command *child = input->current->children[i];

        if (child->flags & 2) {
            if (test_character_animation_event_condition(character, child->action, 2)) {
                Event event;

                event.player = character->player;
                event.action = child->action;
                func_0022AA80(0x30, &event);
            }
        }
    }
}

/* Follows the button commands of a move through the tree of commands: counts the timers, looks for the
 * command that fits the buttons, keeps the last 32 of them and reports their events. */
void func_001ACB70(Input *input)
{
    Character *character = &g_render_data_base->characters[input->side];
    Command *parent;
    s32 result;
    s32 slot;
    s32 count;
    s32 presses;
    s32 buttons;
    s32 pass;
    Command *command;
    s32 i;

    func_001AC160(input);
    func_001AB750(input);
    if (input->current == NULL)
        return;
    if (input->pad <= -1)
        return;
    input->timer += g_render_data_base->step;
    if (input->is_mirrored == 1)
        input->timer = 0.0f;
    input->timers[0] += g_render_data_base->step;
    input->timers[1] += g_render_data_base->step;
    input->timers[2] += g_render_data_base->step;
    D_0042815C = 1;
    for (i = 0; i < 3; i++) {
        if (func_001AB650(input, &D_0044AE30[i], 0))
            input->timers[i] = 0.0f;
    }
    if (input->pending > 0)
        return;
    if (input->read == ((input->write + 1) & 31))
        return;
    if (input->previous != NULL && input->is_accepted != 0) {
        Command *next = input->history[input->read].command;

        if (character->unknown_2011 == 0 && next == input->current && input->frames > 3)
            report(input);
    }
    input->frames++;
    parent = input->previous;
    if (parent != NULL && input->is_accepted != 0) {
        D_0042815C = parent == input->tree->root;
        for (count = 4; count > 0; count--) {
            for (pass = 0; pass < 2; pass++) {
                for (i = 0; i < parent->count; i++) {
                    command = parent->children[i];
                    if (pass == 0 && command->direction == 0)
                        continue;
                    if (pass != 0 && command->direction != 0)
                        continue;
                    buttons = command->buttons;
                    presses = D_0041F850[buttons];
                    if (count == presses) {
                        s32 other_buttons = input->current->buttons;
                        s32 other_presses = D_0041F850[other_buttons];
                        s32 other_kind = D_0041F890[input->current->direction];
                        s32 kind = D_0041F890[command->direction];

                        if (other_presses < presses || (other_presses == presses && other_kind < kind)) {
                            if (other_buttons & buttons) {
                                slot = (input->write - 1) & 31;
                                result = func_001AB650(input, command, 1);
                                if (parent != input->tree->root && !(character->frame <= command->last_frame))
                                    result = 0;
                                if (result != 0 && !func_001AAAB0(command, character))
                                    result = 0;
                                if (input->history[slot].flags & 2) {
                                    if (!func_001AA9F0(command, character))
                                        result = 0;
                                } else if (input->history[slot].frame > command->last_frame) {
                                    result = 0;
                                }
                                if (result == 1) {
                                    input->current = command;
                                    input->frames = 0;
                                    input->history[slot].flags |= 1;
                                    input->history[slot].command = input->current;
                                    input->history[slot].time = g_render_data_base->time;
                                    return;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    parent = input->previous;
    if (parent != NULL && input->is_accepted != 0) {
        s32 found = 0;

        D_0042815C = parent == input->tree->root;
        if (input->current->buttons & 8) {
            found = 1;
        } else {
            for (pass = 2; pass > 0; pass--) {
                for (i = 0; i < parent->count; i++) {
                    command = parent->children[i];
                    if (command->buttons == 8) {
                        slot = (input->write - 1) & 31;
                        found = 1;
                        result = func_001AB650(input, command, 1);
                        if (parent != input->tree->root && !(character->frame <= command->last_frame))
                            result = 0;
                        if (result != 0 && !func_001AAAB0(command, character))
                            result = 0;
                        if (input->history[slot].flags & 2) {
                            if (!func_001AA9F0(command, character))
                                result = 0;
                        } else if (input->history[slot].frame > command->last_frame) {
                            result = 0;
                        }
                        if (result == 1) {
                            input->current = command;
                            input->frames = 0;
                            input->history[slot].flags |= 1;
                            input->history[slot].command = input->current;
                            input->history[slot].time = g_render_data_base->time;
                        }
                    }
                }
            }
        }
        if (found)
            return;
        report(input);
    }
    parent = input->current;
    if ((void *)(s32)parent->count == NULL) {
        if (input->is_accepted == 0) {
            input->current = input->tree != NULL ? input->tree->root : NULL;
            input->frames = 0;
            input->history[input->write].flags = 0;
            input->history[input->write].frame = -1;
            input->history[input->write].command = NULL;
            input->history[input->write].time = g_render_data_base->time;
            input->write = (input->write + 1) & 31;
            input->pending++;
        }
        return;
    }
    D_0042815C = parent == input->tree->root;
    if (character->unknown_2011 != 0)
        D_0042815C = 0;
    for (count = 4; count > 0; count--) {
        for (pass = 0; pass < 2; pass++) {
            for (i = 0; i < parent->count; i++) {
                command = parent->children[i];
                if (pass == 0 && command->direction == 0)
                    continue;
                if (pass != 0 && command->direction != 0)
                    continue;
                if (count != D_0041F850[command->buttons])
                    continue;
                result = func_001AB650(input, command, 0);
                if (parent != input->tree->root && !(character->frame <= command->last_frame))
                    result = 0;
                if (result != 0 && !func_001AAAB0(command, character))
                    result = 0;
                if (parent == input->tree->root && !func_001AA9F0(command, character))
                    result = 0;
                if (result == 1) {
                    input->current = command;
                    input->frames = 0;
                    input->previous = parent;
                    input->is_accepted = 1;
                    input->history[input->write].flags = 0;
                    input->history[input->write].command = input->current;
                    input->history[input->write].time = g_render_data_base->time;
                    if (parent == input->history[input->read].command)
                        input->history[input->write].frame = character->frame;
                    else
                        input->history[input->write].frame = -1;
                    if (parent == input->tree->root)
                        input->history[input->write].flags |= 2;
                    input->write = (input->write + 1) & 31;
                    if (input->current->flags & 0x2004)
                        report(input);
                    if (input->current->conditions & 0x4000)
                        report(input);
                    return;
                }
            }
        }
    }
    if (parent != input->tree->root && character->unknown_184C < 0.0f &&
        func_001AB650(input, &D_0044ADE0, 0) == 1) {
        input->previous = parent;
        input->current = &D_0044ADE0;
        input->frames = 0;
        input->history[input->write].flags = 0;
        input->history[input->write].command = input->current;
        input->history[input->write].time = g_render_data_base->time;
        input->write = (input->write + 1) & 31;
        return;
    }
}
