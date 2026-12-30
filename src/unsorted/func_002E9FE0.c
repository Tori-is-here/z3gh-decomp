#include "m2c_prelude.h"

extern void *g_scene_transition_overlay_state;

s32 func_002E9FE0(void) {
    if (g_scene_transition_overlay_state == NULL) {
        return 0;
    }
    return M2C_FIELD(g_scene_transition_overlay_state, s32 *, 8);
}
