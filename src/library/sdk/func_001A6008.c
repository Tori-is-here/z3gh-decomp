#include "common.h"

typedef struct Text {
    char text[3];
} Text;

s64 func_001A6068(Text *, char **, s32);

s32 func_001A6008(const char *arg0, s32 arg1, u32 arg2)
{
    char *end;

    if (!arg0 || arg1 < 0)
        return 0;
    else {
        Text text = *(const Text *)(arg0 + arg2);
        return func_001A6068(&text, &end, 0x10);
    }
}
