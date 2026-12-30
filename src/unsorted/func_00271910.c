#include "m2c_prelude.h"
#include <stddef.h>

typedef void (*MenuCallback)(u8 *);
typedef struct MenuTask {
    u8 reserved00[0x1C];
    MenuCallback next;
    u8 reserved20[0x10];
    s32 elapsed;
} MenuTask;

typedef struct {
    s32 motion;
    s32 reserved04;
    s32 timer;
    s32 word0C;
    s32 word10; s32 word14; u8 pad[0x18];
} MenuTrack;
typedef struct MenuContext {
    u8 reserved00[0x18];
    MenuTask *task;
    u8 reserved1C[0x34];
    s32 mode;
    u8 pad54[12];
    MenuTrack tracks[11];
    u8 tail[0x10];
} MenuContext;

extern u8 *D_0042838C;
extern s32 D_00428390;
extern void func_00270D30(u8 *);
extern void func_002709A0(u8 *);
extern void func_00270760(u8 *);

extern s32 D_00428390;
void func_00271910(void)
{
    MenuTask *task = ((MenuContext *)D_0042838C)->task;
    s32 *elapsed = &task->elapsed;
    MenuContext *menu = (MenuContext *)D_0042838C;
    MenuTrack *track;
    switch (menu->mode) {
    case 0:

    case 1:
        task->next = (func_00270D30 == 0) ? (0) : (func_00270D30);
        break;

    case 2:
        D_00428390 = 0;
        menu->tracks[4].motion = 10;
        menu->tracks[4].timer = 0;
        menu->tracks[4].word14 = 1000;
        track = &((MenuContext *)D_0042838C)->tracks[5];
        track->motion = 12;
        track->word0C = 0;
        track->timer = 0;
        track = &((MenuContext *)D_0042838C)->tracks[6];
        track->motion = 0x61;
        track->timer = 0;
        track->word10 = -1;
        track = &((MenuContext *)D_0042838C)->tracks[7];
        track->motion = 13;
        track->timer = 0;
        track = &((MenuContext *)D_0042838C)->tracks[1];
        track->motion = 2;
        track->timer = 0;
        track = &((MenuContext *)D_0042838C)->tracks[2];
        track->motion = 8;
        track->timer = 0;
        track = &((MenuContext *)D_0042838C)->tracks[3];
        track->motion = 0x2F;
        track->word10 = 0;
        track->timer = 0;
        track = &((MenuContext *)D_0042838C)->tracks[8];
        track->motion = 0x12;
        track->timer = 0;
        task->next = (func_002709A0 == 0) ? (0) : (func_002709A0);
        break;

    case 3:
        task->next = (func_00270760 == 0) ? (0) : (func_00270760);
        *elapsed = 0;
        break;
    }
}
