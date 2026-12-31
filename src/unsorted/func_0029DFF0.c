#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct Resource {
    u8 unknown_00[0x50];
    void *data;
} Resource;

typedef struct Request {
    s32 unknown_00;
    s16 state;
    u8 unknown_06[0x3A];
    Resource *resource;
} Request;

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

typedef struct Model {
    u8 unknown_00[0x4C];
    Object *object;
} Model;

typedef struct Context {
    Model *model;
} Context;

typedef struct Scene {
    u8 unknown_0000[0x11C0];
    f32 start;
    u8 unknown_11C4[4];
    f32 end;
    u8 unknown_11CC[8];
    s32 sound, other_sound, music;
} Scene;

typedef struct Range {
    u8 unknown_00[0x10];
    f32 start;
    u8 unknown_14[4];
    f32 end;
} Range;

typedef struct Loads {
    Request *volatile requests[10];
    Resource *volatile resources[10];
} Loads;

extern s32 D_00427980;
extern u32 D_0040CD90[];
extern f32 D_004960CC[], D_004960D0[];
extern s32 D_004C722C[];
extern Loads D_0055EC10;
extern Resource *D_0055EC40[], *D_0055EC44[], *D_0055EC48[], *D_0055EC4C[], *D_0055EC50[];
extern void *D_0055EC60[];
extern void *D_0055EC90[], *D_0055EC94[], *D_0055EC9C[], *D_0055ECA0[], *D_0055ECC0[];
extern Scene *volatile D_0055ECC4[];
extern Context *D_0055ECC8[];
extern Object *volatile D_0055ECCC[];
extern s32 D_0055ECD0[];
extern f32 D_0055ECD4[];
extern s32 D_0055ECD8[], D_0055ECDC[], D_0055ECE0[], D_0055ECE8[], D_0055ECF0[];
extern Range *volatile D_0055ECF8[];
extern s32 D_0055ECFC[], D_0055ED00[], D_0055ED04[], D_0055ED24[], D_0055ED2C[];
extern void advance_hyper_control_scene_transition(void *);
extern void begin_fade_decrement_with_callbacks(s32, s32, s32);
extern void complete_character_resource_context(Context *);
extern void dispatch_registered_resource_format(void *);
extern s32 func_00145040(s32, s32, s32, s32 *);
extern s32 func_00145200(s32, s32, f32);
extern s32 func_00296FF0(void);
extern void func_0029B730(void *);
extern void func_002A0EF0(s32, s32, s8);
extern void func_002A12B0(s32, s32, s8);
extern s32 func_002A1340(void);
extern void func_002B0460(void);
extern void func_002B0A00(s32);
extern void func_002C7C20(void);
extern void func_002C7E30(Context *);
extern void populate_object_resource_match_indices(Object *, void *, void *);
extern void release_file_request(Request *, s32);
extern void release_file_work_reference(Resource *);
extern s32 request_audio_resource_on_route(s32, u32, s32);
extern void set_audio_route_gain(s32, f32);

static inline f32 get_length(Object *object, s32 position)
{
    return object->motions[(position >> 16) - 1]->frames[position & 0xFFFF].length;
}

void func_0029DFF0(void *task)
{
    Scene *scene;
    Object *object;
    Range *range;
    s32 i;
    Motion *motion;
    Frame *frame;

    if (func_00296FF0() != 0)
        return;
    if (func_002A1340() != 0)
        return;
    for (i = 0; i < 10; i++) {
        Request *request = D_0055EC10.requests[i];

        if (request != NULL && request->state != 3)
            return;
    }
    if (D_0055ED04[0] & 1) {
        if (func_00296FF0() != 0)
            return;
    }
    for (i = 0; i < 10; i++) {
        if (D_0055EC10.requests[i] != NULL) {
            Resource *resource = D_0055EC10.resources[i];

            if (resource != NULL)
                release_file_work_reference(resource);
            D_0055EC10.resources[i] = D_0055EC10.requests[i]->resource;
            D_0055EC10.requests[i]->resource = NULL;
            release_file_request(D_0055EC10.requests[i], 0);
            D_0055EC10.requests[i] = NULL;
            dispatch_registered_resource_format(D_0055EC10.resources[i]->data);
        }
    }
    if (D_0055ED04[0] & 2) {
        D_0055EC90[0] = D_0055EC40[0]->data;
        D_0055EC9C[0] = D_0055EC44[0]->data;
        D_0055EC94[0] = D_0055EC48[0]->data;
        D_0055ECA0[0] = D_0055EC4C[0]->data;
        D_0055ECC0[0] = D_0055EC50[0]->data;
        complete_character_resource_context(D_0055ECC8[0]);
        func_002C7E30(D_0055ECC8[0]);
        D_00427980 = 0x3E19999A;
        object = D_0055ECC8[0]->model->object;
        D_0055ECCC[0] = object;
        object->motions[0] = NULL;
        populate_object_resource_match_indices(object, NULL, D_0055ECC0[0]);
    }
    object = D_0055ECCC[0];
    D_0055ECD0[0] = 0x10000;
    D_0055ECD8[0] = 0;
    motion = object->motions[0];
    frame = motion->frames;
    D_0055ECD4[0] = frame->length;
    D_0055ECDC[0] = 0;
    D_0055ECE8[0] = 0;
    scene = D_0055ECC4[0];
    if (scene->sound > 0) {
        if (D_004C722C[0] > 0)
            func_002B0A00(scene->other_sound);
        else
            func_002B0A00(scene->sound);
        D_004C722C[0] = 0;
        D_0055ECE0[0] = 0;
        D_0055ED24[0] = 0;
        D_0055ED2C[0] = 0;
        D_0055ED00[0] = 0;
        D_0055ECFC[0] = 0;
        D_0055ECC4[0]->sound = -1;
        D_0055ECC4[0]->other_sound = -1;
        D_0055ED04[0] = 0;
        range = D_0055ECF8[0];
        if (range != NULL) {
            D_0055ECC4[0]->start = range->start;
            D_0055ECC4[0]->end = D_0055ECF8[0]->end;
        }
        func_002C7C20();
        func_002B0460();
        set_task_callback(D_0055EC60[0], advance_hyper_control_scene_transition);
        set_task_callback(task, advance_hyper_control_scene_transition);
        return;
    }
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
}
