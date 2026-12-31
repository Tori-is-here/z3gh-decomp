#include "m2c_prelude.h"
typedef struct Block40 { u8 data[0x40]; } Block40;
typedef struct Block10 { u8 data[0x10]; } Block10;
typedef struct Block50 { u8 data[0x50]; } Block50;
typedef struct Block80 { u8 data[0x80]; } Block80;
typedef struct Clock { s32 running; s32 step; f32 speed; f32 frame_time; u8 unknown_10[0x60]; } Clock;
typedef struct Link { struct Link *next; struct Link *previous; u8 unknown_08[0x38]; } Link;
extern Clock D_004D3460;
extern Block40 D_004D3500[128];
extern Block40 *D_004D5500[128];
extern Block10 D_004D5700[256];
extern Block10 *D_004D6700[256];
extern Block50 D_004D6B00[256];
extern Block50 *D_004DBB00[256];
extern Block80 *D_004DBF00[2048];
extern Block80 D_004DDF00[2048];
extern Link D_0051DF00;
extern Link D_0051DF40;
extern s32 D_00428238, D_0042823C, D_00428240, D_00428244, D_00428248, D_0042824C;
extern s32 D_00428250, D_00428254, D_00428258, D_0042825C;
extern void *memset(void *, s32, u32);
s32 func_0020C8A0(void)
{
    s32 i;
    s32 j;
    s32 k;
    s32 n;

    memset(&D_004D3460, 0, sizeof(D_004D3460));
    D_004D3460.running = 1;
    D_004D3460.step = 1;
    D_004D3460.speed = 1.0f;
    D_004D3460.frame_time = 1.0f / 60.0f;
    D_00428238 = 0;
    D_0042823C = 0;
    memset(D_004D3500, 0, sizeof(D_004D3500));
    memset(D_004D5700, 0, sizeof(D_004D5700));
    memset(D_004D6B00, 0, sizeof(D_004D6B00));
    memset(D_004DDF00, 0, sizeof(D_004DDF00));
    D_00428240 = 0;
    D_00428244 = 0;
    memset(&D_0051DF00, 0, sizeof(D_0051DF00));
    memset(&D_0051DF40, 0, sizeof(D_0051DF40));
    D_0051DF00.next = &D_0051DF40;
    D_0051DF40.previous = &D_0051DF00;
    for (i = 0; i < 128; i++)
        D_004D5500[i] = &D_004D3500[i];
    D_00428248 = 0;
    D_0042824C = 0;
    for (j = 0; j < 256; j++)
        D_004D6700[j] = &D_004D5700[j];
    D_00428250 = 0;
    D_00428254 = 0;
    for (k = 0; k < 256; k++)
        D_004DBB00[k] = &D_004D6B00[k];
    D_00428258 = 0;
    D_0042825C = 0;
    for (n = 0; n < 2048; n++)
        D_004DBF00[n] = &D_004DDF00[n];
    return 0;
}
