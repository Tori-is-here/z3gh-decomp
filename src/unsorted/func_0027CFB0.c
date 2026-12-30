#include "m2c_prelude.h"
#include "task_callback.h"
typedef struct Panel { s32 state; s32 unknown_04; s32 frame; s32 unknown_0C; s32 value; u8 unknown_14[0x1C]; } Panel;
typedef struct Screen { u8 unknown_00[0x54]; s32 unknown_54; u8 unknown_58[0x40]; Panel panels[6]; } Screen;
extern Screen *D_004283AC;
extern s32 D_0040C170[];
extern f32 D_004960D4[];
extern void func_0027BF80();
extern s32 func_002ED7B0(void);
extern void func_00271520(s32, s32);
extern s32 func_00271500(void);
extern void func_002943F0(s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void set_audio_route_gain(s32, f32);
extern void set_audio_route_state(s32, s32);
extern s32 request_audio_resource_on_route(s32, u32, s32);
extern void func_0027C940(), func_0027E1C0();
static inline void set_panel(Panel *panel, s32 state)
{
    panel->state = state;
    panel->frame = 0;
}
static inline void set_value(Panel *panel, s32 value)
{
    panel->value = value;
    func_00271520(2, panel->value);
}
void func_0027CFB0(u8 *task)
{
    D_004283AC->panels[0].frame++;
    D_004283AC->panels[2].frame++;
    D_004283AC->panels[3].frame++;
    D_004283AC->panels[5].frame++;
    D_004283AC->panels[1].frame++;
    func_0027BF80(task);
    switch (func_002ED7B0()) {
    case 2:
        set_panel(&D_004283AC->panels[4], 2);
        set_panel(&D_004283AC->panels[1], 9);
        set_value(&D_004283AC->panels[1], -1);
        set_task_callback(task, func_0027C940);
        break;
    case 5:
    case 3:
        D_004283AC->unknown_54 = 0;
        func_002943F0(6, 0, 0, 0, 0, 0, 0, 0, 0x1F);
        {
            Panel *panel = &D_004283AC->panels[1];
            s32 line;

            set_value(panel, (s32)&((u8 *)0)[func_00271500() & 0xFF]);
            line = D_0040C170[func_00271500() & 0xFF];
            set_audio_route_gain(1, *D_004960D4);
            set_audio_route_state(1, 0);
            request_audio_resource_on_route(1, line | 0x20000, 0);
        }
        set_task_callback(task, func_0027E1C0);
        break;
    }
}
