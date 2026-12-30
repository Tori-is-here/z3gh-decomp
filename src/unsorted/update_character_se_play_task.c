#include "m2c_prelude.h"
#include "vu_inline.h"
typedef struct Sound { u8 *character; f32 time; f32 interval; s32 mode; s32 command; } Sound;
extern u8 *g_render_data_base;
extern void apply_collision_scene_action(s32, s32);
extern void func_001EA470(s32, s32, u32, s32 *, f32, f32);
static inline s32 battle_paused(void)
{
    return *(s32 *)(g_render_data_base + 0x892C);
}
static inline void update_sound(u8 *task)
{
    Sound *sound;

    if (battle_paused())
        return;
    sound = (Sound *)(task + 0x30);
    sound->time += *(f32 *)(g_render_data_base + 0x8930) * *(f32 *)(sound->character + 0xC9C);
    if (sound->time < sound->interval)
        return;
    sound->time -= sound->interval;
    func_001EA470(sound->mode, sound->command, 0, 0, 0.0f, 1.0f);
}
void update_character_se_play_task(u8 *task)
{
    u8 *character;

    if (battle_paused())
        return;
    character = *(u8 **)(task + 0x30);
    if (*(s16 *)(character + 0xCAC) != 4) {
        apply_collision_scene_action(*(s32 *)(character + 0x1350), 9);
        return;
    }
    vu_copy(character + 0xC0, character + 0x40);
    if (*(s16 *)(character + 0x1820))
        *(f32 *)(character + 0xC4) = *(f32 *)(character + 0x181C);
    if (*(f32 *)(character + 0xC4) - *(f32 *)(*(u8 **)(character + 0xBB4) + 0xC) < 5.0f + *(f32 *)(character + 0x1848))
        *(f32 *)(character + 0xC4) = *(f32 *)(character + 0x1848);
    else
        apply_collision_scene_action(*(s32 *)(character + 0x1350), 9);
    update_sound(task);
}
