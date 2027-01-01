#include "common.h"

void func_0015F810(void);
void func_00159C60(void);
void func_001558E0(void);
void func_0015DCB8(void);
void func_0016B760(void);
void func_00153988(void);
void func_001718D0(s32, u32);
void func_00171E28(void);
void func_00159FD0(void);
void func_00155540(void);
void func_0016F010(void);
void func_0016F550(void);
void func_0016FD60(void);
void func_001539A0(void);

extern s32 D_003BB400;
extern u32 D_003BB408;
extern u32 D_003BB410;
extern s32 D_003C862C;

void func_00157830(void)
{
    s32 temp_v0;

    temp_v0 = D_003BB400 - 1;
    D_003BB400 = temp_v0;
    if (temp_v0 == 0) {
        D_003C862C = 0;
        func_0015F810();
        func_00159C60();
        func_001558E0();
        func_0015DCB8();
        func_0016B760();
        func_00153988();
        func_001718D0(2, 1U);
        func_001718D0(4, D_003BB410);
        func_001718D0(5, D_003BB408);
        func_00171E28();
        func_00159FD0();
        func_00155540();
        func_0016F010();
        func_0016F550();
        func_0016FD60();
        func_001539A0();
        D_003C862C = 1;
    }
}
