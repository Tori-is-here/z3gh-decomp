#include "common.h"

s8 *func_0016BE08(void);
void func_0016BC30(s32, s32);
char *strcpy_001283D8(char *, const char *);
void func_0016BE80(void *);

extern s32 D_0041B5C8;
extern s32 D_0041B5F0;
extern s32 D_0041B618;

s8 *func_0016BEF0(s8 *arg0, s32 arg1, s32 arg2)
{
    s8 *temp_s1;
    s8 *temp_v0;
    s8 *var_a0;

    var_a0 = arg0;
    temp_s1 = var_a0;
    if (temp_s1 == 0) {
        func_0016BC30(var_a0, (s32)&D_0041B5C8);
        return 0;
    }
    if (arg2 != 0) {
        var_a0 = 0;
        func_0016BC30(var_a0, (s32)&D_0041B5F0);
        return 0;
    }
    temp_v0 = func_0016BE08();
    var_a0 = 0;
    if (temp_v0 == 0) {
        func_0016BC30(var_a0, (&D_0041B618));
        return 0;
    }
    strcpy_001283D8(temp_v0 + 0x1C, temp_s1);
    func_0016BE80(temp_v0);
    return temp_v0;
}
