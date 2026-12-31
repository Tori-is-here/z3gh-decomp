#include "m2c_prelude.h"
#include "task_callback.h"
#include "vu_inline.h"

typedef struct Vector {
    f32 x, y, z, w;
} Vector;

/* The fields are read as buttons that are held and buttons that were just pressed. */
typedef struct Pad {
    u8 unknown_00[0xC];
    u16 held, pressed;
    u8 unknown_10[8];
    s8 left_x, left_y, right_x, right_y;
    u8 unknown_1C[0x9C];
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

typedef struct Part {
    u8 unknown_00[0x30];
    s32 keys[3];
    s32 unknown_3C;
} Part;

typedef struct Track {
    s32 motion;
    s32 unknown_04;
    f32 time;
    f32 phase;
    Part *parts;
} Track;

typedef struct Object {
    u8 unknown_000[0x418];
    s32 part_count;
    Track track;
    u8 unknown_430[0x3C];
    MotionSet *motions[1];
} Object;

typedef struct Place {
    s32 sound;
    u32 flags;
    s32 text;
    s32 unknown_0C;
    Vector position;
} Place;

typedef struct Scene {
    u8 unknown_0000[0x11C0];
    Vector position;
    s32 angle;
    s32 unknown_11D4, unknown_11D8;
    u8 unknown_11DC[9];
    s8 has_large_map;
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
extern Pad D_00586640[];
extern f32 D_0042803C;
extern f32 D_00427C70, D_00427C74, D_00427C78, D_00427C7C;
extern s8 D_00428458;
extern s8 *g_mode_reset_word_00428454;
extern f32 D_004960D0[];
extern World D_0055EC10;
extern void *D_0055EC60[], *D_0055EC70[], *D_0055EC8C[], *D_0055EC98[], *D_0055ECA4[];
extern Scene *volatile D_0055ECC4[];
extern void *D_0055ECC8[];
extern Object *D_0055ECCC[];
extern s32 D_0055ECD0[];
extern f32 D_0055ECD4[], D_0055ECD8[], D_0055ECDC[];
extern s32 D_0055ECE0[];
extern f32 D_0055ECE4[];
extern s32 D_0055ECE8[], D_0055ECEC[], D_0055ECF0[], D_0055ECF4[];
extern Place *D_0055ECF8[];
extern s32 D_0055ECFC[], D_0055ED00[], D_0055ED04[], D_0055ED24[], D_0055ED28[], D_0055ED2C[];
extern f32 D_0055ED30[];
extern Vector D_0055ED50[];
extern u8 D_0055ED70[], D_0055EDB0[], g_mode_vu_render_state_context_003A7000[];
extern void advance_hyper_control_scene_transition(void *);
extern void begin_hyper_control_setup_after_ready(void *);
extern void update_hyper_control_transition_timer_and_gate(void *);
extern f32 atan2f(f32, f32);
extern void begin_fade_increment(s32, s32);
extern void begin_fade_increment_with_callbacks(s32, void *, s32);
extern s32 func_00145040(s32, s32, s32, s32);
extern s32 func_00145200(s32, s32, f32);
extern s32 func_00145330(s32, s32, s32, s32, f32, f32, f32);
extern s32 func_00145650(s32, s32, s32, s32);
extern void func_00294FB0(void *, s32, void *, s32);
extern void func_00295010(void *, void *, s32, s32);
extern void func_002952A0(void *, void *, void *, void *, const void *, s32, s32, s32);
extern void func_00297CE0(void);
extern void func_00297F00(void);
extern Place *func_002989D0(Scene *);
extern void func_00299440(void *);
extern void func_002A0DE0(s32);
extern void func_002A0DF0(void);
extern void func_002A0EF0(s32, s32, s32);
extern void func_002A1060(void);
extern void func_002A1120(s32, s32, s32);
extern void func_002A1250(void);
extern void func_002A12B0(s32, s32, s32);
extern void func_002B0460(void);
extern void func_002B0A00(s32);
extern void func_002BD7D0(u64, u8);
extern void func_002C7BD0(Request *);
extern void func_002C7C20(void);
extern void lookup_phase_sine_cosine(u32, f32 *, f32 *);
extern f32 normalize_vector3_in_place(void *);
extern void apply_motion_object_blend(Object *, f32, f32);
extern void configure_view_projection_state(f32 *, f32, f32);
extern void fill_default_view_projection_parameters(f32 *);
extern void func_001347C0(s32);
extern void func_0013C200(s32);
extern void func_00296EF0(void);
extern void func_00297060(void);
extern void func_00298270(void);
extern void func_002C74F0(void);
extern void func_002C7560(void);
extern void func_002C7920(void *);
extern void install_character_transform_resource_context(Object *);
extern void pop_vu_register_states(s32);
extern void prepare_and_draw_character_components(void *, s32);
extern void push_vu_register_state(void *);
extern void rotate_loaded_vu_matrix_pair_about_y(s32);
extern void set_shared_render_aux_vector(void *);
extern void transform_four_vectors_with_two_global_matrices(void *);
extern void update_motion_parameter_sets(Object *, s32);

static inline f32 absolute(f32 value)
{
    asm volatile { abs.s value, value }
    return value;
}

static inline s32 trim(s32 value)
{
    if (value > 32)
        value -= 32;
    else if (value < -32)
        value += 32;
    else
        value = 0;
    return value;
}

static inline void play_sound(s32 bank, s32 number)
{
    func_00145200(bank, 0, D_004960D0[0]);
    if (!(D_004960D0[0] <= 0.0f))
        func_00145040(bank, 0, number, 0);
}

static inline void play_loop(s32 index, s32 number)
{
    if (!(D_004960D0[0] <= 0.0f)) {
        func_00145650(1, 0x11122233 + index, 0, D_0055EC10.sounds[index]);
        func_00145330(1, 0x11122233 + index, 0, number, D_004960D0[0], 0.0f, 0.0f);
        D_0055EC10.sounds[index] = number;
    }
}

static inline void stop_loops(void)
{
    s32 i;

    for (i = 0; i < 8; i++)
        func_00145650(1, 0x11122233 + i, 0, D_0055EC10.sounds[i]);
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

static inline void turn_to(Place *place, Vector *from)
{
    Vector direction;
    Scene *scene;
    s16 angle;

    vu_subtract(&direction, &place->position, from);
    direction.y = 0.0f;
    direction.x = -direction.x;
    direction.z = -direction.z;
    normalize_vector3_in_place(&direction);
    angle = 32768.0f * atan2f(direction.x, direction.z) / 3.1415927f;
    scene = D_0055ECC4[0];
    D_0055ED24[0] += angle - scene->angle;
    scene->angle = angle;
}

static inline void start_motion(Object *object, s32 number, f32 blend)
{
    D_0055ECD0[0] = number;
    D_0055ECD8[0] = 0.0f;
    D_0055ECD4[0] = object->motions[(number >> 16) - 1]->frames[number & 0xFFFF].length;
    D_0055ECDC[0] = blend;
}

/* The same as play_loop; the variable for the bank decides where the compiler loads it. */
static inline void play_first_loop(s32 index, s32 number)
{
    s32 bank = 1;

    if (!(D_004960D0[0] <= 0.0f)) {
        func_00145650(bank, 0x11122233 + index, 0, D_0055EC10.sounds[index]);
        func_00145330(bank, 0x11122233 + index, 0, number, D_004960D0[0], 0.0f, 0.0f);
        D_0055EC10.sounds[index] = number;
    }
}

static inline void hide_map(void)
{
    func_002A1250();
    if (D_0055ECF0[0] != 0) {
        play_sound(0, 22);
        func_002A0DF0();
    }
}

static inline void turn(f32 amount, f32 y)
{
    f32 time = D_0042803C;
    s32 step = amount * time;
    Scene *scene = D_0055ECC4[0];
    s32 rise;
    s16 yaw;
    s16 pitch;

    scene->angle = (scene->angle - step) & 0xFFFF;
    D_0055ED24[0] = (D_0055ED24[0] - step) & 0xFFFF;
    yaw = D_0055ED24[0];
    yaw = yaw * 15 >> 4;
    D_0055ED24[0] = (u16)yaw;
    rise = 96.0f * y * D_0042803C;
    D_0055ED28[0] = (D_0055ED28[0] + rise) & 0xFFFF;
    pitch = D_0055ED28[0];
    if (pitch < -0x1400)
        D_0055ED28[0] = 0xEC00;
    else if (pitch > 0xC00)
        D_0055ED28[0] = 0xC00;
}

static inline void lean(f32 x)
{
    s16 target = 4096.0f * x;
    s16 half;

    D_0055ECE0[0] += (target - D_0055ECE0[0]) >> 1;
    half = target >> 1;
    D_0055ED2C[0] += (half - D_0055ED2C[0]) >> 3;
}

static inline void move(f32 *sine, f32 *cosine, f32 speed)
{
    D_0055ECC4[0]->position.x += *sine * speed;
    D_0055ECC4[0]->position.z += *cosine * speed;
}

static inline f32 slow_down(f32 speed, f32 rate)
{
    f32 old = D_0055ECE4[0];

    if (!(old <= speed) && !(old * rate <= speed)) {
        speed = old * rate;
        *(volatile f32 *)D_0055ECE4 = speed;
    } else {
        *(volatile f32 *)D_0055ECE4 = speed;
    }
    return speed;
}

static inline void bounce(void)
{
    D_0055ECE4[0] = 10.0f * D_0042803C;
    if (D_0055ED50[0].z < 5.0f)
        D_0055ED30[0] = -10.0f;
}

static inline void bounce_and_slow_down(void)
{
    D_0055ECE4[0] = 10.0f * D_0042803C;
    D_0055ECE8[0] = 4;
    if (D_0055ED50[0].z < 5.0f)
        D_0055ED30[0] = -10.0f;
}

static inline void wrap(f32 *value, f32 limit, f32 size)
{
    if (*value < -limit)
        *value += size;
    else if (*value > limit)
        *value -= size;
}

static inline void wrap_position(f32 *position)
{
    f32 width = g_mode_reset_word_00428454[0x1AE0];
    f32 size = 4000.0f * width;
    f32 limit = 2000.0f * width;

    wrap(&position[0], limit, size);
    wrap(&position[2], limit, size);
}

static inline void update_height(void)
{
    f32 height = D_0055ED50[0].z;
    f32 target = D_0055ED30[0];
    f32 up;
    f32 down;

    if (!(height < 0.0f) && !(target < 0.0f)) {
        up = D_00427C74;
        down = D_00427C70;
    } else {
        up = D_00427C78;
        down = D_00427C7C;
    }
    if (height < target) {
        height += up;
        if (!(height <= target))
            height = target;
        D_0055ED50[0].z = height;
    } else if (!(height <= target)) {
        height -= down;
        if (height < target)
            height = target;
        D_0055ED50[0].z = height;
    }
}

static inline void set_motion(Object *object, s32 motion)
{
    Track *track = &object->track;
    s32 i;

    if (track->motion != motion) {
        for (i = 0; i < object->part_count; i++) {
            track->parts[i].keys[0] = -1;
            track->parts[i].keys[1] = -1;
            track->parts[i].keys[2] = -1;
        }
        track->phase = -1.0f;
    }
    track->motion = motion;
}

static inline f32 step_blend(void)
{
    f32 blend = D_0055ECDC[0];

    if (!(blend <= D_0042803C)) {
        blend = D_0042803C / blend;
        D_0055ECDC[0] -= D_0042803C;
    } else {
        blend = 1.0f;
        D_0055ECDC[0] = 0.0f;
    }
    return blend;
}

static inline void advance_motion(void)
{
    Object *object;
    Scene *scene;

    D_0055ECD8[0] += D_0042803C;
    object = D_0055ECCC[0];
    while (D_0055ECD8[0] >= D_0055ECD4[0]) {
        switch (D_0055ECE8[0]) {
        case 2:
            start_motion(object, 0x10002, 0.0f);
            D_0055ECE8[0] = 3;
            break;
        case 6:
            scene = D_0055ECC4[0];
            scene->angle = (scene->angle + 0x8000) & 0xFFFF;
            D_0055ED24[0] = (D_0055ED24[0] + 0x8000) & 0xFFFF;
        case 4:
        case 8:
            start_motion(object, 0x10000, 0.0f);
            D_0055ECE8[0] = 0;
            break;
        default:
            D_0055ECD8[0] -= D_0055ECD4[0];
            break;
        }
    }
}

static inline void open_list(void)
{
    Point points[10] = {{3, 0},   {-0x8000, -1}, {4, 1},   {30, 31}, {5, 2},
                        {33, 34}, {6, 3},        {33, 34}, {255, 0}, {0, 0}};

    func_002952A0(D_0055EC60, D_0055EC8C, D_0055EC98, D_0055ECA4, points, 0x9200, 0x20000, 0x300000);
}

static inline void begin_view(void)
{
    f32 projection[24];

    fill_default_view_projection_parameters(projection);
    configure_view_projection_state(projection, 0.0f, 0.0f);
}

/* Flies the character over the story map: reads the sticks and buttons, enters places and draws the scene. */
void func_0029B730(void *task)
{
    f32 sine;
    f32 cosine;
    s32 controller = D_0046A5D6[0];
    s32 is_level = 0;
    s32 buttons;
    s32 value;
    f32 x;
    f32 y;
    f32 rise;
    Place *place;
    Object *object;

    y = -(f32)trim(D_00586640[controller].right_y) / 96.0f;
    value = D_00586640[controller].right_x;
    if (value > 32) {
        value -= 32;
        is_level = 1;
    } else if (value < -32) {
        value += 32;
        is_level = 1;
    } else {
        value = D_00586640[controller].left_x;
        if (value > 32) {
            value -= 32;
        } else if (value < -32) {
            value += 32;
        } else {
            value = 0;
            is_level = 1;
        }
    }
    x = value / 96.0f;
    rise = trim(D_00586640[controller].left_y) / 96.0f;
    if ((place = func_002989D0(D_0055ECC4[0])) != NULL) {
        show_text(place);
        if (place->flags & 4) {
            stop_loops();
            if (place->flags & 8) {
                D_0055ECF8[0] = place;
                D_0055ECE4[0] = 0.0f;
                object = D_0055ECCC[0];
                turn_to(place, &D_0055ECC4[0]->position);
                start_motion(object, 0x10007, 5.0f);
                play_sound(1, 9);
                func_002B0A00(place->sound);
                begin_fade_increment_with_callbacks(10, func_00297CE0, 0);
                D_0055ECE8[0] = 7;
                set_task_callback(task, func_00299440);
            } else {
                stop_loops();
                D_0055ECF8[0] = place;
                D_0055ECE4[0] = 0.0f;
                object = D_0055ECCC[0];
                turn_to(place, &D_0055ECC4[0]->position);
                start_motion(object, 0x10007, 5.0f);
                func_002B0A00(place->sound);
                begin_fade_increment(10, 0);
                D_0055ECE8[0] = 7;
                set_task_callback(task, func_00299440);
                D_0055ECE0[0] = 0;
                D_0055ED24[0] = 0;
                D_0055ED2C[0] = 0;
                D_0055ED00[0] = 0;
                D_0055ECFC[0] = 0;
                D_0055ECC4[0]->unknown_11D4 = -1;
                D_0055ECC4[0]->unknown_11D8 = -1;
                D_0055ED04[0] = 0;
                place = D_0055ECF8[0];
                if (place != NULL) {
                    D_0055ECC4[0]->position.x = place->position.x;
                    D_0055ECC4[0]->position.z = (*(Place *volatile *)D_0055ECF8)->position.z;
                }
                func_002C7C20();
                func_002B0460();
                set_task_callback(D_0055EC60[0], advance_hyper_control_scene_transition);
            }
            func_002A1250();
            if (D_0055ECF0[0] != 0)
                func_002A0DF0();
            return;
        }
    } else {
        remove_text();
    }
    buttons = D_00586640[D_0046A5D6[0]].pressed;
    if (buttons & 0x1000) {
        D_0055ECF0[0]++;
        if (D_0055ECC4[0]->has_large_map)
            D_0055ECF0[0] %= 3;
        else
            D_0055ECF0[0] &= 1;
        switch (D_0055ECF0[0]) {
        case 0:
            play_sound(0, 22);
            func_002A1250();
            func_002A0DF0();
            break;
        case 1:
            play_sound(1, 11);
            func_002A12B0(0x9100, 0x20000, 0);
            func_002A0EF0(0x9110, 0x20000, -1);
            break;
        case 2:
            play_sound(1, 11);
            func_002A12B0(0x9100, 0x20000, 1);
            break;
        }
        buttons = 0;
    }
    lookup_phase_sine_cosine(D_0055ECC4[0]->angle, &sine, &cosine);
    sine = -sine;
    cosine = -cosine;
    switch (D_0055ECE8[0]) {
    case 0:
    case 1: {
        f32 speed;

        if (y < 0.0f)
            y *= 0.8f;
        turn(192.0f * x, rise);
        D_0055ECE0[0] = 0;
        D_0055ED2C[0] = D_0055ED2C[0] * 7 >> 3;
        speed = y * (16.0f * D_0042803C * absolute(y));
        move(&sine, &cosine, speed);
        D_0055ECE4[0] = speed;
        if (D_0055ED50[0].z <= -9.9f)
            D_0055ED30[0] = 0.0f;
        object = D_0055ECCC[0];
        if (object->track.motion == 0x1000D)
            break;
        if (!(y <= 0.5f)) {
            start_motion(object, 0x10001, 10.0f);
            play_first_loop(0, 13);
            play_loop(1, 1);
            D_0055ECE8[0] = 2;
        } else if (x == 0.0f && y < -0.75f && (D_00586640[D_0046A5D6[0]].held & 0x400)) {
            start_motion(object, 0x1000D, 10.0f);
            play_sound(1, 14);
            D_0055ECE8[0] = 6;
        } else if (y < 0.0f && D_0055ECD0[0] != 0x10004) {
            start_motion(object, 0x10004, 18.0f);
        } else if (y == 0.0f && x == 0.0f && D_0055ECD0[0] != 0x10000) {
            start_motion(object, 0x10000, 10.0f);
        } else if (y == 0.0f && x > 0.0f && D_0055ECD0[0] != 0x10009) {
            start_motion(object, 0x10009, 15.0f);
        } else if (y == 0.0f && x < 0.0f && D_0055ECD0[0] != 0x1000A) {
            start_motion(object, 0x1000A, 15.0f);
        } else if (y > 0.0f && D_0055ECD0[0] != 0x10008) {
            start_motion(object, 0x10008, 20.0f);
        }
        if (y == 0.0f && x == 0.0f) {
            if (buttons & 8) {
                play_sound(0, 21);
                func_002A0DE0(0);
                D_0055ECF4[0] = 0;
                open_list();
                func_00295010(D_0055EC70[1], D_0055EC8C[0], 0x25, 0);
                func_00294FB0(D_0055EC70[1], 0, D_0055EC8C[0], 0x25);
                func_00295010(D_0055EC70[2], D_0055EC8C[0], 0x26, 0);
                func_00294FB0(D_0055EC70[2], 0, D_0055EC8C[0], 0x26);
                set_task_callback(task, begin_hyper_control_setup_after_ready);
            } else if (place != NULL && (buttons & 0x4000)) {
                D_0055ECF8[0] = place;
                turn_to(place, &D_0055ECC4[0]->position);
                start_motion(object, 0x10007, 10.0f);
                play_sound(1, 9);
                func_002B0A00(place->sound);
                begin_fade_increment_with_callbacks(10, func_00297CE0, 0);
                D_0055ECE8[0] = 7;
                set_task_callback(task, func_00299440);
                hide_map();
            } else if (buttons & 0x800) {
                func_00297F00();
                set_task_callback(task, update_hyper_control_transition_timer_and_gate);
                hide_map();
                play_loop(0, 17);
            } else if (buttons & 1) {
                u64 events = 0x000010000003F021;

                if (place != NULL)
                    events |= 0x0001000000000000;
                func_002BD7D0(events, 1 << D_0046A5D6[0]);
            }
        }
        break;
    }
    case 6:
        if (0.5f * D_0055ECD4[0] <= D_0055ECD8[0]) {
            if (!D_00428458) {
                play_sound(1, 15);
                D_00428458 = 1;
            }
            D_0055ED24[0] +=
                (s32)(((0x8000 - D_0055ED24[0]) & 0xFFFF) * (D_0042803C / (D_0055ECD4[0] - D_0055ECD8[0])));
        } else {
            D_00428458 = 0;
        }
        break;
    case 2: {
        f32 speed;

        if (y < 0.0f)
            y = 0.0f;
        turn(128.0f * x, rise);
        lean(x);
        speed = y * (16.0f * D_0042803C * y);
        speed = slow_down(speed, 0.9f);
        move(&sine, &cosine, speed);
        *(volatile f32 *)D_0055ECE4 = speed;
        break;
    }
    case 4: {
        f32 speed;

        turn(128.0f * x, rise);
        D_0055ECE0[0] >>= 1;
        D_0055ED2C[0] = D_0055ED2C[0] * 7 >> 3;
        speed = 0.95f * D_0055ECE4[0];
        move(&sine, &cosine, speed);
        D_0055ECE4[0] = speed;
        if (D_0055ED50[0].z <= -9.9f)
            D_0055ED30[0] = 0.0f;
        if (y < 0.0 && !(speed < 85.0f * D_0042803C) && D_0055ECD0[0] != 0x1000E) {
            play_sound(1, 4);
            stop_loops();
            start_motion(*(Object *volatile *)D_0055ECCC, 0x1000E, 5.0f);
            bounce();
        }
        break;
    }
    case 3: {
        f32 speed;

        turn(96.0f * x, rise);
        lean(x);
        speed = 0.0f;
        if (is_level && !(y <= 0.1f))
            y = 1.0f;
        if (!(y <= 0.0f))
            speed = y * (16.0f * D_0042803C * y);
        speed = slow_down(speed, 0.98f);
        move(&sine, &cosine, speed);
        object = D_0055ECCC[0];
        if (y < 0.0 && !(speed < 85.0f * D_0042803C)) {
            play_sound(1, 4);
            stop_loops();
            start_motion(object, 0x1000E, 5.0f);
            bounce_and_slow_down();
        } else if (y < 0.25f) {
            stop_loops();
            start_motion(object, 0x10003, 5.0f);
            D_0055ECE8[0] = 4;
        } else if (!(y < 0.9f) && (D_00586640[D_0046A5D6[0]].held & 0x400)) {
            Request request;

            play_sound(1, 2);
            play_loop(1, 3);
            start_motion(object, 0x1000C, 5.0f);
            D_0055ECE8[0] = 5;
            D_0055ED30[0] = 28.0f;
            request.mode = 0;
            request.enabled = 1;
            func_002C7BD0(&request);
        }
        break;
    }
    case 5: {
        f32 speed;

        turn(96.0f * x, rise);
        lean(x);
        if (is_level && !(y <= 0.1f))
            y = 1.0f;
        speed = 0.0f;
        if (!(y <= 0.0f))
            speed = y * (96.0f * D_0042803C * y);
        speed = slow_down(speed, 0.98f);
        move(&sine, &cosine, speed);
        if (!(D_0055ED50[0].z < 27.9f))
            D_0055ED30[0] = 0.0f;
        object = D_0055ECCC[0];
        if (y < 0.0f && !(speed < 85.0f * D_0042803C)) {
            play_sound(1, 4);
            stop_loops();
            start_motion(object, 0x1000E, 5.0f);
            bounce_and_slow_down();
        } else if (y < 0.25f) {
            stop_loops();
            start_motion(object, 0x10003, 5.0f);
            D_0055ECE8[0] = 4;
        } else if (y < 0.9f || !(D_00586640[D_0046A5D6[0]].held & 0x400)) {
            if (((volatile Vector *)D_0055ED50)->z <= 0.0f) {
                play_loop(1, 1);
                start_motion(object, 0x10002, 5.0f);
                D_0055ECE8[0] = 3;
            }
        }
        break;
    }
    }
    if (D_0055ECE8[0] != 5 && !(D_0055ED30[0] <= 0.0f))
        D_0055ED30[0] = 0.0f;
    update_height();
    wrap_position(&D_0055ECC4[0]->position.x);
    func_00298270();
    set_motion(D_0055ECCC[0], D_0055ECD0[0]);
    (*(Object *volatile *)D_0055ECCC)->track.time = D_0055ECD8[0];
    update_motion_parameter_sets(*(Object *volatile *)D_0055ECCC, 0);
    apply_motion_object_blend(D_0055ECCC[0], 0.0f, step_blend());
    install_character_transform_resource_context(D_0055ECCC[0]);
    advance_motion();
    {
        begin_view();
        transform_four_vectors_with_two_global_matrices(g_mode_vu_render_state_context_003A7000);
        func_002C7920(&D_0055EC10);
        func_00297060();
        push_vu_register_state(D_0055EDB0);
        func_00296EF0();
        func_002C74F0();
        pop_vu_register_states(1);
        push_vu_register_state(D_0055ED70);
        rotate_loaded_vu_matrix_pair_about_y(0x8000);
        func_0013C200(D_0055ECE0[0]);
        func_001347C0(0);
        {
            Vector light = {0.0f, 0.0f, 0.25f * D_0055ECE4[0], 1.0f};

            set_shared_render_aux_vector(&light);
            prepare_and_draw_character_components(D_0055ECC8[0], 1);
        }
        set_shared_render_aux_vector(NULL);
        func_002C7560();
        pop_vu_register_states(1);
    }
}
