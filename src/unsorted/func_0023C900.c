#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct DigitRecord {
    s32 unknown_00;
    s32 flags;
    u8 unknown_08[0x38];
    f32 left, top, right, bottom;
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
    s32 divisor = 1000;
    s32 is_started = 0;
    s32 i;
    if (value > 9999)
        value = 9999;
    for (i = 0; i < 4; i++) {
        digits[i] = value / divisor;
        value %= divisor;
        divisor /= 10;
        if (digits[i] == 0) {
            if (!is_started)
                digits[i] = -1;
        } else {
            is_started = 1;
        }
    }
}

static inline void move_by(f32 x)
{
    f32 offset[4] __attribute__((aligned(16)));
    vu_clear(offset);
    offset[0] = x;
    apply_render_position_vector(offset);
}

static inline void show_digit(DigitRecord **record, s32 *digit, s32 side, s32 kind, f32 frame,
                              Globals *globals)
{
    if (*record == NULL) {
        *record = acquire_render_record_buffer(globals->panel->timelines[kind + side * 3 + 0x40], frame);
    } else {
        (*record)->flags ^= 1;
        push_render_state_record(0);
        build_render_record_from_timeline(globals->panel->timelines[kind + side * 3 + 0x40], *record, frame);
        pop_render_state_record();
    }
    (*record)->left = 24.0f * (*digit % 5);
    (*record)->right = 24.0f + (*record)->left;
    (*record)->top = 24.0f * (*digit / 5);
    (*record)->bottom = 24.0f + (*record)->top;
}

static inline void hide_digit(DigitRecord **record)
{
    if (*record) {
        enqueue_render_graph_record(*record, 1);
        *record = NULL;
    }
}

void func_0023C900(DigitRecord **records, s32 side, s32 value, s32 kind, f32 frame)
{
    Globals *globals = D_00427A04;
    s32 digits[4];
    s32 i, j;
    if (!records)
        return;
    split_digits(digits, value);
    if (side & 1) {
        for (i = 4 - 1; i >= 0; i--) {
            if (digits[i] != -1) {
                if (i != 4 - 1)
                    move_by(-18.0f);
                show_digit(&records[i], &digits[i], side, kind, frame, globals);
            } else {
                hide_digit(&records[i]);
            }
        }
    } else {
        for (j = 0; j < 4; j++) {
            if (digits[j] != -1) {
                show_digit(&records[j], &digits[j], side, kind, frame, globals);
                if (j != 4 - 1)
                    move_by(18.0f);
            } else {
                hide_digit(&records[j]);
            }
        }
    }
}
