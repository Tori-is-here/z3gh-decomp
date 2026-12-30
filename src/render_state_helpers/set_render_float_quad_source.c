#include "m2c_prelude.h"

extern float D_0040D480[];
extern float D_0040D484[];
extern float D_0040D488[];
extern float D_0040D48C[];
#define D_0040D480 (*D_0040D480)
#define D_0040D484 (*D_0040D484)
#define D_0040D488 (*D_0040D488)
#define D_0040D48C (*D_0040D48C)

void set_render_float_quad_source(float *arg0)
{
    if (arg0 != NULL) {
        D_0040D480 = arg0[0];
        D_0040D484 = arg0[1];
        D_0040D488 = arg0[2];
        D_0040D48C = arg0[3];
    } else {
        D_0040D480 = 0.0f;
        D_0040D484 = 0.0f;
        D_0040D488 = 0.0f;
        D_0040D48C = 1.0f;
    }
}
