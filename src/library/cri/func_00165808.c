#include "common.h"

typedef struct Object {
    u8 pad_00[0x4];
    s32 unknown_04;
} Object;

void format_deci2_debug_output(const char *, ...);
void func_001713F0(void);
void func_00171468(void);

extern const char D_0041A500[];
extern const char D_0041A520[];

void func_00165808(Object *arg0)
{
    func_001713F0();
    if (arg0 == NULL)
        format_deci2_debug_output(D_0041A500);
    else if (arg0->unknown_04 == 1)
        format_deci2_debug_output(D_0041A520);
    else
        arg0->unknown_04 = 1;
    func_00171468();
}
