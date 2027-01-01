#include "common.h"

typedef struct Player {
    s8 unknown_00;
    s8 state;
    u8 pad_02[2];
    void *decoder;
    u8 pad_08[0x6A];
    s8 paused;
    u8 pad_73[0x15];
    s32 offset;
    u8 pad_8C[0x10];
    u32 time;
    s32 frame;
} Player;

extern s32 D_003C795C;
extern f32 D_003C79AC;
extern s32 D_003BB414;
extern s32 D_003C79A8;
extern s32 D_003C7980;

void ADXERR_CallErrFunc1(const char *);
void func_0015FD60(Player *, s32 *, s32 *);
void func_0015FE88(void);
s32 func_0015B2A8(void *);
s32 func_0015B230(void *);
s32 func_0015B260(void *);

extern const char D_00418F60[];

void func_0015FEA0(Player *arg0, s32 *arg1, s32 *arg2)
{
    s32 count;
    s32 scale;

    if (arg0 == NULL || arg1 == NULL || arg2 == NULL) {
        ADXERR_CallErrFunc1(D_00418F60);
        return;
    }
    if (D_003C795C == 0) {
        func_0015FD60(arg0, arg1, arg2);
        return;
    }
    D_003C79AC = 0.0f;
    if (arg0->state == 3 || arg0->state == 4) {
        if (arg0->paused == 0)
            *arg1 = (D_003BB414 - arg0->frame) * 100 + arg0->time;
        else
            *arg1 = arg0->time;
        func_0015FD60(arg0, &count, &scale);
        D_003C79AC = ((f32)count / (f32)scale - (f32)*arg1 / (f32)D_003C79A8) * 1000.0f;
        if (D_003C79AC > 60.0f || D_003C79AC < -60.0f) {
            if (D_003C7980 == 1) {
                s32 mode = D_003C795C;
                D_003C795C = 0;
                func_0015FEA0(arg0, &count, &scale);
                D_003C795C = mode;
                func_0015FE88();
            }
            arg0->time = (f32)count / (f32)scale * (f32)D_003C79A8;
            arg0->frame = D_003BB414;
        }
    } else if (arg0->state == 5) {
        count = func_0015B2A8(arg0->decoder);
        scale = func_0015B230(arg0->decoder);
        count *= 16 / func_0015B260(arg0->decoder);
        *arg1 = (f32)count / (f32)scale * (f32)D_003C79A8;
        {
            s32 rest = arg0->time + 1;
            *arg1 += rest;
        }
    } else {
        *arg1 = 0;
    }
    *arg1 += arg0->offset;
    *arg2 = D_003C79A8;
}
