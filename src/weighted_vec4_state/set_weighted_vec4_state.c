#include "m2c_prelude.h"
typedef struct WeightedVecState {
    f32 unk_0;
    f32 unk_4;
    f32 unk_8;
    f32 unk_C;
} WeightedVecState;
extern f32 D_0040D480[];
extern f32 D_0040D484[];
extern f32 D_0040D488[];
extern f32 D_0040D48C[];
extern f32 D_0040D490[];
extern f32 D_0040D494[];
extern f32 D_0040D498[];
extern f32 D_0040D49C[];

void set_weighted_vec4_state(WeightedVecState *arg0)
{
    WeightedVecState temp;
    if (arg0 != 0) {
        *D_0040D490 = arg0->unk_0;
        *D_0040D494 = arg0->unk_4;
        *D_0040D498 = arg0->unk_8;
        *D_0040D49C = arg0->unk_C;
        temp.unk_0 = arg0->unk_0 * arg0->unk_C;
        temp.unk_4 = arg0->unk_4 * arg0->unk_C;
        temp.unk_8 = arg0->unk_8 * arg0->unk_C;
        temp.unk_C = 1.0f;
        arg0 = &temp;
    } else {
        *D_0040D490 = 1.0f;
        *D_0040D494 = 1.0f;
        *D_0040D498 = 1.0f;
        *D_0040D49C = 1.0f;
    }
    if (arg0 != 0) {
        *D_0040D480 = arg0->unk_0;
        *D_0040D484 = arg0->unk_4;
        *D_0040D488 = arg0->unk_8;
        *D_0040D48C = arg0->unk_C;
    } else {
        *D_0040D480 = 0.0f;
        *D_0040D484 = 0.0f;
        *D_0040D488 = 0.0f;
        *D_0040D48C = 1.0f;
    }
}
