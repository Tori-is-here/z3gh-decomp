#include "m2c_prelude.h"

s32 get_audio_route_state();
extern void *D_0042838C;

typedef struct { s32 pad0[2]; s32 time, padC, index; } MenuWork; typedef struct { s32 length, pad[3]; } LengthEntry;
void func_0026F9A0(void)
{
    MenuWork *track;
    u8 *work;
    (*((s32 *)(((u8 *)D_0042838C) + 0x68)))++;
    (*((s32 *)(((u8 *)D_0042838C) + 0x98)))++;
    (*((s32 *)(((u8 *)D_0042838C) + 0xC8)))++;
    (*((s32 *)(((u8 *)D_0042838C) + 0xF8)))++;
    work = ((u8 *)D_0042838C) + 0x120;
    if (*((s32 *)(((u8 *)D_0042838C) + 0x130)) == 0) {
        (*((s32 *)(work + 8)))++;
        (*((s32 *)(((u8 *)D_0042838C) + 0x158)))++;
        work = D_0042838C;
        track = (MenuWork *)(work + 0x180);
        (*((s32 *)(work + 0x188)))++;
        if (*((s32 *)(work + 0x190)) >= 0 && get_audio_route_state(1) == 3) {
            if (track->time >=
                (*((LengthEntry **)(*((u8 **)(((u8 *)D_0042838C) + 0x2C)) + 0x18)))[track->index].length) {
                track->index = -1;
            }
        } else if (get_audio_route_state(1) == 5) {
            track->index = -1;
        } else if (track->index < 0) {
            track->time = 0;
        }
    }
    (*((s32 *)(((u8 *)D_0042838C) + 0x1B8)))++;
    (*((s32 *)(((u8 *)D_0042838C) + 0x1E8)))++;
}
