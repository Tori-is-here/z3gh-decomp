#include "common.h"

typedef struct Object {
    u8 pad_00[0x2];
    s8 unknown_02;
    u8 pad_03[0x31];
    s32 unknown_34;
} Object;

extern volatile s32 D_003C7DE4;
extern volatile s32 D_003C7DEC;
extern volatile s32 D_003C7DE0;
extern const char D_0041A538[];

void func_00171420(void);
void func_001661B8(s32);
s32 func_00119848(void);
void func_00171498(void);
void format_deci2_debug_output(const char *, ...);

s32 func_00165870(Object *arg0)
{
    s32 result;

    if (D_003C7DE4 == 0)
        return 0;
    if (arg0->unknown_02 != 2)
        return 0;
    D_003C7DEC = 1;
    if (D_003C7DE0 == 1) {
        func_00171420();
        func_001661B8(0x1400);
        result = func_00119848();
        func_001661B8(0x1401);
        func_00171498();
    } else {
        func_001661B8(0x1500);
        result = func_00119848();
        func_001661B8(0x1501);
    }
    D_003C7DEC = 0;
    if (result != -1 && result != 0 && result != 32) {
        arg0->unknown_34 = result;
        format_deci2_debug_output(D_0041A538, result);
        return 1;
    }
    return 0;
}
