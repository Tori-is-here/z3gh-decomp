#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Camera {
    u8 unknown_000[0xB0];
    u8 view[0x80];
    f32 rate;
    u8 unknown_134[8];
    f32 time;
    u8 unknown_140[0x44];
    s32 mode;
    u8 unknown_188[0x28];
    f32 shake[4];
    void *current;
    void *previous;
} Camera;

typedef struct RenderData {
    u8 unknown_0000[0xA0];
    Camera camera;
    u8 unknown_0268[0x86C4];
    s32 is_halted;
    f32 step;
} RenderData;

extern RenderData *g_render_data_base;
extern void (*D_0041F800[])(void);
extern void func_001A9D10(void);

void func_001A9F20(void)
{
    RenderData *render = g_render_data_base;
    Camera *camera = &render->camera;

    func_001A9D10();
    if (render->camera.current == camera->view) {
        Camera *active = &g_render_data_base->camera;
        RenderData *data = g_render_data_base;

        if (data->is_halted == 0) {
            D_0041F800[active->mode]();
            active->time += *(f32 *)((u32)active + 0x130) * data->step;
        }
    }
    render->camera.previous = render->camera.current;
    if (render->is_halted == 0)
        vu_clear(camera->shake);
}
