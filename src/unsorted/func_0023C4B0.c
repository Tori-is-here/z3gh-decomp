#include "m2c_prelude.h"

#include "vu_inline.h"

typedef struct DigitRecord {
    s32 unknown_00;
    s32 flags;
    u8 unknown_08[0x38];
    f32 left;
    f32 top;
    f32 right;
    f32 bottom;
} DigitRecord;

typedef struct Panel {
    u8 unknown_00[0x1C];
    s32 *timelines;
} Panel;

typedef struct Globals {
    u8 unknown_0000[0x1114];
    Panel *panel;
} Globals;

extern Globals *D_00427A04;
extern void push_render_state_record(s32);
extern void pop_render_state_record(void);
extern void enqueue_render_graph_record(DigitRecord *, s32);
extern void apply_render_position_vector(void *);
extern DigitRecord *acquire_render_record_buffer(s32, f32);
extern void build_render_record_from_timeline(s32, DigitRecord *, f32);

static inline void split_digits(s32 *digits, s32 value)
{
    s32 divisor = 100;
    s32 is_started = 0;
    s32 i;
    if (value > 999)
        value = 999;
    for (i = 0; i < 3; i++) {
        digits[i] = value / divisor;
        value %= divisor;
        divisor /= 10;
        if (digits[i] == 0) {
            if (!is_started)
                digits[i] = -1;
        } else
            is_started = 1;
    }
}

static inline void move_by(f32 x)
{
    f32 offset[4] __attribute__((aligned(16)));
    vu_clear(offset);
    offset[0] = x;
    apply_render_position_vector(offset);
}

static inline void toggle(DigitRecord *record)
{
    record->flags ^= 1;
}

static inline void hide_digit(DigitRecord **records, s32 i)
{
    if (records[i] != NULL) {
        enqueue_render_graph_record(records[i], 1);
        records[i] = NULL;
    }
}

#pragma opt_lifetimes off

/* Draws a number of up to three digits with the pictures of a font, and hides the digits that are not used.
 */
void func_0023C4B0(DigitRecord **records, s32 side, s32 value, s32 kind, f32 frame)
{
    Globals *globals;
    DigitRecord **slot;
    s32 i;
    s32 digits[3];
    globals = D_00427A04;
    if (!records)
        return;
    split_digits(digits, value);
    if (side & 1) {
        for (i = 2; i >= 0; i--) {
            if (digits[i] != -1) {
                if (i != 2)
                    move_by(-18.0f);
                slot = &records[i];
                if (*slot == NULL) {
                    *slot = acquire_render_record_buffer(globals->panel->timelines[side * 3 + kind + 0x34],
                                                         frame);
                } else {
                    toggle(*slot);
                    push_render_state_record(0);
                    build_render_record_from_timeline(globals->panel->timelines[side * 3 + kind + 0x34],
                                                      *slot, frame);
                    pop_render_state_record();
                }
                (*slot)->left = digits[i] % 5 * 24.0f;
                (*slot)->right = (*slot)->left + 24.0f;
                (*slot)->top = digits[i] / 5 * 24.0f;
                (*slot)->bottom = (*slot)->top + 24.0f;
            } else {
                hide_digit(records, i);
            }
        }
    } else {
        for (i = 0; i < 3; i++) {
            if (digits[i] != -1) {
                slot = &records[i];
                if (*slot == NULL) {
                    *slot = acquire_render_record_buffer(globals->panel->timelines[side * 3 + kind + 0x34],
                                                         frame);
                } else {
                    toggle(*slot);
                    push_render_state_record(0);
                    build_render_record_from_timeline(globals->panel->timelines[side * 3 + kind + 0x34],
                                                      *slot, frame);
                    pop_render_state_record();
                }
                (*slot)->left = digits[i] % 5 * 24.0f;
                (*slot)->right = (*slot)->left + 24.0f;
                (*slot)->top = digits[i] / 5 * 24.0f;
                (*slot)->bottom = (*slot)->top + 24.0f;
                if (i != 2)
                    move_by(18.0f);
            } else {
                hide_digit(records, i);
            }
        }
    }
}
