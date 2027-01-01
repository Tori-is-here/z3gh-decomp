#include "common.h"

void func_00153978(void);
void func_00153988(void);
void func_0016FD10(void);
void func_0016F4F8(void);
void func_0016EFC0(void);
void func_00155508(void);
void func_0015DC80(void);
void func_00159FA0(void);
void func_00155818(void);
void func_00159C48(void);
void func_0016B6E0(void);
void func_00171DE8(void);
void func_001575A8(void);
void func_001575C0(void);
void func_00157620(void);
void func_00157650(void);
void func_00157670(void);
void func_00157600(void);
void func_001539A0(void);

extern const char *volatile D_003BB3E8;
extern s32 D_003BB400;
extern s32 D_003BB40C;
extern s32 D_003BB408;
extern s32 D_003BB410;
extern volatile s32 D_003BB414;
extern u8 D_003BB418[];

void func_00159C78(void (*)(void), s32);
void func_0016B618(void (*)(void), s32);
void *memset(void *, s32, u32);
s32 func_00158B70(void);
void func_00171948(s32, u32, void (*)(void), s32);
s32 func_00171800(s32, void (*)(void), s32);
void func_00160630(s32);

void func_00157690(void)
{
    D_003BB3E8;

    if (D_003BB400 == 0) {
        func_00153978();
        func_00153988();
        func_0016FD10();
        func_0016F4F8();
        func_0016EFC0();
        func_00155508();
        func_0015DC80();
        func_00159FA0();
        func_00155818();
        func_00159C48();
        func_0016B6E0();
        func_00171DE8();
        func_00159C78(func_001575A8, 0);
        func_0016B618(func_001575C0, 0);
        memset(D_003BB418, 0, 0xC40);
        if (func_00158B70() == 1 && D_003BB40C == 1) {
            func_00171948(2, 1, func_00157650, 0);
            D_003BB410 = func_00171800(4, func_00157670, 0);
            D_003BB408 = func_00171800(5, func_00157600, 0);
        } else {
            D_003BB408 = func_00171800(5, func_00157620, 0);
        }
        D_003BB414 = 0;
        func_00160630(60);
        func_001539A0();
    }
    D_003BB400++;
}
