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

typedef struct Vector {
    s128 value;
} Vector;

typedef struct Scene {
    u8 unknown_0000[0x11DC];
    s32 music;
    s8 unknown_11E0;
    s8 character, costume, color;
    u8 unknown_11E4[2];
    s8 language;
    s8 first_option;
    s8 options[7];
    u8 unknown_11EF[0x11];
    s32 stage;
} Scene;

typedef struct Setup {
    s8 mode;
    s8 character, color, costume;
    s8 first_option;
    s8 options[7];
    s32 stage, kind;
    s32 unknown_14[11];
} Setup;

extern s32 D_00427980;
extern s32 D_00428460;
extern s32 D_0040C9F0[][5];
extern s32 D_0040CCF0[];
extern u32 D_0040CD90[];
extern const Vector D_0040CE60[];
extern f32 D_004960CC[], D_004960D0[];
extern s8 D_004C6F10[];
extern s32 D_0055EC18[], D_0055EC1C[], D_0055EC20[], D_0055EC24[], D_0055EC28[];
extern Scene *D_0055ECC4[];
extern s32 D_0055ECC8[];
extern Object *volatile D_0055ECCC[];
extern s32 D_0055ECD0[];
extern f32 D_0055ECD4[];
extern s32 D_0055ECD8[], D_0055ECDC[], D_0055ECE8[], D_0055ECF0[], D_0055ECFC[], D_0055ED00[], D_0055ED04[];
extern void advance_hyper_control_scene_setup(void *);
extern void begin_fade_decrement_with_callbacks(s32, s32, s32);
extern s32 call_sif_rpc_operation_0x14(s32);
extern s32 call_sif_rpc_operation_0x21(s32);
extern void cleanup_audio_routes(s32);
extern s32 create_character_resource_context(s32, s32, s32, s32, s32);
extern s32 evaluate_hyper_control_condition_record(void *);
extern s32 func_00145040(s32, s32, s32, s32 *);
extern s32 func_00145200(s32, s32, f32);
extern void func_001F3610(void);
extern void func_00294F40(void *, s32, s32, s32);
extern void func_002976D0(s32);
extern void func_0029B730(void *);
extern void func_0029DFF0(void *);
extern void func_002A0CE0(void);
extern void func_002A0EF0(s32, s32, s8);
extern void func_002A12B0(s32, s32, s8);
extern void func_002A1450(s32);
extern s32 func_002B0170(s32);
extern void func_002C56A0(s32, s32);
extern void func_002C56F0(Setup *, s32);
extern void func_002C7D60(void);
extern void func_002C7EB0(s32, s32, s32);
extern s32 is_hyper_control_transition_pending(void);
extern s32 queue_file_read_by_id(s32, s32, s32);
extern void release_character_resource_context(s32);
extern s32 request_audio_resource_on_route(s32, u32, s32);
extern void set_audio_route_gain(s32, f32);
extern void set_render_source_vector(Vector *);
extern void thunk_FUN_002976C0(void);
extern void update_hyper_control_condition_result_cache(s32, s32);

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
}

/* Leaves the current hyper control scene and sets up the next one: another screen, a fight, a reload or a new
 * motion. */
void advance_hyper_control_scene_transition(void *task)
{
    Scene *scene;
    Setup setup;
    Vector vector;
    s32 i;
    s32 color;

    if (is_hyper_control_transition_pending() != 0) {
        D_00428460 = 0;
        return;
    }
    if (D_00428460 == 0) {
        D_00428460 = 1;
        call_sif_rpc_operation_0x21(-1);
        call_sif_rpc_operation_0x14(0);
        cleanup_audio_routes(-1);
        func_00294F40(task, 10, 0, 0);
        return;
    }
    for (i = 0; i < 64; i++) {
        s32 result = evaluate_hyper_control_condition_record((u8 *)D_0055ECC4[0] + i * 0x40 + 0x80);

        update_hyper_control_condition_result_cache(*(s32 *)((u8 *)D_0055ECC4[0] + i * 0x40 + 0x80), result);
    }
    switch (D_0055ED00[0]) {
    case 9:
        func_001F3610();
        set_task_callback(task, NULL);
        break;
    case 11:
        func_001F3610();
        set_task_callback(task, NULL);
        break;
    case 12:
        func_001F3610();
        set_task_callback(task, NULL);
        break;
    case 6:
        func_001F3610();
        set_task_callback(task, NULL);
        break;
    default:
        if (D_0055ECFC[0] != 0) {
            scene = D_0055ECC4[0];
            setup.mode = D_004C6F10[0];
            setup.character = scene->character;
            setup.color = scene->color;
            setup.costume = scene->costume;
            setup.first_option = scene->first_option;
            for (i = 0; i < 7; i++)
                setup.options[i] = scene->options[i];
            setup.stage = scene->stage;
            setup.kind = D_0055ECFC[0];
            func_002C56F0(&setup, 1);
            func_002C56A0(0xB000, 0x80000);
            set_task_callback(task, advance_hyper_control_scene_setup);
            break;
        }
        vector = D_0040CE60[0];
        set_render_source_vector(&vector);
        D_00427980 = 0x3E19999A;
        if (D_0055ED04[0] & 1) {
            func_002A0CE0();
            func_002A1450(D_0055ECC4[0]->unknown_11E0);
            thunk_FUN_002976C0();
            func_002976D0(D_0055ECC4[0]->unknown_11E0);
        }
        if (D_0055ED04[0] & 2) {
            scene = D_0055ECC4[0];
            release_character_resource_context(D_0055ECC8[0]);
            D_0055ECC8[0] = create_character_resource_context(func_002B0170(scene->character), scene->costume,
                                                              scene->color, 0, 1);
            D_0055EC28[0] = queue_file_read_by_id(D_0040CCF0[scene->character], 0, 1);
            func_002C7D60();
            func_002C7EB0(scene->character, scene->costume, 1);
            color = D_0055ECC4[0]->color;
            if (D_0055ECC4[0]->costume >= 3)
                color = 4;
            D_0055EC20[0] = queue_file_read_by_id(0xF0B, 0, 1);
            D_0055EC24[0] = queue_file_read_by_id(D_0040C9F0[D_0055ECC4[0]->character][color], 0, 1);
            D_0055EC18[0] = queue_file_read_by_id(D_0055ECC4[0]->language * 2 + 0xF0D, 0, 1);
            D_0055EC1C[0] = queue_file_read_by_id(D_0055ECC4[0]->language * 2 + 0xF0E, 0, 1);
        }
        if (D_0055ED04[0] != 0) {
            set_task_callback(task, func_0029DFF0);
            return;
        }
        start_motion();
        set_audio_route_gain(0, D_004960CC[0]);
        request_audio_resource_on_route(0, D_0040CD90[D_0055ECC4[0]->music], 0);
        switch (D_0055ECF0[0]) {
        case 0:
            break;
        case 1:
            func_00145200(1, 0, D_004960D0[0]);
            if (D_004960D0[0] > 0.0f)
                func_00145040(1, 0, 11, NULL);
            func_002A12B0(0x9100, 0x20000, 0);
            func_002A0EF0(0x9110, 0x20000, -1);
            break;
        case 2:
            func_00145200(1, 0, D_004960D0[0]);
            if (D_004960D0[0] > 0.0f)
                func_00145040(1, 0, 11, NULL);
            func_002A12B0(0x9100, 0x20000, 1);
            func_002A0EF0(0x9110, 0x20000, -1);
            break;
        }
        begin_fade_decrement_with_callbacks(-1, 0, 0);
        set_task_callback(task, func_0029B730);
        break;
    }
}
