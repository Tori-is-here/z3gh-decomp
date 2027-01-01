#include "common.h"

typedef struct Handler {
    void (*function)(s32);
    s32 argument;
} Handler;

extern Handler D_00439420[];

void func_001713C0(void);
void func_001713D8(void);

void func_00171A08(s32 arg0, void (*arg1)(s32), s32 arg2)
{
    func_001713C0();
    D_00439420[arg0].function = arg1;
    D_00439420[arg0].argument = arg2;
    func_001713D8();
}
