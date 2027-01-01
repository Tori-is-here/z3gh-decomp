#include "common.h"

typedef struct Player {
    s8 used;
    u8 unknown_01[3];
    s32 unknown_04;
    s32 unknown_08;
    s32 inputs[2];
    u8 unknown_14[12];
    void *handle;
    u8 unknown_24[12];
    s8 playing;
    s8 last_playing;
    s8 channels;
    s8 last_channels;
    s32 rate;
    s32 last_rate;
    s32 volume;
    s32 last_volume;
    s32 pans[2];
    s32 last_pans[2];
    s32 unknown_54;
    s32 last_54;
    u8 unknown_5C[2];
    s8 last_5F;
    s8 unknown_5F;
    u8 unknown_60[4];
} Player;

typedef struct Event {
    s16 kind;
    void *handle;
    s32 value;
    s32 extra;
} Event;

typedef struct List {
    s32 count;
    u8 unknown_04[12];
    Event events[128];
} List;

extern const s32 D_003CF930[];
extern s32 D_003D0904;
extern s32 D_003D0908;
extern Player D_003D2D20[16];

void func_0016D5D8(void *arg0, List *arg1)
{
    const s32 *levels;
    s32 i;
    s32 j;
    s32 count = 0;
    Event *events = arg1->events;
    Player *player = D_003D2D20;

    for (i = 0; i < 16; i++, player++) {
        if (player->used == 1) {
            if (count == 128)
                goto full;
            if (D_003D0904 != D_003D0908) {
                events[count].kind = 11;
                events[count].handle = 0;
                events[count].value = D_003D0904;
                count++;
                D_003D0908 = D_003D0904;
            }
            if (count == 128)
                goto full;
            if (player->unknown_5F != player->last_5F) {
                events[count].kind = 8;
                events[count].handle = player->handle;
                events[count].value = player->unknown_5F;
                count++;
                player->last_5F = player->unknown_5F;
            }
            if (count == 128)
                goto full;
            if (player->playing == 0 && player->last_playing == 1) {
                events[count].kind = 2;
                events[count].handle = player->handle;
                events[count].value = player->playing;
                count++;
                player->last_playing = player->playing;
            }
            if (count == 128)
                goto full;
            if (player->unknown_54 != player->last_54) {
                events[count].kind = 10;
                events[count].handle = player->handle;
                events[count].value = player->unknown_54;
                count++;
                player->last_54 = player->unknown_54;
            }
            if (count == 128)
                goto full;
            if (player->channels != player->last_channels) {
                events[count].kind = 3;
                events[count].handle = player->handle;
                events[count].value = player->channels;
                count++;
                player->last_channels = player->channels;
            }
            if (count == 128)
                goto full;
            if (player->rate != player->last_rate) {
                events[count].kind = 4;
                events[count].handle = player->handle;
                events[count].value = player->rate;
                count++;
                player->last_rate = player->rate;
            }
            if (count == 128)
                goto full;
            if (player->volume != player->last_volume) {
                levels = D_003CF930;
                events[count].kind = 5;
                events[count].handle = player->handle;
                events[count].extra = *(levels - player->volume);
                events[count].value = 0;
                count++;
                player->last_volume = player->volume;
            }
            if (count == 128)
                goto full;
            if (count == 127)
                goto full;
            for (j = 0; j < player->channels; j++) {
                if (player->pans[j] != player->last_pans[j]) {
                    events[count].kind = 9;
                    events[count].handle = player->handle;
                    events[count].value = j;
                    events[count].extra = player->pans[j];
                    count++;
                    player->last_pans[j] = player->pans[j];
                }
            }
            if (count == 128)
                goto full;
            if (player->playing == 1 && player->last_playing == 0) {
                events[count].kind = 2;
                events[count].handle = player->handle;
                events[count].value = player->playing;
                count++;
                player->last_playing = player->playing;
            }
            if (count == 128)
                goto full;
        }
    }
full:
    arg1->count = count;
}
