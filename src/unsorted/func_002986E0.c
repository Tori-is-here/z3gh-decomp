#include "m2c_prelude.h"
#include "vector_math.h"
#include "vu_inline.h"

typedef union {
    s128 align;
    f32 v[4];
} HyperVector;
typedef struct HyperRecord {
    s32 kind;
    u32 flags;
    u8 reserved08[8];
    f32 position[4];
    u8 remaining[32];
} HyperRecord;
typedef struct HyperProjection {
    HyperVector screen;
    HyperVector view;
    HyperRecord *record;
    u8 reserved24[12];
} HyperProjection;
extern const u8 D_0055EDB0[];
extern const u8 *g_mode_reset_word_00428454;
extern u8 *D_0055ECC4[];
typedef struct HyperList {
    s32 count;
    HyperProjection *nearest;
    u8 pad[8];
    HyperProjection items[64];
} HyperList;
extern HyperList D_0055EDF0;
extern f32 D_004280AC;
extern f32 D_004280B0;
extern s32 func_00134880(const f32 position[4], f32 *, f32 *, f32 *);
extern s32 evaluate_hyper_control_condition_record(u8 *);
extern s32 push_vu_register_state(const void *);
extern s32 pop_vu_register_states(u32);
inline static f32 absolute(f32 value)
{
    asm volatile { abs.s value, value }

    return value;
}

void func_002986E0(u8 *context)
{
    f32 x;
    f32 y;
    f32 z;
    HyperVector vector;
    s32 i;
    HyperRecord *record;
    f32 best_x;
    f32 best_y;
    f32 wraps;
    f32 width;
    f32 half_width;
    HyperRecord *first_record;
    HyperProjection *out;
    push_vu_register_state(D_0055EDB0);
    first_record = (HyperRecord *)(context + 0x80);
    D_0055EDF0.count = 0;
    D_0055EDF0.nearest = 0;
    out = D_0055EDF0.items;
    best_x = 100000.0f;
    best_y = best_x;
    wraps = (f32)(*((const s8 *)(g_mode_reset_word_00428454 + 0x1AE0)));
    width = 4000.0f * wraps;
    half_width = 2000.0f * wraps;
    record = first_record;
    i = 0;
    while (i < 64) {
        if ((record->kind != (-1)) && (record->flags & 3)) {
            {
                f32 *dst = vector.v;
                const f32 *pos = record->position;
                vu_subtract(dst, (void *)pos, (void *)((const f32 *)(D_0055ECC4[0] + 0x11C0)));
            }
            {
                if (vector.v[0] < (-half_width)) {
                    vector.v[0] = vector.v[0] + width;
                } else {
                    if (!(vector.v[0] <= half_width)) {
                        vector.v[0] = vector.v[0] - width;
                    }
                }
            }
            {
                if (vector.v[2] < (-half_width)) {
                    vector.v[2] = vector.v[2] + width;
                } else {
                    if (!(vector.v[2] <= half_width)) {
                        vector.v[2] = vector.v[2] - width;
                    }
                }
            }
            if (length_xyz(vector.v) <= 3000.0f) {
                {
                    f32 *dst = vector.v;
                    const f32 *pos = record->position;
                    vu_transform_point(dst, (void *)pos);
                }
                vector.v[1] = -vector.v[1];
                vector.v[2] = -vector.v[2];
                if (func_00134880(vector.v, &x, &y, &z) &&
                    evaluate_hyper_control_condition_record((u8 *)record)) {
                    out->screen.v[0] = x;
                    out->screen.v[1] = y;
                    out->screen.v[2] = z;
                    out->screen.v[3] = 1.0f;
                    {
                        HyperVector *dst = &out->view;
                        vu_copy(dst, (void *)vector.v);
                    }
                    out->record = record;
                    ++out;
                    ++D_0055EDF0.count;
                    x = absolute(x - (0.5f * D_004280AC));
                    y = absolute(y - (0.5f * D_004280B0));
                    if (x <= best_x) {
                        if ((x != best_x) || (y < best_y)) {
                            best_x = x;
                            best_y = y;
                            D_0055EDF0.nearest = out - 1;
                        }
                    }
                }
            }
        }
        ++i;
        ++record;
    }

    pop_vu_register_states(1);
}
