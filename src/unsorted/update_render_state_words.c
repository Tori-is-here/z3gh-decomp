#include "m2c_prelude.h"

extern volatile s32 g_mode_render_state_word_a_00427920;
extern volatile s32 g_mode_render_state_word_b_00427ED0;

void update_render_state_words(s32 clear, s32 a_set, s32 a_toggle, s32 b_set, s32 b_toggle)
{
    s32 keep = ~clear;
    g_mode_render_state_word_a_00427920 &= keep;
    g_mode_render_state_word_a_00427920 |= a_set;
    g_mode_render_state_word_a_00427920 ^= a_toggle;
    clear = ~clear;
    g_mode_render_state_word_b_00427ED0 &= clear;
    g_mode_render_state_word_b_00427ED0 |= b_set;
    g_mode_render_state_word_b_00427ED0 ^= b_toggle;
}
