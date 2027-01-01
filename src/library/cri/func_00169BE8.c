#include "common.h"

typedef struct Object {
    u8 pad_00[0x2];
    s8 unknown_02;
    u8 pad_06[0x22];
    s32 unknown_28;
    void *unknown_2C;
} Object;

extern s32 D_003CA514;
extern const char D_0041B170[];
extern const char D_0041B188[];

void func_00169110(Object *, const char *);
void func_00165808(void *);
void func_001690E0(void);
void func_00165D30(void);
void func_00169320(void);
void func_00169CF0(Object *);
void format_deci2_debug_output(const char *, ...);

void func_00169BE8(Object *arg0)
{
    s32 count = 0;

    if (arg0 == NULL) {
        func_00169110(arg0, D_0041B170);
        return;
    }
    if (arg0->unknown_02 == 0 || arg0->unknown_02 == 1)
        return;
    if (arg0->unknown_2C != NULL)
        func_00165808(arg0->unknown_2C);
    for (;;) {
        func_00165D30();
        func_00169320();
        func_00169CF0(arg0);
        if (arg0->unknown_02 != 2)
            break;
        count++;
        if (count > 0x63FFF6) {
            if (D_003CA514 != 2)
                format_deci2_debug_output(D_0041B188);
            break;
        }
        func_001690E0();
    }
    arg0->unknown_02 = 0;
    arg0->unknown_28 = 0;
}
