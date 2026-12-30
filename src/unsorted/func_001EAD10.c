#include "m2c_prelude.h"

extern u32 strlen_001284F0(const char *);
extern void func_0012F650(s32, s32, const char *, ...);
extern void begin_fade_increment_with_callbacks(s32, void (*)(void), void (*)(float));
extern void func_001F3610(void);
extern void func_001EACD0(void);
extern const char D_00420CB8[];
extern u16 D_0058664E[], D_00586706[];
extern s32 g_mode_runtime_reset_word_004281F0, D_004281F4, D_004281F8;

void func_001EAD10(u8 *task)
{
    func_0012F650((s32)((64u - strlen_001284F0(D_00420CB8)) >> 1), 0xA, D_00420CB8);
    if ((D_0058664E[0] | D_00586706[0]) & 0x4000u) {
        void *callback;
        if (g_mode_runtime_reset_word_004281F0 == -1) {
            g_mode_runtime_reset_word_004281F0 = 6;
        } else {
            D_004281F4 = 6;
        }
        D_004281F8 = 0;
        begin_fade_increment_with_callbacks(-1, func_001F3610, 0);
        callback = (&func_001EACD0 == (void *)0) ? (void *)0 : (void *)&func_001EACD0;
        *(void **)(task + 0x1C) = callback;
        return;
    }
}
