#include "m2c_prelude.h"
#include "vu_inline.h"

M2C_UNK normalize_vector3_in_place();
extern s32 D_0040D460[];
extern s32 D_0040D464[];
extern s32 D_0040D468[];
extern s32 D_0040D46C[];

void set_render_source_vector(s32 arg0)
{
    if (arg0 != 0) {
        vu_copy(D_0040D460, (void *)arg0);
        normalize_vector3_in_place(D_0040D460);
        return;
    }
    *D_0040D460 = 0;
    *D_0040D464 = 0xBF800000;
    *D_0040D468 = 0;
    *D_0040D46C = 0x3F800000;
}
