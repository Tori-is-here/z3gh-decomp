#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct Frame {
    u8 unknown_00[8];
    s32 length;
    u8 unknown_0C[4];
} Frame;

typedef struct Motion {
    u8 unknown_00[0x14];
    Frame *frames;
} Motion;

typedef struct Object {
    u8 unknown_000[0x46C];
    Motion *motions[1];
} Object;

typedef struct Scene {
    u8 unknown_0000[0x11DC];
    s32 music;
    u8 unknown_11E0[7];
    s8 mode;
    s8 flags[7];
    u8 unknown_11EF[0x11];
    s32 value;
} Scene;

typedef struct Settings {
    s32 unknown_00;
    s8 mode;
    s8 flags[7];
    s32 value;
    u8 unknown_10[0x30];
} Settings;

typedef struct Request {
    u8 unknown_00[0x10];
    s32 mode;
    s32 is_enabled;
    u8 unknown_18[0x18];
} Request;

typedef struct Menu {
    u8 unknown_000[0x27C];
    s32 state;
} Menu;

extern Menu *g_mode_reset_word_004284DC;
extern f32 D_00427980;
extern s32 D_0042845C;
extern u32 D_0040CD90[];
extern f32 D_004960CC[];
extern Scene *D_0055ECC4[];
extern Object *volatile D_0055ECCC[];
extern s32 D_0055ECD0[];
extern f32 D_0055ECD4[];
extern s32 D_0055ECD8[], D_0055ECDC[], D_0055ECE8[], D_0055ECF0[], D_0055ECFC[];
extern void begin_fade_decrement_with_callbacks(s32, s32, s32);
extern void call_sif_rpc_operation_0x14(s32);
extern void call_sif_rpc_operation_0x21(s32);
extern void cleanup_audio_routes(s32);
extern void func_00294F40(void *, s32, s32, s32);
extern void func_00298030(void);
extern void func_0029B730(void *);
extern void func_002A0EF0(s32, s32, s8);
extern void func_002A12B0(s32, s32, s8);
extern void func_002C5420(Settings *);
extern void func_002C5530(void);
extern void func_002C7BD0(Request *);
extern s32 request_audio_resource_on_route(s32, u32, s32);
extern void run_scene_hyper_control_controller(void *);
extern void set_audio_route_gain(s32, f32);
extern void set_audio_route_state(s32, s32);

static inline void read_settings(void)
{
    Settings settings;
    Scene *scene;
    s8 *flags;
    func_002C5420(&settings);
    scene = D_0055ECC4[0];
    scene->mode = settings.mode;
    flags = settings.flags;
    scene->flags[0] = flags[0];
    scene->flags[1] = flags[1];
    scene->flags[2] = flags[2];
    scene->flags[3] = flags[3];
    scene->flags[4] = flags[4];
    scene->flags[5] = flags[5];
    scene->flags[6] = flags[6];
    scene->value = settings.value;
    func_002C5530();
}

static inline void send_request(void)
{
    Request request;
    request.is_enabled = 1;
    request.mode = 2;
    func_002C7BD0(&request);
}

static inline void start_motion(void)
{
    Object *object = D_0055ECCC[0];
    Motion *motion;
    D_0055ECD0[0] = 0x1000B;
    D_0055ECD8[0] = 0;
    motion = object->motions[0];
    D_0055ECD4[0] = motion->frames[11].length;
    D_0055ECDC[0] = 0;
    D_0055ECE8[0] = 8;
    switch (D_0055ECF0[0]) {
    case 0:
        break;
    case 1:
        func_002A12B0(0x9100, 0x20000, 0);
        func_002A0EF0(0x9110, 0x20000, -1);
        break;
    case 2:
        func_002A12B0(0x9100, 0x20000, 1);
        func_002A0EF0(0x9110, 0x20000, -1);
        break;
    }
}

/* Runs the start of a hyper control scene: waits for the files, reads the settings, starts the music. */
void advance_hyper_control_scene_setup(void *task)
{
    switch (g_mode_reset_word_004284DC->state) {
    case 0:
    case 1:
        func_00298030();
    case 2:
        D_0042845C = 0;
        break;
    case 3:
        if (D_0042845C == 0) {
            D_0042845C = 1;
            call_sif_rpc_operation_0x21(-1);
            call_sif_rpc_operation_0x14(0);
            cleanup_audio_routes(-1);
            func_00294F40(task, 10, 0, 0);
            return;
        }
        read_settings();
        send_request();
        D_00427980 = 0.15f;
        begin_fade_decrement_with_callbacks(-1, 0, 0);
        set_audio_route_gain(0, D_004960CC[0]);
        set_audio_route_state(0, 0);
        request_audio_resource_on_route(0, D_0040CD90[D_0055ECC4[0]->music], 0);
        if (D_0055ECFC[0] != 0) {
            start_motion();
            set_task_callback(task, func_0029B730);
        } else {
            set_task_callback(task, run_scene_hyper_control_controller);
            run_scene_hyper_control_controller(task);
        }
        break;
    }
}
