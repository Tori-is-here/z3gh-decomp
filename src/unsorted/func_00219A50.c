#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct {
    f32 lane[4];
} Vector;

typedef struct Character Character;

struct Character {
    u8 unknown_0000[0x7B0];
    Vector joints[32];
    u8 unknown_09B0[0x9A4];
    Character *opponent;
    u8 unknown_1358[0xCD8];
};

typedef struct {
    u8 unknown_0000[0x830];
    Character characters[4];
} RenderData;

typedef struct {
    Vector *position;
    Vector *direction;
    u8 unknown_08[8];
    s32 character;
    s32 joint;
    s32 target_joint;
    u8 unknown_1C[4];
    s16 type;
    s16 unknown_22;
    s16 unknown_24;
} ShotRequest;

extern RenderData *g_render_data_base;
extern void (*D_004212F4[])(ShotRequest *request);

extern void func_0020FA70(Vector *output);
extern void normalize_vector3_in_place(Vector *vector);

static inline void interpolate(f32 fraction, const Vector *first, Vector *output, const Vector *second)
{
    u32 bits;

    /* VU0 macro code */
    asm volatile {
        lqc2 vf1, 0(first)
        lqc2 vf2, 0(second)
        mfc1 bits, fraction
        nop
        qmtc2 bits, vf3
        vsub.xyz vf2, vf2, vf1
        vaddax.xyz ACC, vf1, vf0x
        vmaddx.xyz vf1, vf2, vf3x
        sqc2 vf1, 0(output)
    }
}

static inline void copy_vector(const Vector *source, Vector *output)
{
    /* VU0 macro code */
    asm volatile {
        lqc2 vf1, 0(source)
        sqc2 vf1, 0(output)
    }
}

static inline s32 get_target_joint(ShotRequest *request)
{
    return request->target_joint;
}

static inline Vector *get_opponent_joints(Character *character)
{
    return character->opponent->joints;
}

void func_00219A50(ShotRequest *request)
{
    s32 index = request->character;
    s32 joint = request->joint;
    s32 target_joint = get_target_joint(request);
    Character *character = &g_render_data_base->characters[index];
    Vector position;
    Vector direction;
    Vector view;

    if (target_joint != -1) {
        interpolate(0.2f, &character->joints[joint], &position, &character->opponent->joints[target_joint]);
    } else {
        copy_vector(&character->joints[joint], &position);
    }
    vu_subtract(&direction, get_opponent_joints(character), &character->joints[0]);
    normalize_vector3_in_place(&direction);
    func_0020FA70(&view);
    request->direction = &view;
    request->position = &position;
    request->type = 10;
    request->unknown_22 = 0;
    request->unknown_24 = 0;
    D_004212F4[0](request);
}
