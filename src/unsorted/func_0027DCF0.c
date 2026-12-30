#include "m2c_prelude.h"

typedef struct SelectionTask SelectionTask;
typedef struct { u32 pad00, accepted, alternate; } SelectionTaskData;
struct SelectionTask {
    u8 pad00[0x1C];
    void (*callback)(SelectionTask *);
    u8 pad20[0x10];
    SelectionTaskData data;
};
typedef struct {
    u32 phase, pad04, tick, pad0C, first, second;
    u8 pad18[0x18];
} SelectionTrack;
typedef struct {
    u8 pad00[0x98];
    SelectionTrack tracks[10];
} SelectionState;
extern SelectionState *volatile D_004283AC;
extern u16 D_00586652[], D_005866B2[], D_0058670A[], D_0058676A[];
extern u16 D_0058664E[], D_00586706[];
extern f32 D_004960D0[];
extern void func_0027BF80(void);
extern void func_0027BC80(void);
extern void func_0027DA30(SelectionTask *);
extern void func_00145200(s32, s32, f32);
extern s32 func_00145040(s32, s32, s32, s32 *);
extern void set_audio_route_state(s32,s32);

#define CUE(kind) do {     func_00145200(0, 0, D_004960D0[0]);     if (!(D_004960D0[0] <= 0.0f)) func_00145040(0, 0, (kind), 0); } while (0)

#define BEGIN_TRANSITION() do {     scene = D_004283AC;     scene->tracks[6].phase = 6;     scene->tracks[6].first = 22;     scene->tracks[6].second = 21;     scene->tracks[6].tick = 0; } while (0)
#define SET_END_TRACKS(a, b) do {     scene = D_004283AC;     scene->tracks[8].phase = (a);     scene->tracks[8].tick = 0;     scene = D_004283AC;     scene->tracks[9].phase = (b);     scene->tracks[9].tick = 0; } while (0)

void func_0027DCF0(SelectionTask *task)
{
    SelectionTaskData *data;
    SelectionState *scene;
    u32 direction;
    u32 pressed;
    ++D_004283AC->tracks[0].tick;
    ++D_004283AC->tracks[2].tick;
    ++D_004283AC->tracks[3].tick;
    ++D_004283AC->tracks[5].tick;
    ++D_004283AC->tracks[1].tick;
    func_0027BF80();
    ++D_004283AC->tracks[6].tick;
    ++D_004283AC->tracks[8].tick;
    ++D_004283AC->tracks[9].tick;
    ++D_004283AC->tracks[7].tick;
    func_0027BC80();
    data = &task->data;
    direction = D_00586652[0] | D_005866B2[0] | (D_0058670A[0] | D_0058676A[0]);
    pressed = D_0058664E[0] | D_00586706[0];
    if (pressed & 0x1000) {
        BEGIN_TRANSITION();
        SET_END_TRACKS(24, 27);
        data->accepted = 0;
        task->callback = (func_0027DA30 == 0) ? (0) : (func_0027DA30);
        CUE(5);
        return;
    }
    if (pressed & 0x4000) {
        u32 phase_a;
        u32 phase_b;
        u32 accepted;
        BEGIN_TRANSITION();
        if (data->alternate) {
            phase_a = 24;
            phase_b = 27;
            accepted = 0;
            CUE(5);
        } else {
            phase_a = 25;
            phase_b = 27;
            accepted = 1;
            CUE(3);
        }
        SET_END_TRACKS(phase_a, phase_b);
        data->accepted = accepted;
        task->callback = (func_0027DA30 == 0) ? (0) : (func_0027DA30);
        set_audio_route_state(1, 1);
        return;
    }
    switch (direction & 0xF0) {
    case 0x10:
        data->alternate ^= 1;
        CUE(2);
        break;

    case 0x40:
        data->alternate ^= 1;
        CUE(2);
        break;
    }
}
