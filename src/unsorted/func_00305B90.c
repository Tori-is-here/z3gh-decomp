#include "m2c_prelude.h"
typedef struct Step { s8 kind; u8 unknown_01[9]; s8 length; } Step;
typedef struct Sequence { u8 unknown_00[0x30]; u8 unknown_30[0xC]; s8 kinds[10]; s8 lengths[10]; } Sequence;
typedef struct Library { u8 unknown_00[0x1C]; void **records; } Library;
typedef struct Player { u8 unknown_00[8]; s32 frame; } Player;
typedef struct Scene {
    u8 unknown_000[0x34];
    Library *library;
    u8 unknown_038[8];
    Sequence *sequence;
    u8 unknown_044[0x248];
    Player player;
} Scene;
extern Scene *D_00428554;
extern f32 D_0042803C;
extern f32 D_004960D0[];
extern void prepare_and_render_timeline_record(void *, f32);
extern s32 func_00145200(s32, s32, f32);
extern s32 func_00145040(s32, s32, s32, s32);
void func_00305B90(void)
{
    Library *library = D_00428554->library;
    Player *player = &D_00428554->player;
    u8 *steps = (u8 *)D_00428554->sequence + 0x30;
    s32 start = 0;
    s32 i;

    for (i = 0; i < 10; i++) {
        s32 kind = ((s8 *)(steps + i))[0xC];

        if (kind < 0)
            break;
        prepare_and_render_timeline_record(library->records[kind], D_0042803C * (player->frame - start));
        if (D_0042803C * (player->frame - start) == 10.0f) {
            func_00145200(1, 0, D_004960D0[0]);
            if (!(D_004960D0[0] <= 0.0f))
                func_00145040(1, 0, 8, 0);
        }
        start += ((s8 *)(steps + i))[0x16];
    }
}
