#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Step {
    s16 value;
    s16 frames;
} Step;

typedef struct Pad {
    u16 buttons;
    u8 unknown_02[0xB6];
} Pad;

typedef struct Stick {
    s8 value;
    u8 unknown_01[0xB7];
} Stick;

typedef struct Input {
    f32 axes[3][4];
    f32 position;
    u8 unknown_34[4];
    f32 other_position;
    u8 unknown_3C[4];
    f32 height;
    s16 pad;
    u8 unknown_46[0xA];
    s32 is_mirrored;
    u8 unknown_54[4];
    s32 indices[3];
    Step steps[3][32];
    u8 unknown_1E4[0x22C];
    s32 frame;
    s32 total;
    u8 unknown_418[4];
    s32 state;
} Input;

extern Pad D_0058664C[], D_005866AC[], D_0058664E[], D_005866AE[];
extern Stick D_0058665A[], D_0058665B[], D_005866AA[], D_005866AB[];
extern f32 normalize_vector3_in_place(f32 *);
extern f32 dot_product_xyz(const f32 *, const f32 *);

static inline void record_step(Input *input, Step *steps, s32 *index, s32 value)
{
    if (value != steps[*index].value) {
        *index = (*index + 1) & 31;
        steps[*index].value = value;
        steps[*index].frames = input->is_mirrored > 0 ? -1 : 1;
    } else {
        s16 *frames = &steps[*index].frames;
        if (*frames < 0) {
            if (*frames > -0x7FFF)
                (*frames)--;
        } else if (*frames < 0x7FFF) {
            (*frames)++;
        }
    }
}

/* Records which way the stick and the buttons were pushed, seen from the camera, in the input history. */
void func_001AB750(Input *input)
{
    f32 side[4];
    f32 up[4];
    f32 depth[4];
    f32 direction[4];
    Step *side_steps = input->steps[0];
    Step *up_steps = input->steps[1];
    Step *depth_steps = input->steps[2];
    s32 x = 0;
    s32 y = 0;
    s32 z = 0;
    s16 pad = input->pad;
    u16 held = D_0058664C[pad].buttons | D_005866AC[pad].buttons;
    u16 pressed = D_0058664E[pad].buttons | D_005866AE[pad].buttons;
    side[0] = input->position - input->other_position;
    side[1] = 0.0f;
    side[2] = 0.0f;
    side[3] = 1.0f;
    up[0] = 0.0f;
    up[1] = input->position - input->other_position;
    up[2] = 0.0f;
    up[3] = 1.0f;
    depth[0] = 0.0f;
    depth[1] = input->height;
    depth[2] = 0.0f;
    depth[3] = 1.0f;
    normalize_vector3_in_place(side);
    normalize_vector3_in_place(up);
    normalize_vector3_in_place(depth);
    if ((pressed & 0xF0) == (held & 0xF0)) {
        vu_copy(input->axes[0], side);
        vu_copy(input->axes[1], up);
        vu_copy(input->axes[2], depth);
    } else if (dot_product_xyz(side, input->axes[0]) <= 0.3f) {
        vu_copy(input->axes[0], side);
        vu_copy(input->axes[1], up);
        vu_copy(input->axes[2], depth);
    }
    if (D_0058665A[input->pad].value != 0 || D_0058665B[input->pad].value != 0) {
        direction[0] = D_005866AA[input->pad].value;
        direction[1] = -D_005866AB[input->pad].value;
        direction[2] = 0.0f;
        direction[3] = 1.0f;
        normalize_vector3_in_place(direction);
        {
            f32 amount = dot_product_xyz(direction, input->axes[0]);
            if (amount < -0.28f)
                x = 1;
            else if (!(amount < 0.28f))
                x = -1;
        }
        {
            f32 amount = dot_product_xyz(direction, input->axes[1]);
            if (amount < -0.35f)
                y = -1;
            else if (!(amount < 0.35f))
                y = 1;
        }
        {
            f32 amount = dot_product_xyz(direction, input->axes[2]);
            if (amount < -0.35f)
                z = -1;
            else if (!(amount < 0.35f))
                z = 1;
        }
    }
    if (held & 0x10) {
        direction[0] = 0.0f;
        direction[1] = -1.0f;
        direction[2] = 0.0f;
        direction[3] = 1.0f;
        {
            f32 amount = dot_product_xyz(direction, input->axes[0]);
            if (amount < -0.28f)
                x = 1;
            else if (!(amount < 0.28f))
                x = -1;
        }
        {
            f32 amount = dot_product_xyz(direction, input->axes[1]);
            if (amount < -0.35f)
                y = 1;
            else if (!(amount < 0.35f))
                y = -1;
        }
        {
            f32 amount = dot_product_xyz(direction, input->axes[2]);
            if (amount < -0.35f)
                z = 1;
            else if (!(amount < 0.35f))
                z = -1;
        }
    } else if (held & 0x40) {
        direction[0] = 0.0f;
        direction[1] = 1.0f;
        direction[2] = 0.0f;
        direction[3] = 1.0f;
        {
            f32 amount = dot_product_xyz(direction, input->axes[0]);
            if (amount < -0.28f)
                x = 1;
            else if (!(amount < 0.28f))
                x = -1;
        }
        {
            f32 amount = dot_product_xyz(direction, input->axes[1]);
            if (amount < -0.35f)
                y = 1;
            else if (!(amount < 0.35f))
                y = -1;
        }
        {
            f32 amount = dot_product_xyz(direction, input->axes[2]);
            if (amount < -0.35f)
                z = 1;
            else if (!(amount < 0.35f))
                z = -1;
        }
    }
    if (held & 0x80) {
        direction[0] = -1.0f;
        direction[1] = 0.0f;
        direction[2] = 0.0f;
        direction[3] = 1.0f;
        {
            f32 amount = dot_product_xyz(direction, input->axes[0]);
            if (amount < -0.28f)
                x = 1;
            else if (!(amount < 0.28f))
                x = -1;
        }
        {
            f32 amount = dot_product_xyz(direction, input->axes[1]);
            if (amount < -0.35f)
                y = -1;
            else if (!(amount < 0.35f))
                y = 1;
        }
    } else if (held & 0x20) {
        direction[0] = 1.0f;
        direction[1] = 0.0f;
        direction[2] = 0.0f;
        direction[3] = 1.0f;
        {
            f32 amount = dot_product_xyz(direction, input->axes[0]);
            if (amount < -0.28f)
                x = 1;
            else if (!(amount < 0.28f))
                x = -1;
        }
        {
            f32 amount = dot_product_xyz(direction, input->axes[1]);
            if (amount < -0.35f)
                y = -1;
            else if (!(amount < 0.35f))
                y = 1;
        }
    }
    if (input->frame == 0)
        input->state = 0;
    input->frame++;
    input->total++;
    record_step(input, side_steps, &input->indices[0], x);
    record_step(input, up_steps, &input->indices[1], y);
    record_step(input, depth_steps, &input->indices[2], z);
}
