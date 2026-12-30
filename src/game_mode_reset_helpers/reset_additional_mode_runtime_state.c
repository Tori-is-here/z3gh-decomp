#include <stdint.h>

#include "game_mode_reset_helpers.h"
#include "scene_effect_context_update.h"


/* These wrappers clear runtime state slots; names retain addresses where field meanings are unknown. */
void clear_mode_runtime_word_002F43C0(void);

void clear_mode_runtime_word_002F2390(void);

void clear_mode_runtime_word_002BD6F0(void);

void clear_mode_runtime_word_00267FC0(void);


void clear_mode_runtime_word_004707d8_and_byte_old_004B4B62(void);


void clear_mode_runtime_word_0026CF90(void);


void set_mode_runtime_word_0047010c_minus_one_and_clear_002C1280(void);


void clear_mode_runtime_word_00312D60(void);

void empty_mode_runtime_hook_old_003107C0(void);


void initialize_mode_runtime_and_clear_word_002F6AA0(void);


void clear_mode_runtime_word_002A3480(void);

void clear_mode_runtime_word_002A0CD0(void);

void clear_mode_runtime_word_002966F0(void);

void clear_mode_runtime_word_002C5520(void);

void clear_mode_runtime_word_0031B060(void);

void clear_mode_runtime_word_old_00470934(void);

void clear_mode_runtime_word_002CC290(void);

void clear_mode_runtime_word_002EB990(void);


void clear_mode_runtime_pair_and_scene_task(void);


void clear_mode_runtime_word_00289190(void);


void clear_mode_runtime_pair_00470824_00289E30(void);


void clear_mode_runtime_word_002ED7C0(void);


void clear_mode_runtime_pair_0047097c_003129D0(void);


void clear_mode_runtime_word_00287E20(void);

void clear_mode_runtime_word_002ECA00(void);

void clear_mode_runtime_word_0031C260(void);


void reset_additional_mode_runtime_state(void)
{
    g_mode_reset_word_004283B0 = 0;
    clear_mode_runtime_word_00287E20();
    clear_mode_runtime_word_002ECA00();
    clear_mode_runtime_word_0031C260();
}
