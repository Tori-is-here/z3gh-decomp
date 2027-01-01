#include "common.h"

typedef struct Hook {
    void *function;
    s32 argument;
} Hook;
extern Hook D_004392A0[][6];
extern const char D_0041C4E8[];
void func_001713C0(void);
void func_00171598(const char *);
void func_00171330(s32);
void func_001713D8(void) { func_00171330(1); }
s32 func_00171800(s32 arg0, void *arg1, s32 arg2)
{
    s32 i;
    func_001713C0();
    for (i = 0; i < 6; i++) {
        Hook *h = &D_004392A0[arg0][i];
        if (h->function == 0) {
            h->function = arg1;
            h->argument = arg2;
            break;
        }
    }
    if (i == 6)
        func_00171598(D_0041C4E8);
    func_001713D8();
    return i == 6 ? -1 : i;
}
