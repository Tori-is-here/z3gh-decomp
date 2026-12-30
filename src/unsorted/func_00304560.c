#include "m2c_prelude.h"

typedef struct { f32 value, goal, step; } Ease;
extern Ease D_0057E920[];
void func_00304560(s16 index, f32 goal, f32 frames)
{
    f32 step = (goal - D_0057E920[index].value) / frames;
    D_0057E920[index].goal = goal;
    D_0057E920[index].step = step;
    D_0057E920[index].value += step;
}
