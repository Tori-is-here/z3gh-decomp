#include "m2c_prelude.h"
#include "vu_inline.h"
extern u8 *g_render_data_base;
extern void reset_character_meta_control_state(s32);
extern void clear_collision_state_bit_0(void);
extern void func_001B25E0(s32, f32, f32);
extern f32 func_00200FE0(f32, f32);
extern void dispatch_character_state_action(void *, s32);
extern void func_001AA3A0(s32, void *);
extern void func_0021A570(s32, void *);
extern void *memset(void *, s32, u32);
extern void func_001EA470(s32, s32, u32, s32 *, f32, f32);
extern void func_0022AA80(s32, s32 *);
extern void reset_character_shot_control_runtime(void);
static inline void vu_interpolate(void *out, void *first, void *second, f32 rate)
{
    f32 value = rate;
    u32 bits;
    asm volatile {
        lqc2 vf1, 0(first)
        lqc2 vf2, 0(second)
        mfc1 bits, value
        qmtc2 bits, vf3
        vsub.xyz vf2, vf2, vf1
        vaddax.xyz ACC, vf1, vf0x
        vmaddx.xyz vf1, vf2, vf3x
        sqc2 vf1, 0(out)
    }
}
typedef struct Vector { f32 x, y, z, w; } Vector;
typedef struct Actor { u8 unknown_00[0x40]; Vector position; u8 unknown_50[0xE0]; Vector target; } Actor;
typedef struct Camera { Vector eye, target; } Camera;
typedef struct Request { u8 unknown_00[0x20]; s32 unknown_20, unknown_24, unknown_28; u8 unknown_2C[0x24]; } Request;
static inline void move_by(Vector *vector, Vector *origin)
{
    vu_subtract(vector, vector, origin);
}
static inline void move_vector(Vector *vector, Vector *origin, f32 height)
{
    vu_subtract(vector, vector, origin);
    vector->y += 60.0f + height;
}
static inline void place_effect(Actor *actor, Vector *origin, f32 height)
{
    struct { Vector *position; s32 unknown_04, unknown_08, unknown_0C, unknown_10[8]; } packet;
    Vector position;
    vu_subtract(&position, &actor->target, origin);
    packet.position = &position;
    packet.unknown_0C = 1;
    position.y += 60.0f + height;
    func_0021A570(12, &packet);
}
static inline void start_request(void)
{
    Request request;
    memset(&request, 0, sizeof(request));
    request.unknown_24 = 1;
    request.unknown_28 = 3;
    request.unknown_20 = 0;
    func_001AA3A0(1, &request);
}
static inline void notify(void)
{
    s32 event[4];
    event[0] = -1;
    event[1] = 1;
    func_0022AA80(0x2E, event);
}
void func_0023AB40(Actor **actors)
{
    Vector center;
    u8 *render = g_render_data_base;
    Actor *first = actors[0];
    Actor *second;
    f32 height;
    *(Actor **)(render + 0x8974) = first;
    second = actors[1];
    *(Actor **)(render + 0x8978) = second;
    *(s8 *)(render + 0x8AED) = 1;
    reset_character_meta_control_state(0);
    clear_collision_state_bit_0();
    func_001B25E0(0, 0.8f, 0.005f);
    vu_interpolate(&center, &first->position, &second->position, 0.5f);
    height = func_00200FE0(center.x, center.z);
    move_by(&(*(Camera **)(render + 0x260))->eye, &center);
    (*(Camera **)(render + 0x260))->eye.y += 60.0f + height;
    move_by(&(*(Camera **)(render + 0x260))->target, &center);
    (*(Camera **)(render + 0x260))->target.y += 60.0f + height;
    move_vector(&first->position, &center, height);
    move_vector(&second->position, &center, height);
    dispatch_character_state_action(first, 0x1B);
    dispatch_character_state_action(second, 0x1B);
    func_001AA3A0(2, 0);
    place_effect(first, &center, height);
    start_request();
    func_001EA470(1, 0x1F, 0, 0, 0.0f, 1.0f);
    notify();
    reset_character_shot_control_runtime();
}
