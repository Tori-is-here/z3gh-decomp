#ifndef DBZB3_RENDER_RUNTIME_CONTROLS_H
#define DBZB3_RENDER_RUNTIME_CONTROLS_H

#include <stdint.h>

#define DBZ3_ADDR_RENDER_RUNTIME_WORD_old_00470714 0x00470714u
#define DBZ3_ADDR_RENDER_RUNTIME_FLOAT_old_00470718 0x00470718u
#define DBZ3_ADDR_RENDER_RUNTIME_FLOAT_old_0047071C 0x0047071cu
#define DBZ3_ADDR_RENDER_MODE_old_004703F4 0x004703f4u

void set_render_runtime_word_00231E00(uint32_t value);
void set_render_runtime_float_pair_00231DF0(float first, float second);
void set_render_animation_time_scale(float scale);

#endif
