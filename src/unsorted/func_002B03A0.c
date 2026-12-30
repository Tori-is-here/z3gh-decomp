#include "m2c_prelude.h"

typedef struct {
    char pad0[0x10];
    f32 min;
    char pad14[0x20];
    s32 first;
    char pad38[4];
    s32 first_zero;
    char pad40[0x20];
    f32 max;
    char pad64[0x20];
    s32 second;
    char pad88[4];
    s32 second_zero;
} Bounds;

extern Bounds D_0055FB60;
extern s16 D_0055FCC8[8];
void func_001B30D0(Bounds *, s32);
void func_001B3090(void);

void func_002B03A0(void)
{
    Bounds *p = &D_0055FB60;
    switch (D_0055FCC8[0]) {
    case 1:
        p->first /= 2;
        p->second /= 2;
        break;
    case 4:
        p->first_zero = 0;
        p->second_zero = 0;
        break;
    }
    if (p->max < 15.0f) {
        p->max = 15.0f;
        p->min = -p->max;
    }
    func_001B30D0(p, 0);
    func_001B3090();
}
