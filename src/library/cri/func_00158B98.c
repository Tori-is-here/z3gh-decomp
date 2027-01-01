#include "common.h"

typedef struct Params {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 e;
    s32 f;
    void *g;
} Params;

typedef struct Source {
    s32 a;
    s32 b;
    s32 d;
    s32 e;
    s32 f;
    s32 g;
} Source;

typedef struct Status {
    volatile void *words[12];
} Status;

typedef struct Pair {
    volatile void *a;
    s32 b;
} Pair;

extern const char *volatile D_003BC4A0;
extern s32 D_003BC4A4;
extern volatile s32 D_003BC4FC;
extern Pair D_00436970;
extern Pair D_00436978;
extern volatile Params D_003BC4B0;
extern volatile s32 D_003BC548;
extern s32 D_003C3DD8;

void func_00171DE8(void);
void func_00171AE0(void (*)(void), s32);
void func_00171AF8(void (*)(void), s32);
void func_00157E18(void);
void func_00157EA0(void);
void func_00157FE8(void);
s32 GetThreadId(void);
s32 ReferThreadStatus(s32, Status *);
void func_001586B8(void);
void func_00158818(void);
void func_001588A0(void);
void func_00158928(void);
s32 ChangeThreadPriority(s32, s32);
void func_00171A08(s32, void (*)(void), s32);

void func_00158B98(Source *arg0)
{
    Status status;
    D_003BC4A0;
    D_003BC4FC = 0;

    if (D_003BC4A4 == 0) {
        func_00171DE8();
        func_00171AE0(func_00157E18, 0);
        func_00171AF8(func_00157EA0, 0);
        D_00436970.a = 0;
        D_00436970.b = 0;
        D_00436978.a = 0;
        D_00436978.b = 0;
        if (arg0 == 0) {
            D_003BC4B0.g = 25;
            D_003BC4B0.f = 24;
            D_003BC4B0.a = 1;
            D_003BC4B0.b = 8;
            D_003BC4B0.d = 16;
            D_003BC4B0.e = 18;
        } else {
            D_003BC4B0.f = arg0->f;
            D_003BC4B0.a = arg0->a;
            D_003BC4B0.b = arg0->b;
            D_003BC4B0.d = arg0->d;
            D_003BC4B0.e = arg0->e;
            D_003BC4B0.g = arg0->g;
        }
        D_003BC548 = GetThreadId();
        ReferThreadStatus(D_003BC548, &status);
        D_003C3DD8 = (s32)status.words[6];
        func_001586B8();
        func_00158818();
        func_001588A0();
        func_00158928();
        ChangeThreadPriority(D_003BC548, D_003BC4B0.f);
        func_00171A08(6, func_00157FE8, 0);
    }
    D_003BC4A4++;
}
