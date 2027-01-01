#include "common.h"

typedef struct Object {
    u8 pad_00[0x2];
    s8 unknown_02;
    u8 pad_03[0x11];
    s32 unknown_14;
    u8 pad_18[0x4];
    void *unknown_1C;
} Object;

extern s32 D_003C9F58;
extern const char D_0041AC08[];
extern const char D_0041AC68[];

void func_001675D0(Object *, const char *);
void func_00165808(void *);
void func_00165D30(void);
void func_00167770(void);
void func_00167F80(Object *);
void format_deci2_debug_output(const char *, ...);

void func_00167E80(Object *arg0)
{
    s32 count = 0;

    if (arg0 == NULL) {
        func_001675D0(arg0, D_0041AC08);
        return;
    }
    if (arg0->unknown_02 == 0 || arg0->unknown_02 == 1)
        return;
    if (arg0->unknown_1C != NULL)
        func_00165808(arg0->unknown_1C);
    for (;;) {
        func_00165D30();
        func_00167770();
        func_00167F80(arg0);
        if (arg0->unknown_02 != 2)
            break;
        count++;
        if (count > 0x9FFFF) {
            if (D_003C9F58 != 2)
                format_deci2_debug_output(D_0041AC68);
            break;
        }
    }
    arg0->unknown_02 = 0;
    arg0->unknown_14 = 0;
}
