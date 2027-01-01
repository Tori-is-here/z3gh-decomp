#include "common.h"

typedef struct Player {
    s8 unknown_00;
    s8 state;
    u8 pad_02[0xA];
    s32 unknown_0C;
    u8 pad_10[0x62];
    s8 paused;
    u8 pad_73[0x29];
    u32 unknown_9C;
    s32 unknown_A0;
} Player;

void ADXERR_CallErrFunc1(const char *);
void func_00153988(void);
void func_001539A0(void);
void func_00159D18(s32, s32);
void func_0015FEA0(Player *, s32 *, s32 *);

extern s32 D_003BB414;
extern s32 D_003C795C;
extern s32 D_003C79A8;
extern const char D_004194E0[];

void ADXT_Pause(Player *arg0, s32 arg1)
{
    s32 scale;
    s32 time;
    s32 state;
    s32 saved;

    if (!arg0) {
        ADXERR_CallErrFunc1(D_004194E0);
        return;
    }
    state = arg0->state;
    if (arg1 != arg0->paused) {
        func_00153988();
        arg0->paused = arg1;
        if (state == 3 || state == 4) {
            if (arg1 == 1) {
                func_00159D18(arg0->unknown_0C, 0);
            } else {
                func_00159D18(arg0->unknown_0C, 1);
                arg0->unknown_A0 = D_003BB414;
            }
            saved = D_003C795C;
            D_003C795C = 0;
            func_0015FEA0(arg0, &time, &scale);
            D_003C795C = saved;
            arg0->unknown_9C = time / (f32)scale * D_003C79A8;
        }
        func_001539A0();
    }
}
