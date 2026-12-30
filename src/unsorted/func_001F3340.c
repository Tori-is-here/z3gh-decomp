#include "m2c_prelude.h"

typedef struct { s32 v[32]; } AudioBankHeader;
typedef struct { s128 v[0x2AE6]; } RuntimeBank;
typedef struct { s8 v[40]; } RuntimeSettings __attribute__((aligned(1)));
typedef struct { s8 v[608]; } InputSnapshot __attribute__((aligned(1)));

extern AudioBankHeader D_0046A680[], D_0049C020[];
extern RuntimeBank D_0046A700[], D_0049C0A0[];
extern s64 D_00495560[], D_004C6F00[];
extern s32 D_00495568[], D_0049556C[], D_004C6F08[], D_004C6F0C[];
extern s8 D_00495570[], D_004C6F10[], D_0046A5D8[];
extern RuntimeSettings D_00495571[], D_004C6F11[];
extern InputSnapshot D_00495599[], D_004C6F39[];

void func_001F3340(void)
{
    *D_0046A680 = *D_0049C020;
    *D_0046A700 = *D_0049C0A0;
    *D_00495560 = *D_004C6F00;
    *D_00495568 = *D_004C6F08;
    *D_0049556C = *D_004C6F0C;
    *D_00495570 = *D_004C6F10;
    *D_00495571 = *D_004C6F11;
    *D_00495599 = *D_004C6F39;
    D_0046A5D8[0] = 1;
}
