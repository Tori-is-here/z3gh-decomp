#include "m2c_prelude.h"

extern s32 D_00428228;
extern s32 D_00428230;

void set_scene_render_source_addresses(s32 arg0, s32 arg1) {
    D_00428228 = arg0;
    D_00428230 = arg1;
}
