#include "m2c_prelude.h"

typedef struct Slider { u8 unknown_00[7]; u8 index; u8 unknown_08[0x54]; f32 value; f32 goal; f32 step; } Slider;
extern void func_00304560(s16, f32, f32);
extern void func_00286260(s16, f32, f32);
extern void func_002BE9D0(s16, f32, f32);
void func_00282A60(u8 *task, f32 goal, f32 frames)
{
    Slider *slider = *(Slider **)(task + 0x30);
    slider->goal = goal;
    slider->step = (goal - slider->value) / frames;
    slider->value += slider->step;
    func_00304560(slider->index, goal, frames);
    func_00286260(slider->index, goal, frames);
    func_002BE9D0(slider->index, goal, frames);
}
