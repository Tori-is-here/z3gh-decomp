#include "m2c_prelude.h"
#include "task_callback.h"
typedef struct Request { u8 unknown_00[0x48]; s32 size; u8 unknown_4C[8]; void *data; } Request;
typedef struct Panel { s32 number; s32 unknown_04; s32 time; u8 unknown_0C[0x24]; } Panel;
typedef struct Place { u8 unknown_00[8]; f32 x, y; u8 unknown_10[4]; } Place;
typedef struct Menu {
    u8 unknown_00[0x18];
    Request *first;
    Request *second;
    Request *third;
    u8 unknown_24[0x1C];
    u8 *score_task;
    u8 *camera_task;
    s32 mode;
    u8 unknown_4C[0x1A];
    s16 place;
    s32 unknown_68;
    u8 unknown_6C[0x10];
    s32 is_shop;
    u8 unknown_80[0x5C];
    s32 number;
    u8 unknown_E0[4];
    s32 time;
    u8 unknown_E8[0x208];
    Place places[8];
} Menu;
typedef struct Camera { f32 x, y, z; u8 unknown_0C[0xC]; f32 speed; } Camera;
typedef struct State { s32 phase; f32 fade; u8 unknown_08[0x18]; } State;
typedef struct Pair { s32 unknown_00; s32 sizes[2]; void *data[2]; } Pair;
typedef struct Single { s32 unknown_00; s32 size; void *data; s32 unknown_0C; } Single;
extern Menu *D_00428554;
extern s32 D_00427FA8;
extern const char D_00427460[8], D_00427480[8];
extern s8 D_00584B92[];
extern f32 D_004960D0[];
extern s32 func_00144CA0(Pair *);
extern s32 func_00144B50(Single *);
extern s32 func_00144E30(s32, s32);
extern void release_file_request(Request *, s32);
extern u8 *register_tcb(void *, void *, u32, u32, u32, const char *);
extern void *memset(void *, s32, u32);
extern void begin_fade_decrement(s32, s32);
extern s32 func_00145200(s32, s32, f32);
extern s32 func_00145040(s32, s32, s32, s32);
extern void func_0030C950();
extern void func_0030F130();
extern void func_0030C180();
extern void func_0030D8C0();
static inline void fade_voice(s32 time)
{
    func_00145200(1, 0, *D_004960D0);
    if (!(*D_004960D0 <= 0.0f))
        func_00145040(1, 0, time, 0);
}
static inline void set_camera(f32 x, f32 y, f32 z)
{
    Camera *camera = (Camera *)(D_00428554->camera_task + 0x30);
    camera->x = x;
    camera->y = y;
    camera->z = z;
}
void func_003101B0(u8 *task)
{
    State *state = (State *)(task + 0x30);
    Camera *camera;
    Pair pair;
    Single single;
    switch (state->phase) {
    case 0:
        pair.unknown_00 = 1;
        pair.sizes[1] = D_00428554->first->size;
        pair.data[1] = D_00428554->first->data;
        pair.sizes[0] = D_00428554->second->size;
        pair.data[0] = D_00428554->second->data;
        func_00144CA0(&pair);
        state->phase++;
        return;
    case 1:
        if (D_00427FA8 != 0)
            return;
        {
            single.unknown_00 = 1;
            single.size = D_00428554->third->size;
            single.data = D_00428554->third->data;
            func_00144B50(&single);
            state->phase++;
        }
        return;
    case 2:
        if (D_00427FA8 != 0)
            return;
        func_00144E30(10, 1);
        release_file_request(D_00428554->first, 0);
        release_file_request(D_00428554->second, 0);
        release_file_request(D_00428554->third, 0);
        D_00428554->first = 0;
        D_00428554->second = 0;
        D_00428554->third = 0;
        state->phase = 0;
        break;
    }
    D_00428554->camera_task = register_tcb(0, 0, 0x3010, 0x200, 0x2000, D_00427460);
    camera = (Camera *)(D_00428554->camera_task + 0x30);
    memset(camera, 0, sizeof(Camera));
    camera->speed = D_00584B92[0] / 3.0f;
    D_00428554->score_task = register_tcb(0, 0, 0x3020, 0x200, 0x2000, D_00427480);
    state = (State *)(D_00428554->score_task + 0x30);
    memset(state, 0, sizeof(State));
    begin_fade_decrement(-1, 0);
    switch (D_00428554->mode) {
    case 0:
        D_00428554->is_shop = 0;
        D_00428554->number = 3;
        set_camera(0.0f, 0.0f, 100.0f);
        set_task_callback(D_00428554->score_task, func_0030C950);
        set_task_callback(task, func_0030F130);
        fade_voice(6);
        D_00428554->unknown_68 = 1;
        break;
    case 3: {
        Place *place;
        Menu *menu;
        D_00428554->is_shop = 1;
        menu = D_00428554;
        menu->number = 4;
        menu->time = 1000;
        *(s32 *)((u8 *)D_00428554 + 0xB4) = 1000;
        *(s32 *)((u8 *)D_00428554 + 0x114) = 1000;
        *(s32 *)((u8 *)D_00428554 + 0x144) = 1000;
        place = &D_00428554->places[D_00428554->place];
        set_camera(place->x, place->y, 0.0f);
        set_task_callback(D_00428554->score_task, func_0030C180);
        set_task_callback(task, func_0030D8C0);
        state->fade = 1.0f;
        break;
    }
    }
}
