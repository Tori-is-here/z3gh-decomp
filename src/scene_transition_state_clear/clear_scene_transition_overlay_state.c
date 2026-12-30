#include "scene_transition_state.h"

/* Target 0x002E9FA0. Clears the shared active transition-state pointer. */
void clear_scene_transition_overlay_state(void)
{
    g_scene_transition_overlay_state = 0;
}
