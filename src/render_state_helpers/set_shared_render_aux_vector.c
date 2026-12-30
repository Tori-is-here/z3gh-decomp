#include "m2c_prelude.h"
#include "vu_inline.h"

extern M2C_UNK D_0040D470[];

void set_shared_render_aux_vector(s32 arg0)
{
    if (arg0 != 0) {
        vu_copy(D_0040D470, (void *)arg0);
        return;
    }
    vu_clear(D_0040D470);
}
