#include "m2c_prelude.h"

typedef struct Work {
    u8 unknown_00[0x44];
    f32 brightness;
} Work;

typedef struct Task {
    u8 unknown_00[0x30];
    Work *work;
} Task;

typedef struct Picture {
    u8 unknown_00[0x30];
    f32 color[4];
} Picture;

typedef struct Screen {
    u8 unknown_00[0x10];
    Picture *picture;
} Screen;

extern Screen *D_00428568;
extern f32 D_0042803C;
extern u8 D_0046A5C9[];
extern void dispatch_scene_runtime_mode(void);
extern void func_002F06D0(u8);
extern void func_002FA950(void);
extern void func_00313190(Work *);

static inline void set_brightness(f32 *color, f32 brightness)
{
    color[0] = 0.0f;
    color[1] = 0.0f;
    color[2] = 0.0f;
    color[3] = brightness;
}

/* Fades to black, then starts the scene that was chosen. */
void func_003136B0(Task *task)
{
    Screen *screen;
    Work *work;
    f32 brightness;

    work = task->work;
    brightness = work->brightness;
    screen = D_00428568;
    if (brightness < 1.0f)
        work->brightness = brightness + 0.05f * D_0042803C;
    if (!(work->brightness <= 1.0f))
        work->brightness = 1.0f;
    if (work->brightness < 1.0f) {
        func_00313190(work);
        brightness = work->brightness;
        set_brightness(screen->picture->color, brightness);
        return;
    }
    func_002F06D0(D_0046A5C9[0]);
    dispatch_scene_runtime_mode();
    func_002FA950();
}
