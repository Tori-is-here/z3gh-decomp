#ifndef DBZ3_GAME_MODE_RESET_HELPERS_H
#define DBZ3_GAME_MODE_RESET_HELPERS_H

#include <stdint.h>

extern volatile uint32_t g_mode_reset_word_00427D14;
extern volatile uint32_t g_mode_reset_word_0042837C;
extern volatile uint32_t g_mode_reset_word_old_004707D8;
extern volatile uint32_t g_mode_reset_word_00428388;
extern volatile uint32_t g_mode_reset_word_004283B0;
extern volatile uint32_t g_mode_reset_word_004283BC;
extern volatile uint32_t g_mode_reset_word_004283C0;
extern volatile uint32_t g_mode_reset_word_004283C4;
extern volatile uint32_t g_mode_reset_word_004283C8;
extern volatile uint32_t g_mode_reset_word_00428454;
extern volatile uint32_t g_mode_reset_word_00428464;
extern volatile uint32_t g_mode_reset_word_0042846C;
extern volatile uint32_t g_mode_reset_word_004284C8;
extern volatile uint32_t g_mode_reset_word_004284CC;
extern volatile uint32_t g_mode_reset_word_004284D4;
extern volatile uint32_t g_mode_reset_word_004284D8;
extern volatile uint32_t g_mode_reset_word_004284DC;
extern volatile uint32_t g_mode_reset_word_004284E0;
extern volatile uint32_t g_mode_reset_word_00428500;
extern volatile uint32_t g_mode_reset_word_00428518;
extern volatile uint32_t g_mode_reset_word_00428520;
extern volatile uint32_t g_mode_reset_word_00428524;
extern volatile uint32_t g_mode_reset_word_0042852C;
extern volatile uint32_t g_mode_reset_word_00428530;
extern volatile uint32_t g_mode_reset_word_0042853C;
extern volatile uint32_t g_mode_reset_word_0042855C;
extern volatile uint32_t g_mode_reset_word_00428560;
extern volatile uint32_t g_mode_reset_word_00428564;
extern volatile uint32_t g_mode_reset_word_00428578;
extern volatile uint32_t g_mode_reset_word_0042858C;
extern volatile uint8_t g_mode_reset_byte_old_004B4B62;

void clear_mode_runtime_word_002F43C0(void);
void clear_mode_runtime_word_002F2390(void);
void clear_mode_runtime_word_002BD6F0(void);
void clear_mode_runtime_word_00267FC0(void);
void clear_mode_runtime_word_004707d8_and_byte_old_004B4B62(void);
void clear_mode_runtime_word_0026CF90(void);
void set_mode_runtime_word_0047010c_minus_one_and_clear_002C1280(void);
void clear_mode_runtime_word_00312D60(void);
void empty_mode_runtime_hook_0031C830(void);
void initialize_mode_runtime_and_clear_word_002F6AA0(void);
void clear_mode_runtime_word_002A3480(void);
void clear_mode_runtime_word_002A0CD0(void);
void clear_mode_runtime_word_002966F0(void);
void clear_mode_runtime_word_002C5520(void);
void clear_mode_runtime_word_0031B060(void);
void clear_mode_runtime_word_002EA1B0(void);
void clear_mode_runtime_word_002CC290(void);
void clear_mode_runtime_word_002EB990(void);
void clear_mode_runtime_pair_and_scene_task(void);
void reset_additional_mode_runtime_state(void);
void clear_mode_runtime_word_00287E20(void);
void clear_mode_runtime_word_002ECA00(void);
void clear_mode_runtime_word_0031C260(void);
void clear_mode_runtime_word_00289190(void);
void clear_mode_runtime_pair_00470824_00289E30(void);
void clear_mode_runtime_word_002ED7C0(void);
void clear_mode_runtime_pair_0047097c_003129D0(void);

#endif
