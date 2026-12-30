#include "m2c_prelude.h"

void func_002838E0(void);
void func_00294360(void);
void func_002943F0(s32, s32, s32, s32, s32, s32, s32, s32, s32);
s32 func_002C8670(s32, s32, s32);
u8 *allocate_pool_block(s32, s32, void *, s32);
void *memset_00125858(void *, s32, s32);
u8 *register_tcb(void (*)(void), s32, s32, s32, s32, void *);
void set_global_flag_001F35C0(void);
extern void func_002C9D50(void);
extern void func_002CC160(void);
extern u8 D_004266D8[];
extern u8 D_004266E8[];
extern u8 D_00426700[];
extern u8 D_00427D28;
extern u8 *g_mode_reset_word_004284E0;
extern u8 D_004284E4;
extern s8 D_0046A654[];

extern s8 D_0046A5CC[];
void func_002CC480(void)
{
    u8 *t;
    u8 *p;
    u8 *g = g_mode_reset_word_004284E0;
    *((u8 **)(g + 12)) = (t = register_tcb(func_002CC160, 0, 0x1001, 8, 2, D_004266D8));
    *((u8 **)(t + 0x30)) = (p = allocate_pool_block(0xe4, 0, D_004266E8, 0xf5));
    memset_00125858(p, 0, 0xe4);
    *((s32 *)(p + 0x9C)) = func_002C8670(0x107DE, 0x2000, 0);
    *((u8 **)(p + 0xA4)) = register_tcb(func_002C9D50, 0, 0x3FFF, 8, 2, D_00426700);
    *(p + 0xc4) = 0;
    *(p + 0xc2) = *D_0046A654;
    *(p + 0xc0) = D_004284E4;
    *(p + 0xc1) = D_00427D28 - 1;
    *(p + 0xe0) = 0;
    set_global_flag_001F35C0();
    func_00294360();
    func_002943F0(6, 0, 0, 0, 0, 0, 0, 0, 0x1F);
    D_0046A5CC[0] = 0;
    func_002838E0();
}
