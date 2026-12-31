#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct {
    s32 index;
    s32 count;
    s32 items[4];
    s32 top;
    s32 row;
} List;

typedef struct {
    s32 state;
    s32 unknown04;
    s32 timer;
    s32 unknown0C;
    s32 first;
    s32 second;
    u8 unknown18[0x18];
} Track;

typedef struct {
    u8 unknown00[0x50];
    s32 selected;
    s32 is_ready;
    List lists[2];
    Track tracks[10];
} Scene;

typedef struct {
    s32 mode;
    s32 id;
    s32 top;
    s32 row;
    s32 *items;
    List *list;
    s32 selected;
    s32 is_selected;
} Arguments;

typedef struct {
    s32 unknown00;
    s32 unknown04;
    s32 is_accepted;
    u8 unknown0C[0xC];
    void (*callback)();
} Work;

typedef struct {
    u8 unknown00[0x1C];
    void (*callback)();
    u8 unknown20[0x10];
    Work work;
} Task;

extern u16 D_00586652[], D_005866B2[], D_0058670A[], D_0058676A[];
extern u16 D_0058664E[], D_00586706[];
extern Scene *D_004283AC;
extern u8 D_004283E0[8];
extern f32 D_004960D0[];
extern f32 D_004960D4[];
extern s32 D_0040C178[];
extern s32 D_0040C180[];
extern void func_0027BF80(void);
extern void func_00145200(s32, s32, f32);
extern void func_00145040(s32, s32, s32, s32);
extern void func_00119B48(void *);
extern s32 func_00271500(void);
extern void func_00271520(s32, s32);
extern void func_002769A0(Arguments *);
extern void func_00289280(s32, s32, s32, s32);
extern void func_00289150(s32);
extern void func_002BD7D0(u64, s32);
extern void set_audio_route_gain(s32, f32);
extern void set_audio_route_state(s32, s32);
extern void request_audio_resource_on_route(s32, s32, s32);
extern void set_scene_runtime_mode_selection(s32);
extern void func_0027D170();
extern void func_0027D670();
extern void func_0027D990();
extern void func_0027DB90();
extern void func_0027E0B0();
extern void func_0027E160();

static inline void play_sound(s32 id)
{
    func_00145200(0, 0, D_004960D0[0]);
    if (!(D_004960D0[0] <= 0.0f))
        func_00145040(0, 0, id, 0);
}

static inline void set_track(s32 index, s32 state)
{
    Track *track = &D_004283AC->tracks[index];
    track->state = state;
    track->timer = 0;
}

#define SET(i, s)                                                                                            \
    scene = D_004283AC;                                                                                      \
    scene->tracks[i].state = s;                                                                              \
    scene->tracks[i].timer = 0;

/* Handles the buttons in the screen where capsules are chosen for the exchange. */
void func_0027E1C0(Task *task)
{
    Work *work = &task->work;
    Scene *scene;
    List *list;
    s32 *selected;
    u32 direction;
    s32 pressed;

    direction = D_00586652[0] | D_005866B2[0] | (D_0058670A[0] | D_0058676A[0]);
    pressed = D_0058664E[0] | D_00586706[0];
    D_004283AC->tracks[0].timer++;
    D_004283AC->tracks[2].timer++;
    D_004283AC->tracks[3].timer++;
    D_004283AC->tracks[5].timer++;
    D_004283AC->tracks[1].timer++;
    func_0027BF80();
    if (pressed & 0x1000) {
        Track *track;
        s32 resource;
        play_sound(21);
        scene = D_004283AC;
        scene->tracks[6].state = 5;
        scene->tracks[6].first = 20;
        scene->tracks[6].second = 19;
        scene->tracks[6].timer = 0;
        SET(7, 7) SET(8, 23) SET(9, 26) track = &D_004283AC->tracks[1];
        track->first = (func_00271500() & 0xFF) + 4;
        func_00271520(2, track->first);
        resource = D_0040C180[func_00271500() & 0xFF];
        set_audio_route_gain(1, D_004960D4[0]);
        set_audio_route_state(1, 0);
        request_audio_resource_on_route(1, resource | 0x20000, 0);
        work->is_accepted = 1;
        work->callback = func_0027D670;
        set_task_callback(task, func_0027DB90);
        return;
    }
    if (pressed & 0x4000) {
        Arguments arguments;
        List *current;
        scene = D_004283AC;
        current = &scene->lists[scene->selected];
        arguments.mode = 1;
        arguments.id = scene->selected;
        arguments.top = current->top;
        arguments.row = current->row;
        arguments.items = current->items;
        arguments.selected = current->items[current->index];
        arguments.list = current;
        if (current->items[current->index] > 0)
            arguments.is_selected = 1;
        else
            arguments.is_selected = 0;
        func_002769A0(&arguments);
        set_task_callback(task, func_0027E160);
        return;
    }
    scene = D_004283AC;
    selected = &scene->selected;
    list = &scene->lists[*selected];
    if (pressed & 0x2000) {
        if (list->items[list->index] > 0) {
            s32 i;
            play_sound(2);
            list->items[list->index] = 0;
            for (i = list->index; i < 3; i++)
                list->items[i] = list->items[i + 1];
            list->items[3] = -1;
            list->count--;
        }
        return;
    }
    if (pressed & 0x8000) {
        if (list->items[list->index] > 0) {
            func_00289280(0x3220, list->items[list->index], 0, 0x11403000);
            func_00289150(0);
            set_task_callback(task, func_0027E0B0);
        }
        return;
    }
    if (pressed & 8) {
        u32 total = 0;
        s32 i;
        for (i = 0; i < 2; i++)
            total += scene->lists[i].count;
        if (total == 0) {
            set_scene_runtime_mode_selection(0);
            set_task_callback(task, func_0027D990);
        } else {
            Track *track;
            s32 resource;
            scene->tracks[6].state = 5;
            scene->tracks[6].first = 20;
            scene->tracks[6].second = 19;
            scene->tracks[6].timer = 0;
            SET(7, 7) SET(8, 23) SET(9, 26) track = &D_004283AC->tracks[1];
            track->first = (func_00271500() & 0xFF) + 2;
            func_00271520(2, track->first);
            resource = D_0040C178[func_00271500() & 0xFF];
            set_audio_route_gain(1, D_004960D4[0]);
            set_audio_route_state(1, 0);
            request_audio_resource_on_route(1, resource | 0x20000, 0);
            work->is_accepted = 1;
            work->callback = func_0027D170;
            D_004283AC->is_ready = 1;
            set_task_callback(task, func_0027DB90);
            func_00119B48(D_004283E0);
            play_sound(21);
        }
        return;
    }
    if (pressed & 1) {
        func_002BD7D0((u64)0x804841U << 32, 3);
        return;
    }
    switch (direction & 0xF0) {
    case 0x10:
        if (--list->index < 0)
            list->index = 0;
        else
            play_sound(2);
        return;
    case 0x40:
        if (++list->index > 3)
            list->index = 3;
        else if (list->count < list->index) {
            list->index = list->count;
            if (list->index < 0)
                list->index = 0;
        } else
            play_sound(2);
        return;
    case 0x80:
        if (--(*selected) < 0)
            D_004283AC->selected = 0;
        else
            play_sound(2);
        return;
    case 0x20:
        if (++(*selected) > 1)
            D_004283AC->selected = 1;
        else
            play_sound(2);
        return;
    }
}
