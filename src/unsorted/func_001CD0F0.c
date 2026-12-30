#include "m2c_prelude.h"

s8 func_0021AD00();
M2C_UNK dispatch_character_audio_fade_mode();
extern void *g_render_data_base;

s32 func_001CD0F0(void) {
    if (M2C_FIELD(g_render_data_base, s16 *, 0x7E6) != -1) {
        dispatch_character_audio_fade_mode(func_0021AD00(M2C_FIELD(g_render_data_base, s16 *, 0x7E4), 1));
    }
    return 1;
}
