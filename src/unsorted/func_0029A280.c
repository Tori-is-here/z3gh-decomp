#include "m2c_prelude.h"
#include "task_callback.h"
#include "vu_inline.h"

typedef struct Vector {
    f32 x, y, z, w;
} Vector;

typedef struct Pad {
    u16 buttons;
    u8 unknown_02[8];
    s8 left_x, left_y, right_x, right_y;
    u8 unknown_0E[0xAA];
} Pad;

typedef struct Frame {
    u8 unknown_00[8];
    s32 length;
    s32 unknown_0C;
} Frame;

typedef struct MotionSet {
    u8 unknown_00[0x14];
    Frame *frames;
} MotionSet;

typedef struct Object {
    u8 unknown_000[0x46C];
    MotionSet *motions[1];
} Object;

typedef struct Motion {
    Object *object;
    s32 number;
    f32 length, time, blend;
} Motion;

typedef struct Place {
    s32 sound;
    u32 flags;
    s32 text;
    s32 unknown_0C;
    Vector position;
} Place;

typedef struct Target {
    Vector screen;
    Vector view;
    Place *place;
} Target;

typedef struct Scene {
    u8 unknown_0000[0x11C0];
    Vector position;
    s32 angle;
    u8 unknown_11D4[0x12];
    s8 is_other;
} Scene;

typedef struct World {
    u8 unknown_000[0xE10];
    s32 sounds[8];
} World;

typedef struct Point {
    s16 x, y;
} Point;

typedef struct Request {
    u8 unknown_00[0x10];
    s32 mode;
    s32 enabled;
    u8 unknown_18[0x18];
} Request;

extern s8 D_0046A5D6[];
extern Pad D_0058664E[];
extern f32 D_0042803C;
extern f32 D_004960D0[];
extern World D_0055EC10;
extern void *D_0055EC60[], *D_0055EC7C[], *D_0055EC8C[], *D_0055EC98[], *D_0055ECA4[], *D_0055ECB4[];
extern Scene *volatile D_0055ECC4[];
extern Motion D_0055ECCC;
extern s32 D_0055ECE8[], D_0055ECEC[];
extern Place *D_0055ECF8[];
extern s32 D_0055ED24[], D_0055ED28[];
extern Target *D_0055EDF4[];
extern Place *D_0055FA00[];
extern Vector D_0055FA10;
extern s32 D_0055FA24[];
extern void advance_hyper_control_transition_after_fade(void *);
extern f32 atan2f(f32, f32);
extern void begin_fade_increment_with_callbacks(s32, void *, s32);
extern void collect_render_node_graph(void *, s32);
extern f32 distance_between_xyz_points(void *, void *);
extern s32 func_00122108(s32);
extern s32 func_00145040(s32, s32, s32, s32);
extern s32 func_00145200(s32, s32, f32);
extern s32 func_00145330(s32, s32, s32, s32, f32, f32, f32);
extern s32 func_00145650(s32, s32, s32, s32);
extern void func_00294FF0(void *, s32, void *);
extern void func_002952A0(void *, void *, void *, void *, const void *, s32, s32, s32);
extern void func_00297CE0(void);
extern void func_00297DE0(void);
extern void func_00298030(void);
extern void func_002986E0(Scene *);
extern void func_00299440(void *);
extern void func_00299D90(void *);
extern void func_002A1060(void);
extern void func_002A1120(s32, s32, s32);
extern void func_002B0A00(s32);
extern void func_002BD7D0(u64, u8);
extern void func_002C7000(void *);
extern void func_002C7BD0(Request *);
extern void *memset(void *, s32, u32);
extern f32 normalize_vector3_in_place(void *);
extern void retire_tcb_record(void *);

static inline f32 get_stick(s8 *first, s8 *second)
{
    s32 value = *first;

    if (func_00122108(value) < func_00122108(*second))
        value = *second;
    if (value > 32)
        value -= 32;
    else if (value < -32)
        value += 32;
    else
        value = 0;
    return value / 96.0f;
}

static inline void play_sound(s32 bank, s32 number)
{
    func_00145200(bank, 0, D_004960D0[0]);
    if (!(D_004960D0[0] <= 0.0f))
        func_00145040(bank, 0, number, 0);
}

static inline void remove_window(void)
{
    if (D_0055ECB4[0] != NULL) {
        collect_render_node_graph(D_0055ECB4[0], 1);
        D_0055ECB4[0] = NULL;
    }
    if (D_0055EC7C[0] != NULL) {
        retire_tcb_record(D_0055EC7C[0]);
        D_0055EC7C[0] = NULL;
    }
}

static inline void remove_text(void)
{
    if (D_0055ECEC[0] != -1) {
        func_002A1060();
        D_0055ECEC[0] = -1;
    }
}

static inline void show_text(Place *place)
{
    if (place->text == -1) {
        func_002A1060();
        D_0055ECEC[0] = -1;
    } else if (D_0055ECEC[0] != place->text) {
        func_002A1120(0x9300, 0x20000, place->text);
        D_0055ECEC[0] = place->text;
    }
}

static inline void stop_sounds(void)
{
    s32 i;

    for (i = 0; i < 8; i++)
        func_00145650(1, 0x11122233 + i, 0, D_0055EC10.sounds[i]);
}

static inline s16 get_angle(Place *place)
{
    Vector direction;

    vu_subtract(&direction, &place->position, &D_0055ECC4[0]->position);
    direction.y = 0.0f;
    direction.x = -direction.x;
    direction.z = -direction.z;
    normalize_vector3_in_place(&direction);
    return 32768.0f * atan2f(direction.x, direction.z) / 3.1415927f;
}

static inline void turn_to(Place *place)
{
    s16 angle = get_angle(place);
    Scene *scene = D_0055ECC4[0];

    D_0055ED24[0] += angle - scene->angle;
    scene->angle = angle;
}

static inline void start_motion(s32 number, f32 blend)
{
    Object *object = D_0055ECCC.object;

    D_0055ECCC.number = number;
    D_0055ECCC.time = 0.0f;
    D_0055ECCC.length = object->motions[(number >> 16) - 1]->frames[number & 0xFFFF].length;
    D_0055ECCC.blend = blend;
}

/* Handles the controls of the story map: turning, choosing a place and starting the way there. */
void func_0029A280(void *task)
{
    s32 controller = D_0046A5D6[0];
    s32 buttons = D_0058664E[controller].buttons;
    f32 x = get_stick(&D_0058664E[controller].left_x, &D_0058664E[controller].right_x);
    f32 y = get_stick(&D_0058664E[controller].left_y, &D_0058664E[controller].right_y);
    s32 step;
    s16 pitch;
    s16 yaw;
    s32 rise;
    Place *place;

    {
        f32 time = D_0042803C;

        step = 192.0f * x * time;
    }
    {
        Scene *scene = D_0055ECC4[0];

        scene->angle = (scene->angle - step) & 0xFFFF;
    }
    D_0055ED24[0] = (D_0055ED24[0] - step) & 0xFFFF;
    yaw = (s16)D_0055ED24[0] * 15 >> 4;
    D_0055ED24[0] = (u16)yaw;
    rise = 96.0f * y * D_0042803C;
    D_0055ED28[0] = (D_0055ED28[0] + rise) & 0xFFFF;
    pitch = D_0055ED28[0];
    if (pitch < -0x1400)
        D_0055ED28[0] = 0xEC00;
    else if (pitch > 0xC00)
        D_0055ED28[0] = 0xC00;
    func_002986E0(D_0055ECC4[0]);
    func_002C7000(&D_0055EC10);
    if (D_0055EDF4[0] == NULL) {
        if (D_0055FA00[0] != NULL) {
            remove_window();
            D_0055FA00[0] = NULL;
            func_00145650(1, 0x11122234, 0, D_0055FA24[0]);
        }
        remove_text();
    } else if (D_0055EDF4[0]->place != D_0055FA00[0]) {
        Target *target = D_0055EDF4[0];

        if (target != NULL) {
            Point points[4] = {{263, 4}, {-32767, -1}, {255, 0}, {0, 0}};

            if (D_0055ECC4[0]->is_other) {
                if (!(D_004960D0[0] <= 0.0f)) {
                    func_00145650(1, 0x11122234, 0, D_0055FA24[0]);
                    func_00145330(1, 0x11122234, 0, 6, D_004960D0[0], 0.0f, 0.0f);
                    D_0055FA24[0] = 6;
                }
                play_sound(1, 16);
                play_sound(1, 7);
            } else {
                play_sound(1, 5);
                play_sound(1, 7);
            }
            if (D_0055ECC4[0]->is_other)
                points[1].x = -0x8000;
            func_002952A0(D_0055EC60, D_0055EC8C, D_0055EC98, D_0055ECA4, points, 0x9200, 0x20000, 0x300000);
            func_00294FF0(D_0055EC7C[0], 0, &D_0055FA10);
            target = D_0055EDF4[0];
            D_0055FA00[0] = target->place;
            place = target->place;
            show_text(place);
        } else {
            remove_window();
            D_0055FA00[0] = NULL;
            remove_text();
        }
    }
    if (D_0055EDF4[0] != NULL)
        vu_copy(&D_0055FA10, D_0055EDF4[0]);
    func_00298030();
    if (buttons & 1) {
        func_002BD7D0(0x0004004000007000, 1 << D_0046A5D6[0]);
        return;
    }
    if (buttons & 0x1800) {
        stop_sounds();
        func_00297DE0();
        set_task_callback(task, advance_hyper_control_transition_after_fade);
    } else if (buttons & 0x4000) {
        place = D_0055FA00[0];

        if (place != NULL) {
            stop_sounds();
            func_00297DE0();
            D_0055ECF8[0] = place;
            if (distance_between_xyz_points(&place->position, &D_0055ECC4[0]->position) < 1500.0f) {
                turn_to(place);
                start_motion(0x10007, 5.0f);
                play_sound(1, 9);
                func_002B0A00(place->sound);
                begin_fade_increment_with_callbacks(10, func_00297CE0, 0);
                D_0055ECE8[0] = 7;
                set_task_callback(task, func_00299440);
            } else {
                Request request;

                turn_to(place);
                start_motion(0x10005, 5.0f);
                func_002B0A00(place->sound);
                set_task_callback(task, func_00299D90);
                memset(&request, 0, sizeof(request));
                request.mode = 5;
                request.enabled = 0;
                func_002C7BD0(&request);
            }
        }
    }
}
