#include "m2c_prelude.h"
#include "task_callback.h"

typedef void (*TaskCallback)(void *);
typedef struct {
    u8 padding[0x1C];
    TaskCallback callback;
} SceneTask;

extern s32 D_00427FA8;
extern f32 D_004960CC[];
extern f32 D_004960D0[];
extern u32 D_0040CD90[];
extern u8 D_00423150[];
extern u8 D_00423160[];
extern s32 D_004C722C[];
extern u8 *D_0055EC10[];
extern SceneTask *D_0055EC60[];
extern s32 D_0055EC68[];
extern s32 D_0055EC88[];
typedef struct {
    u8 pad0[0x11C0];
    f32 phase_start;
    u8 pad11c4[4];
    f32 phase_end;
} SceneCoordinates;
/* EE scene control references are one native 32-bit link word. */
typedef union {
    u8 *pointer;
    u32 address;
    SceneCoordinates *coordinates;
    s32 signed_address;
} SceneLink;
typedef char SceneLinkIsOneWord[1 - 2 * (sizeof(SceneLink) != 4)];
extern SceneLink D_0055ECC4[];
extern s32 D_0055ECE0[];
extern s32 D_0055ECF0[];
extern SceneLink D_0055ECF8[];
extern s32 D_0055ECFC[];
extern s32 D_0055ED00[];
extern s32 D_0055ED04[];
extern s32 D_0055ED24[];
extern s32 D_0055ED2C[];

void release_file_work_reference(void *);
s32 register_tcb(void *, s32, s32, s32, s32, void *);
void func_00294F30(void);
void func_00294E80(void);
void func_002B0A00(s32);
void func_002C7C20(void);
void func_002B0460(void);
void set_audio_route_gain(s32, f32);
s32 request_audio_resource_on_route(s32, u32, s32);
s32 func_00145200(s32, s32, f32);
s32 func_00145040(s32, s32, s32, s32 *);
void func_002A12B0(s32, s32, s8);
void func_002A0EF0(s32, s32, s8);
void begin_fade_decrement_with_callbacks(s32, s32, s32);
void advance_hyper_control_scene_transition(void *);
void func_0029B730(void *);

void func_0029E4A0(void *state)
{
    s32 i;
    u8 **work;
    s32 scene;
    TaskCallback callback;
    if (D_00427FA8 != 0)
        return;
    i = 7;
    work = D_0055EC10 + 7;
    do {
        release_file_work_reference(work[10]);
        work[10] = 0;
        i++;
        work++;
    } while (i <= 9);
    D_0055EC68[0] = register_tcb(func_00294F30, 0, 0x9202, 2, 0x20000, D_00423150);
    D_0055EC88[0] = register_tcb(func_00294E80, 0, 0x920A, 2, 0x20000, D_00423160);
    scene = *((s32 *)(D_0055ECC4[0].pointer + 0x11D4));
    if (scene > 0) {
        if (D_004C722C[0] > 0)
            func_002B0A00(*((s32 *)(D_0055ECC4[0].pointer + 0x11D8)));
        else
            func_002B0A00(scene);
        D_004C722C[0] = 0;
        D_0055ECE0[0] = 0;
        D_0055ED24[0] = 0;
        D_0055ED2C[0] = 0;
        D_0055ED00[0] = 0;
        D_0055ECFC[0] = 0;
        *((s32 *)(D_0055ECC4[0].pointer + 0x11D4)) = -1;
        *((s32 *)(D_0055ECC4[0].address + 0x11D8)) = -1;
        D_0055ED04[0] = 0;
        if (D_0055ECF8[0].pointer != 0) {
            f32 start = *((f32 *)(D_0055ECF8[0].pointer + 0x10));
            {
                const SceneLink *owner = &D_0055ECC4[0];
                SceneCoordinates *destination = owner->coordinates;
                destination->phase_start = start;
            }
            {
                f32 end = *((f32 *)(D_0055ECF8[0].address + 0x18));
                *((f32 *)(D_0055ECC4[0].signed_address + 0x11C8)) = end;
            }
        }
        func_002C7C20();
        func_002B0460();
        {
            SceneTask *pending_task = D_0055EC60[0];
            pending_task->callback = (advance_hyper_control_scene_transition == 0)
                                         ? (0)
                                         : (advance_hyper_control_scene_transition);
        }
        set_task_callback(state, advance_hyper_control_scene_transition);
        return;
    }
    set_audio_route_gain(0, D_004960CC[0]);
    request_audio_resource_on_route(0, D_0040CD90[*((s32 *)(D_0055ECC4[0].pointer + 0x11DC))], 0);
    switch (D_0055ECF0[0]) {
    case 0:
        break;

    case 1:
        func_00145200(1, 0, D_004960D0[0]);
        if (D_004960D0[0] > 0.0f)
            func_00145040(1, 0, 0xB, 0);
        func_002A12B0(0x9100, 0x20000, 0);
        func_002A0EF0(0x9110, 0x20000, -1);
        break;

    case 2:
        func_00145200(1, 0, D_004960D0[0]);
        if (D_004960D0[0] > 0.0f)
            func_00145040(1, 0, 0xB, 0);
        func_002A12B0(0x9100, 0x20000, 1);
        func_002A0EF0(0x9110, 0x20000, -1);
        break;
    }

    begin_fade_decrement_with_callbacks(-1, 0, 0);
    callback = func_0029B730;
    ((SceneTask *)state)->callback = (callback == 0) ? (0) : (callback);
    func_0029B730(state);
}
