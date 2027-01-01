#include "common.h"

typedef struct Handler {
    void (*function)(s32);
    s32 argument;
} Handler;

extern Handler D_00439420[];

void func_00171A60(s32 arg0)
{
    if (D_00439420[arg0].function != NULL)
        D_00439420[arg0].function(D_00439420[arg0].argument);
}
