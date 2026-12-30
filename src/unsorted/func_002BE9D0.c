#include "m2c_prelude.h"

typedef struct { f32 value, goal, step; } Ease;
extern Ease D_00571650[];
void func_002BE9D0(s16 index, f32 goal, f32 frames)
{
    f32 step = (goal - D_00571650[index].value) / frames;
    D_00571650[index].goal = goal;
    D_00571650[index].step = step;
    D_00571650[index].value += step;
}
