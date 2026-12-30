#include "m2c_prelude.h"
#include "task_callback.h"
typedef struct Screen { u8 unknown_00[0x40]; f32 color[4]; } Screen;
typedef struct Task { u8 unknown_00[0x1C]; void *callback; u8 unknown_20[0x10]; s32 frame; } Task;
extern Screen *D_0042838C;
extern f32 D_0042803C;
extern void func_0026D430(void);
extern void func_0026D5A0(void);
extern void func_0026DFC0();
extern void func_00276D50(s32, s32, s32);
void func_0026EF90(Task *task)
{
    s32 *frame = &task->frame;
    D_0042838C->color[0] = 0.0f;
    D_0042838C->color[1] = 0.0f;
    D_0042838C->color[2] = 0.0f;
    D_0042838C->color[3] = 0.5f - 0.5f * ((60.0f - *frame * D_0042803C) / 60.0f);
    func_0026D430();
    func_0026D5A0();
    (*frame)++;
    if (*frame * D_0042803C >= 60.0f) {
        D_0042838C->color[3] = 0.5f;
        func_00276D50(0, 0, 0);
        set_task_callback(task, func_0026DFC0);
    }
}
