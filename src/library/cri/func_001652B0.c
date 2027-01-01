#include "common.h"

typedef struct Object {
    s8 unknown_00;
    u8 pad_01[1];
    s8 unknown_02;
    u8 pad_03[0x35];
} Object;
extern Object D_003C7D98;
extern s32 D_003C7DFC;
extern const char D_0041A480[];
extern const char D_0041A4C0[];
void func_001713F0(void);
void func_00171468(void);
void format_deci2_debug_output(const char *, ...);
extern void *volatile D_003C7DD0;
void *memset(void *, s32, u32);
void func_001652B0(void)
{
    D_003C7DD0;
    memset(&D_003C7D98, 0, sizeof(Object));
}
void func_00165368(Object *arg0)
{
    func_001713F0();
    if (arg0 != &D_003C7D98) {
        format_deci2_debug_output(D_0041A480, arg0, &D_003C7D98);
    } else {
        if (arg0->unknown_02 != 0 && arg0->unknown_02 != 3 && arg0->unknown_02 != 9)
            format_deci2_debug_output(D_0041A4C0);
        func_001652B0();
        D_003C7D98.unknown_00 = 0;
        D_003C7DFC++;
    }
    func_00171468();
}
