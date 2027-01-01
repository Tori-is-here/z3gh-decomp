#include "common.h"

void func_00153988(void);
void func_001539A0(void);
void func_0015B090(void);
void func_00162BC8(void *);
void func_00159DB0(void);

extern s8 D_003BB418;
extern volatile s32 D_003C7960;
extern s32 D_003C7968;

void func_00160A70(void)
{
    s32 i;

    func_00153988();
    if (D_003C7960 != 0) {
        func_001539A0();
        return;
    }
    D_003C7960 = 1;
    func_001539A0();
    func_00153988();
    func_0015B090();
    D_003C7960 = 2;
    for (i = 0; i < 16; i++) {
        if (*(s8 *)((u8 *)(&D_003BB418) + i * 0xC4) == 1) {
            func_00162BC8(((u8 *)(&D_003BB418) + i * 0xC4));
        }
    }
    D_003C7960 = 3;
    func_00159DB0();
    if (D_003C7968 < 0x33) {
        func_00159DB0();
    }
    D_003C7960 = 0;
    func_001539A0();
}
