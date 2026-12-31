#include "m2c_prelude.h"

typedef struct Record {
    u8 unknown_00[0x38];
    s32 life;
} Record;

typedef struct Slot {
    u8 unknown_000[0x14];
    s32 action;
    s32 unknown_018;
    s32 unknown_01C;
    u8 unknown_020[0xA];
    s16 unknown_02A;
    s16 is_active;
    s16 unknown_02E;
    Record *record;
    s16 unknown_034;
    s16 unknown_036;
    s32 unknown_038;
    u8 unknown_03C[0x444];
} Slot;

typedef struct Effects {
    u8 unknown_000[0x10];
    Slot slots[2];
    u8 unknown_910[0xA];
    s16 is_shared;
} Effects;

typedef struct Requests {
    u8 unknown_00[0x7C];
    s32 update;
    s32 is_first;
    s32 is_second;
    u8 unknown_88[0x10];
    s32 screen;
    s32 character;
} Requests;

extern Effects *D_00427A5C;
extern Requests *D_004279D0;
extern u8 *g_render_data_base;
extern void func_0020B530(s32, s32);
extern void func_0020B650(Record *);
extern void func_00217390(void);
extern void func_00217620(s16, s32);
extern void func_002178D0(s32);
extern void func_00248E20(s32);
extern void set_record_word_0x38_to_minus_one(Record *);

static inline s32 is_halted(u8 *render)
{
    s32 halted;
    if (render)
        halted = *(s32 *)(render + 0x892C);
    else
        halted = 0;
    return halted;
}

static inline s32 is_timed(u8 *render)
{
    return *(s8 *)(render + 0x8AF2) != 0 && *(f32 *)(render + 0x895C) > 0.0f;
}

static inline s32 is_frozen(u8 *render)
{
    s32 frozen;
    if (render)
        frozen = is_timed(render);
    else
        frozen = 0;
    return frozen;
}

static inline s32 frozen_side(u8 *render)
{
    s32 side;
    if (render)
        side = is_timed(render) ? *(s8 *)(render + 0x8AF3) : -1;
    else
        side = -1;
    return side;
}

static inline s32 is_event(u8 *render)
{
    s32 event;
    if (render)
        event = *(s16 *)(render + 0x8984);
    else
        event = 0;
    return event;
}

static inline s32 is_side_frozen(u8 *render, s32 side)
{
    if (is_frozen(render) && side == frozen_side(render))
        return 1;
    return 0;
}

static inline s32 *get_action(s32 side)
{
    return (s32 *)(g_render_data_base + side * 0x2030 + 0x13A0);
}

static inline s32 *get_state(s32 side)
{
    return (s32 *)(g_render_data_base + side * 0x2030 + 0x13CC);
}

static inline void update_sides(u8 *render)
{
    if (!is_side_frozen(render, 0))
        func_0020B530(0x4000080, 1);
    if (!is_side_frozen(g_render_data_base, 1))
        func_0020B530(0x4000100, 1);
}

void func_002498B0(void)
{
    u8 *render;
    s32 side;

    for (side = 0; side < 2; side++) {
        Slot *slot = &D_00427A5C->slots[side];

        if (slot->action != -1 && slot->action != *get_action(side)) {
            func_00217620(side, 2);
            slot->action = -1;
            slot->unknown_01C = -1;
            slot->unknown_038 = -1;
            slot->unknown_02A = 0;
            slot->unknown_036 = 0;
            if (slot->record) {
                set_record_word_0x38_to_minus_one(slot->record);
                slot->record = 0;
            }
        }
        if (slot->is_active && *get_state(side) == 0x29)
            func_00248E20(side);
        if (!is_halted(g_render_data_base) && slot->record) {
            func_0020B650(slot->record);
            if (slot->record->life < 0)
                slot->record = 0;
        }
    }
    render = g_render_data_base;
    if (!is_halted(render)) {
        if (!is_side_frozen(render, 0) && D_004279D0->update)
            func_0020B530(0x4000004, 1);
        if (!is_side_frozen(g_render_data_base, 1) && D_004279D0->update)
            func_0020B530(0x4000008, 1);
        if (D_004279D0->screen)
            func_0020B530(0x4000040, 1);
        if (D_004279D0->character) {
            render = g_render_data_base;
            if (is_event(render)) {
                if (D_00427A5C->is_shared) {
                    update_sides(render);
                } else {
                    s32 side;

                    for (side = 0; side < 2; side++) {
                        if (*get_state(side) != 0x2A) {
                            func_00217620(side, 0x800);
                            func_00217390();
                        }
                    }
                }
            } else {
                update_sides(render);
            }
        }
    }
    if (D_004279D0->is_first)
        func_002178D0(0x40);
    if (D_004279D0->is_second)
        func_002178D0(1);
}
