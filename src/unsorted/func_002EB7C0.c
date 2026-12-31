#include "m2c_prelude.h"
#include "task_callback.h"
typedef struct Params { s32 a, b, c, d, e, f, g, h, i; u16 last; } Params;
typedef struct Mode {
    s32 unknown_00;
    volatile s32 delay;
    s32 language;
    s32 slot;
} Mode;
typedef struct Player Player;
typedef struct PlayerFunctions {
    u8 unknown_00[0x2C];
    void (*set_volume)(Player *, s32);
} PlayerFunctions;
struct Player { PlayerFunctions *functions; };
typedef struct Slot { Player *player; u8 unknown_04[0x10C]; } Slot;
extern Mode *g_mode_reset_word_00428518;
extern Slot sofdec_playback_slots[];
extern s32 D_0042795C;
extern f32 D_004960CC[];
extern const char D_00426CB0[];
extern f32 MEM_CopySq4_0011F5F8(f32);
extern void begin_fade_decrement(s32, s32);
extern s32 create_sofdec_playback_slot(Params *);
extern void func_00187EA8(Player *, s32);
extern void set_sofdec_playback_path(s32, const char *, s32, s32);
extern void func_001F3620(s32, s32);
extern void func_001F3610(void);
extern void func_002EB6E0();
static inline void set_volume(Slot *slot, f32 gain)
{
    s32 volume;

    if (gain <= 0.0001f)
        volume = -999;
    else
        volume = (s32)(200.0f * MEM_CopySq4_0011F5F8(gain));
    slot->player->functions->set_volume(slot->player, volume);
}
void func_002EB7C0(void *task)
{
    Params params = {0, 2, 1, 0xA00000, 0x200, 0x1C0, 3, -1, D_0042795C, 0};
    s32 number;
    Slot *slot;

    if (g_mode_reset_word_00428518->delay > 0) {
        g_mode_reset_word_00428518->delay--;
        return;
    }
    begin_fade_decrement(-1, 0);
    if ((number = create_sofdec_playback_slot(&params)) >= 0) {
        slot = &sofdec_playback_slots[number];
        func_00187EA8(slot->player, g_mode_reset_word_00428518->language);
        set_volume(slot, D_004960CC[0]);
        set_sofdec_playback_path(number, D_00426CB0, 1, -1);
        g_mode_reset_word_00428518->slot = number;
        set_task_callback(task, func_002EB6E0);
        func_001F3620(4, 0);
        return;
    }
    func_001F3620(4, 0);
    func_001F3610();
}
