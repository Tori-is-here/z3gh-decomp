#include "m2c_prelude.h"

M2C_UNK reset_character_audio_resource_request_state();
extern s32 g_render_data_base;

s32 func_001CD200(void *arg0, void *arg1) {
    reset_character_audio_resource_request_state(g_render_data_base + (*M2C_FIELD(arg1, s32 **, 0x2C) << 5) + 0x5C4);
    return 1;
}
