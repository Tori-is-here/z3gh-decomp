#include "m2c_prelude.h"

typedef struct { f32 value, goal, step; } Ease;
extern Ease D_00543C70[];
void func_00286260(s16 index, f32 goal, f32 frames)
{
    f32 step = (goal - D_00543C70[index].value) / frames;
    D_00543C70[index].goal = goal;
    D_00543C70[index].step = step;
    D_00543C70[index].value += step;
}
