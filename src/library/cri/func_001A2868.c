#include "common.h"

typedef struct Text {
    char text[12];
} Text;

s32 memcmp(const void *, const void *, u32);
void *memset(void *, s32, u32);
Text *func_001A2948(void *, s32);

s32 func_001A2868(void *arg0, u8 arg1, char *arg2)
{
    Text *texts = func_001A2948(arg0, arg1);

    if (texts == NULL)
        return 0;
    memset(arg2, 0, 13);
    *(Text *)arg2 = texts[0];
    return 1;
}
