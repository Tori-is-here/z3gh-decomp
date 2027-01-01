#include "common.h"

typedef struct Handler {
    void (*function)(s32);
    s32 argument;
} Handler;

extern Handler D_004392A0[][6];

void func_001713C0(void);
void func_001713D8(void);
void func_00171598(const char *);

extern const char D_0041C518[];

void func_001718D0(s32 arg0, u32 arg1)
{
    if (arg1 >= 6)
        func_00171598(D_0041C518);
    func_001713C0();
    D_004392A0[arg0][arg1].function = NULL;
    D_004392A0[arg0][arg1].argument = 0;
    func_001713D8();
}
